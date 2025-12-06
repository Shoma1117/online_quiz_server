#pragma once
#include "ILLMClient.h"
#include <boost/asio/io_context.hpp>
#include <boost/asio/ssl/context.hpp>
#include <string>

/// <summary>
/// Gemini APIと通信するクライアント
/// </summary>
class GeminiClient : public ILLMClient {
public:
	/// <summary>
	/// コンストラクタ
	/// </summary>
	/// <param name="io_context">Asio io_context</param>
	/// <param name="apiKey">Gemini APIキー</param>
	GeminiClient(boost::asio::io_context& io_context, const std::string& apiKey);
	~GeminiClient() = default;

	/// <summary>
	/// Gemini APIを叩いてレスポンスを返す
	/// </summary>
	boost::asio::awaitable<CompletionResponse> ChatCompletionAsync(const CompletionRequest& request) override;

private:
	/// <summary>
	/// リクエストボディをJSON形式で構築する
	/// </summary>
	std::string BuildRequestBody(const CompletionRequest& request);

	/// <summary>
	/// レスポンスJSONをパースしてテキストを抽出する
	/// </summary>
	std::string ParseResponse(const std::string& responseBody);

private:
	boost::asio::io_context& m_ioContext;
	boost::asio::ssl::context m_sslContext;
	std::string m_apiKey;

	//Gemini API設定
	static constexpr const char* HOST = "generativelanguage.googleapis.com";
	static constexpr const char* PORT = "443";
	static constexpr const char* MODEL = "gemini-2.0-flash";
	static constexpr int TIMEOUT_SECONDS = 30;
};
