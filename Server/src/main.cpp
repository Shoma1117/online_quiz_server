#include "libs/ServiceLocator/ProjectInstaller.h"
#include "libs/ServiceLocator/ProjectContext.h"

#include "session/Server.h"
#include <memory>

int32_t main() {
	//サービスロケータ設定
	ProjectInstaller projectInstaller;
	projectInstaller.InstallBindings();

	auto server = std::make_shared<Server>(8080);
	server->Run();

	return 0;
}