#pragma once
#include "libs/ServiceLocator/Installer.h"
#include "libs/ServiceLocator/ProjectContext.h"
#include "Handlers/MessageHandler.h"
#include "session/SessionManager.h"
#include "libs/Uuid//UuidGenerator.h"
#include "Room/RoomManager.h"
#include "Room/RoomSettings.h"
#include "Json/ErrorJsonMessage.h"
#include "GameLogic/RoleManager.h"
#include "LLM/MockLLMClient.h"
#include "LLM/GeminiClient.h"
#include "GameLogic/LLMGameMaster.h"
#include <boost/asio/io_context.hpp>
#include <cstdlib>
#include <iostream>

class ProjectInstaller : public IInstaller
{
public:
	ProjectInstaller(boost::asio::io_context& ioc) : m_ioc(ioc) {}

	void InstallBindings() override
	{
		ProjectContext::instance().Bind<ErrorJsonMessage>();
		ProjectContext::instance().Bind<MessageHandler>();
		ProjectContext::instance().Bind<SessionManager>();
		ProjectContext::instance().Bind<UuidGenerator>();
		ProjectContext::instance().Bind<RoomManager>();
		ProjectContext::instance().Bind<RoomSettings>();
		ProjectContext::instance().Bind<RoleManager>();

		//LLMクライアントの登録。環境変数にAPIキーがあればGemini、なければモック
		const char* apiKey = std::getenv("GEMINI_API_KEY");
		if (apiKey != nullptr) {
			std::string apiKeyStr(apiKey);
			if (!apiKeyStr.empty()) {
				std::cout << "Geminiを使用します" << std::endl;
				auto geminiClient = std::make_shared<GeminiClient>(m_ioc, apiKeyStr);
				ProjectContext::instance().BindInstance<GeminiClient>(geminiClient);
				ProjectContext::instance().Bind<LLMGameMaster>(ProjectContext::instance().GetClass<GeminiClient>());
				return;
			}
		}
		std::cout << "Gemini APIキーが見つかりません。モックを使用" << std::endl;
		ProjectContext::instance().Bind<MockLLMClient>();
		ProjectContext::instance().Bind<LLMGameMaster>(ProjectContext::instance().GetClass<MockLLMClient>());
	}

private:
	boost::asio::io_context& m_ioc;
};