#pragma once
#include "ILLMClient.h"

class MockLLMClient : public ILLMClient {
public:
	MockLLMClient() = default;
	~MockLLMClient() = default;

	boost::asio::awaitable<CompletionResponse> ChatCompletionAsync(const CompletionRequest& request) override;
};