#include "ProjectInstaller.h"
#include "libs/ServiceLocator/ProjectContext.h"
#include "Handlers/HandlerInitializer.h"
#include "session/Server.h"
#include <memory>

int32_t main() {
	//サービスロケータ設定
	ProjectInstaller projectInstaller;
	projectInstaller.InstallBindings();

	//イベント登録をしておく
	std::shared_ptr<HandlerInitializer> handlerInitializer = std::make_shared<HandlerInitializer>();
	handlerInitializer->RegisterHandlers();

	auto server = std::make_shared<Server>(8080);
	server->Run();

	return 0;
}