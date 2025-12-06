#pragma once
#include <memory>
#include <boost/asio.hpp>

//前方宣言
class SessionManager;

/// <summary>
/// 通信の受付とイベントループの処理をするクラス
/// </summary>
class Server {
public:
	/// <summary>
	/// コンストラクタ
	/// </summary>
	Server(boost::asio::io_context& ioc, int32_t port);

	/// <summary>
	/// 接続受付のループ
	/// </summary>
	void AcceptLoop();

	/// <summary>
	/// デストラクタ
	/// </summary>
	~Server() = default;

	/// <summary>
	/// イベントを実行する
	/// </summary>
	void Run();

private:
	boost::asio::io_context& m_ioc;
	int32_t m_port;
	boost::asio::ip::tcp::acceptor m_acceptor;
	std::shared_ptr<SessionManager> m_sessionManager;
};