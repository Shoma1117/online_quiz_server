#pragma once
#include <string>
#include <vector>
#include <boost/asio/awaitable.hpp>

class ILLMClient {
public:
	virtual ~ILLMClient() = default;

    /// <summary>
    /// LLMに送信するメッセ―ジ
    /// </summary>
    struct CompletionRequest {
        /// <summary>
        /// ロールとメッセージのペア
        /// </summary>
        std::vector<std::pair<std::string, std::string>> messages;

        /// <summary>
        /// ランダム性
        /// </summary>
        float temperature = 0.7f;

        /// <summary>
        /// 最大トークン数
        /// </summary>
        int max_tokens = 100;
    };

    /// <summary>
    /// LLMから受け取ったレスポンス
    /// </summary>
    struct CompletionResponse {
        /// <summary>
        /// LLMの返信
        /// </summary>
        std::string content;

        /// <summary>
        /// 成否
        /// </summary>
        bool success;

        /// <summary>
        /// エラーメッセージ
        /// </summary>
        std::string error;
    };

    /// <summary>
    /// LLMに非同期で問い合わせる
    /// </summary>
    /// <param name="request">リクエスト</param>
    /// <returns>レスポンス</returns>
    virtual boost::asio::awaitable<CompletionResponse> ChatCompletionAsync(const CompletionRequest& request) = 0;
};