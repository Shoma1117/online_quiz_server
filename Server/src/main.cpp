#include "libs/ServiceLocator/ProjectInstaller.h"
#include "libs/ServiceLocator/ProjectContext.h"

#include "session/Server.h"

int32_t main() {
	//サービスロケータ設定
	ProjectInstaller projectInstaller;
	projectInstaller.InstallBindings();

	Server server(8080);
	server.Run();

	return 0;
}