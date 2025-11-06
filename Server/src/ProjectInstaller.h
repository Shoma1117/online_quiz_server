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
#include "GameLogic/LLMGameMaster.h"

class ProjectInstaller : public IInstaller
{
public:
	void InstallBindings() override
	{
		ProjectContext::instance().Bind<ErrorJsonMessage>();
		ProjectContext::instance().Bind<MessageHandler>();
		ProjectContext::instance().Bind<SessionManager>();
		ProjectContext::instance().Bind<UuidGenerator>();
		ProjectContext::instance().Bind<RoomManager>();
		ProjectContext::instance().Bind<RoomSettings>();
		ProjectContext::instance().Bind<RoleManager>();
		ProjectContext::instance().Bind<MockLLMClient>();
		ProjectContext::instance().Bind<LLMGameMaster>(ProjectContext::instance().GetClass<MockLLMClient>());
	}
};