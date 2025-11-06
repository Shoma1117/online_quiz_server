#pragma once
#include "ILLMClient.h"

class MockLLMClient : public ILLMClient {
public:
	MockLLMClient() = default;
	~MockLLMClient() = default;

	CompletionResponse ChatCompletion(const CompletionRequest& request) override;
};