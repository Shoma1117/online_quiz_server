#pragma once
#include "libs/ServiceLocator/Installer.h"
#include "libs/ServiceLocator/ProjectContext.h"
#include "Handlers/MessageHandler.h"
#include "session/SessionManager.h"
#include "libs/Uuid//UuidGenerator.h"
#include "Room/RoomManager.h"

class ProjectInstaller : public IInstaller
{
public:
	void InstallBindings() override
	{
		ProjectContext::instance().Bind<MessageHandler>();
		ProjectContext::instance().Bind<SessionManager>();
		ProjectContext::instance().Bind<UuidGenerator>();
		ProjectContext::instance().Bind<RoomManager>();
	}
};