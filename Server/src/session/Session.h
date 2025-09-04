#pragma once
#include <memory>
#include <boost/asio.hpp>
#include <boost/beast.hpp>
#include <queue>

class Session : public std::enable_shared_from_this<Session> {
public:
	/// <summary>
	/// コンストラクタ
	/// </summary>
	Session(boost::asio::ip::tcp::socket, std::string uuid);

	/// <summary>
	/// デストラクタ
	/// </summary>
	~Session() = default;

	/// <summary>
	/// websocketハンドシェイクを開始する
	/// </summary>
	void Handshake();

	/// <summary>
	/// クライアントからのメッセージを受信する
	/// </summary>
	void Read();

	/// <summary>
	/// クライアントにメッセージを送る
	/// </summary>
	void Send(const std::string& message);

private:
	boost::beast::websocket::stream<boost::asio::ip::tcp::socket> m_ws;
	const std::string m_uuid;
	std::queue<std::string> m_sendQueue;
	boost::beast::flat_buffer m_buffer;
};