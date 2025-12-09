#include "ProjectInstaller.h"
#include "libs/ServiceLocator/ProjectContext.h"
#include "Handlers/HandlerInitializer.h"
#include "session/Server.h"
#include <memory>
#include <boost/asio/io_context.hpp>

int32_t main() {
	//io_contextを先に作成
	boost::asio::io_context ioc;

	//サービスロケータ設定（io_contextを渡す）
	ProjectInstaller projectInstaller(ioc);
	projectInstaller.InstallBindings();

	//イベント登録をしておく
	std::shared_ptr<HandlerInitializer> handlerInitializer = std::make_shared<HandlerInitializer>();
	handlerInitializer->RegisterHandlers();

	auto server = std::make_shared<Server>(ioc, 8080);
	server->Run();

	return 0;
}