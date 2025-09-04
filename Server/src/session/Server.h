#pragma once
#include <memory>
#include <map>
#include <string>
#include <mutex>
#include <boost/asio.hpp>
#include <boost/uuid/uuid.hpp>
#include <boost/uuid/uuid_generators.hpp>
#include "Session.h"

/// <summary>
/// 通信の受付とイベントループの処理をするクラス
/// </summary>
class Server : public std::enable_shared_from_this<Server> {
public:
	/// <summary>
	/// コンストラクタ
	/// </summary>
	Server(int32_t port);

	/// <summary>
	/// デストラクタ
	/// </summary>
	~Server() = default;

	/// <summary>
	/// 接続受付のループ
	/// </summary>
	void AcceptLoop();

	/// <summary>
	/// イベントを実行する
	/// </summary>
	void Run();

	/// <summary>
	/// クライアント切断処理
	/// </summary>
	void RemoveClient(const std::string& uuid);

private:
	boost::asio::io_context m_ioc;
	int32_t m_port;
	boost::asio::ip::tcp::acceptor m_acceptor;
	std::mutex m_clientsMutex;
	std::map<std::string, std::shared_ptr<Session>> m_cliants;
	std::mutex m_generatorMutex;
	boost::uuids::random_generator m_generator;
};