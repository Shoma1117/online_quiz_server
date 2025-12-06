#pragma once
#include <memory>
#include <string>
#include <map>
#include <boost/json.hpp>
#include <boost/asio/awaitable.hpp>
#include "../LLM/ILLMClient.h"

class LLMGameMaster {
public:
    LLMGameMaster(std::shared_ptr<ILLMClient> llmClient);

    struct GameInitResult {
        std::string topic;
        bool success;
    };

    /// <summary>
    /// お題を決定する
    /// </summary>
    /// <param name="category"></param>
    /// <returns></returns>
    boost::asio::awaitable<GameInitResult> InitializeGameAsync(const std::string& category);

    /// <summary>
    /// LLMに質問する
    /// </summary>
    /// <param name="topic">お題</param>
    /// <param name="question">質問</param>
    /// <returns>回答</returns>
    boost::asio::awaitable<std::string> AskQuestionAsync(const std::string& topic, const std::string& question);

    /// <summary>
    /// ユーザーの回答が正解かどうかをLLMに判定してもらう
    /// </summary>
    /// <param name="topic">お題</param>
    /// <param name="answer">ユーザーの回答</param>
    /// <returns>正解の場合true</returns>
    boost::asio::awaitable<bool> CheckAnswerAsync(const std::string& topic, const std::string& answer);

private:
    /// <summary>
    /// プロンプトを読み込む
    /// </summary>
    void LoadPrompts();

    /// <summary>
    /// 読み込んだプロンプトの文字列を置換する。{{category}}を実際のカテゴリに置き換えたりとか。
    /// </summary>
    /// <param name="prompt"></param>
    /// <param name="vars"></param>
    /// <returns></returns>
    std::string ReplaceVariables(const std::string& prompt, const std::map<std::string, std::string>& vars);

private:
    std::shared_ptr<ILLMClient> m_llmClient;
    boost::json::object m_prompts;
};