#include "GeminiClient.h"
#include <boost/beast/core.hpp>
#include <boost/beast/http.hpp>
#include <boost/beast/ssl.hpp>
#include <boost/asio/connect.hpp>
#include <boost/asio/ip/tcp.hpp>
#include <boost/asio/ssl/stream.hpp>
#include <boost/asio/use_awaitable.hpp>
#include <boost/asio/co_spawn.hpp>
#include <boost/asio/detached.hpp>
#include <boost/json.hpp>
#include <iostream>

namespace beast = boost::beast;
namespace http = beast::http;
namespace net = boost::asio;
namespace ssl = net::ssl;
using tcp = net::ip::tcp;

GeminiClient::GeminiClient(boost::asio::io_context& io_context, const std::string& apiKey)
	: m_ioContext(io_context)
	, m_sslContext(ssl::context::tlsv12_client)
	, m_apiKey(apiKey) {
	//SSL証明書の検証設定
	m_sslContext.set_default_verify_paths();
	m_sslContext.set_verify_mode(ssl::verify_peer);
}

boost::asio::awaitable<ILLMClient::CompletionResponse> GeminiClient::ChatCompletionAsync(const CompletionRequest& request) {
	CompletionResponse response;
	response.success = false;

	try {
		//リゾルバでホスト名を解決
		tcp::resolver resolver(m_ioContext);
		auto const results = co_await resolver.async_resolve(HOST, PORT, net::use_awaitable);

		//SSL ストリームを作成
		beast::ssl_stream<beast::tcp_stream> stream(m_ioContext, m_sslContext);

		//SNI設定（Server Name Indication）
		if (!SSL_set_tlsext_host_name(stream.native_handle(), HOST)) {
			response.error = "SNI設定に失敗しました";
			co_return response;
		}

		//タイムアウト設定
		beast::get_lowest_layer(stream).expires_after(std::chrono::seconds(TIMEOUT_SECONDS));

		//TCP接続
		co_await beast::get_lowest_layer(stream).async_connect(results, net::use_awaitable);

		//SSLハンドシェイク
		co_await stream.async_handshake(ssl::stream_base::client, net::use_awaitable);

		//HTTPリクエストを構築
		std::string target = "/v1beta/models/" + std::string(MODEL) + ":generateContent?key=" + m_apiKey;
		http::request<http::string_body> req{http::verb::post, target, 11};
		req.set(http::field::host, HOST);
		req.set(http::field::user_agent, "QuizGameServer/1.0");
		req.set(http::field::content_type, "application/json");
		req.body() = BuildRequestBody(request);
		req.prepare_payload();

		//リクエスト送信
		co_await http::async_write(stream, req, net::use_awaitable);

		//レスポンス受信
		beast::flat_buffer buffer;
		http::response<http::string_body> res;
		co_await http::async_read(stream, buffer, res, net::use_awaitable);

		//HTTPステータスチェック
		if (res.result() != http::status::ok) {
			response.error = "HTTPエラー: " + std::to_string(static_cast<int>(res.result()));
			std::cerr << "Gemini API Error: " << res.body() << std::endl;
			co_return response;
		}

		//レスポンスをパース
		response.content = ParseResponse(res.body());
		response.success = true;

		//SSL シャットダウン（エラーは無視）
		beast::error_code ec;
		stream.shutdown(ec);

	} catch (const std::exception& e) {
		response.error = std::string("例外発生: ") + e.what();
		std::cerr << "GeminiClient Exception: " << e.what() << std::endl;
	}

	co_return response;
}

std::string GeminiClient::BuildRequestBody(const CompletionRequest& request) {
	boost::json::object root;
	boost::json::array contents;

	//messagesをGemini API形式に変換
	for (const auto& [role, content] : request.messages) {
		boost::json::object contentObj;
		boost::json::array parts;
		boost::json::object textPart;
		textPart["text"] = content;
		parts.push_back(textPart);
		contentObj["parts"] = parts;

		//roleを変換（system/user/assistant → user/model）
		if (role == "assistant" || role == "model") {
			contentObj["role"] = "model";
		} else {
			contentObj["role"] = "user";
		}

		contents.push_back(contentObj);
	}

	root["contents"] = contents;

	//生成設定
	boost::json::object generationConfig;
	generationConfig["temperature"] = request.temperature;
	generationConfig["maxOutputTokens"] = request.max_tokens;
	root["generationConfig"] = generationConfig;

	return boost::json::serialize(root);
}

std::string GeminiClient::ParseResponse(const std::string& responseBody) {
	try {
		auto json = boost::json::parse(responseBody);
		auto& root = json.as_object();

		//candidates[0].content.parts[0].textを取得
		if (root.contains("candidates")) {
			auto& candidates = root["candidates"].as_array();
			if (!candidates.empty()) {
				auto& candidate = candidates[0].as_object();
				if (candidate.contains("content")) {
					auto& content = candidate["content"].as_object();
					if (content.contains("parts")) {
						auto& parts = content["parts"].as_array();
						if (!parts.empty()) {
							auto& part = parts[0].as_object();
							if (part.contains("text")) {
								return part["text"].as_string().c_str();
							}
						}
					}
				}
			}
		}

		//エラーレスポンスの場合
		if (root.contains("error")) {
			auto& error = root["error"].as_object();
			if (error.contains("message")) {
				return "APIエラー: " + std::string(error["message"].as_string().c_str());
			}
		}

		return "レスポンスのパースに失敗しました";

	} catch (const std::exception& e) {
		return std::string("JSONパースエラー: ") + e.what();
	}
}
