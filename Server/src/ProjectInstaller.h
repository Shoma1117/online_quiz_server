#pragma once
#include "libs/ServiceLocator/Installer.h"
#include "libs/ServiceLocator/ProjectContext.h"
#include "Handlers/MessageHandler.h"

class ProjectInstaller : public IInstaller
{
public:
	void InstallBindings() override
	{
		ProjectContext::instance().Bind<MessageHandler>();
	}
};