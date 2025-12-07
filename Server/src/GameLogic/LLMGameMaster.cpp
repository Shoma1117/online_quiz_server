#include "LLMGameMaster.h"
#include <fstream>
#include <iostream>
#include <cstdlib>

LLMGameMaster::LLMGameMaster(std::shared_ptr<ILLMClient> llmClient)
    : m_llmClient(llmClient) {
    LoadPrompts();
}

void LLMGameMaster::LoadPrompts() {
    //環境変数からパスを取得、なければデフォルト
    const char* envPath = std::getenv("LLM_PROMPTS_PATH");
    std::string filePath = envPath ? envPath : "../../game_settings/LLMPrompts.json";

    //プロンプトを読み込んでm_promptsに保存しておく
    std::ifstream file(filePath);
    if (!file.is_open()) {
        std::cerr << "LLMPrompts.json file not found: " << filePath << std::endl;
        return;
    }
    std::string content((std::istreambuf_iterator<char>(file)),
        std::istreambuf_iterator<char>());
    m_prompts = boost::json::parse(content).as_object();
}

std::string LLMGameMaster::ReplaceVariables(const std::string& prompt, const std::map<std::string, std::string>& vars) {
    std::string result = prompt;

    //プロンプト内のkeyの文字列をvalueに置き換える
    for (const auto& [key, value] : vars) {
        std::string placeholder = "{{" + key + "}}";
        size_t pos = result.find(placeholder);
        if (pos != std::string::npos) {
            result.replace(pos, placeholder.length(), value);
        }
    }
    return result;
}

boost::asio::awaitable<LLMGameMaster::GameInitResult> LLMGameMaster::InitializeGameAsync(const std::string& category) {
    GameInitResult result;

    //プロンプトを構築する
    std::string promptTemplate = m_prompts["theme_prompt"].as_string().c_str();
    std::string prompt = ReplaceVariables(promptTemplate, { {"category", category} });

    //LLMを呼び出してお題を決めてもらう
    ILLMClient::CompletionRequest req;
    req.messages.push_back({ "system", prompt });
    ILLMClient::CompletionResponse response = co_await m_llmClient->ChatCompletionAsync(req);

    result.topic = response.content;
    result.success = response.success;

    co_return result;
}

boost::asio::awaitable<std::string> LLMGameMaster::AskQuestionAsync(const std::string& topic, const std::string& question) {
    //プロンプトを構築する
    std::string promptTemplate = m_prompts["answer_prompt"].as_string().c_str();
    std::string prompt = ReplaceVariables(promptTemplate, { {"topic", topic} });

    //LLMを呼び出して当てはまるか回答をもらう
    ILLMClient::CompletionRequest req;
    req.messages.push_back({ "system", prompt });
    req.messages.push_back({ "user", question });
    ILLMClient::CompletionResponse response = co_await m_llmClient->ChatCompletionAsync(req);

    //失敗してたらとりあえずわからないにしておく
    co_return response.success ? response.content : "わからない";
}

boost::asio::awaitable<bool> LLMGameMaster::CheckAnswerAsync(const std::string& topic, const std::string& answer) {
    //プロンプトを構築する
    std::string promptTemplate = m_prompts["check_answer_prompt"].as_string().c_str();
    std::string prompt = ReplaceVariables(promptTemplate, {
        {"topic", topic},
        {"answer", answer}
    });

    //LLMを呼び出して正誤判定をしてもらう
    ILLMClient::CompletionRequest req;
    req.messages.push_back({ "system", prompt });
    ILLMClient::CompletionResponse response = co_await m_llmClient->ChatCompletionAsync(req);

    //失敗してたらfalseを返す
    if (!response.success) {
        co_return false;
    }

    //"true"を含むかどうかで判定
    co_return response.content.find("true") != std::string::npos;
}