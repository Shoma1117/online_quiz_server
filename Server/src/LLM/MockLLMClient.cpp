#include "MockLLMClient.h"
#include <boost/asio/use_awaitable.hpp>

boost::asio::awaitable<ILLMClient::CompletionResponse> MockLLMClient::ChatCompletionAsync(const CompletionRequest& request) {
	CompletionResponse response;
	response.success = true;
	response.error = "";

    if (!request.messages.empty()) {
        const auto& lastMessage = request.messages.back();

        //カテゴリの設定と質問で分岐させる。実際にLLMに質問するときはプロンプトで分岐するのでいらない
        if (lastMessage.second.find("category") != std::string::npos) {
            response.content = "cat";
        }
        else {
            response.content = "yes";
        }
    }

	co_return response;
}
