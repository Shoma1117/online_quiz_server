#pragma once
#include <memory>
#include <boost/asio.hpp>
#include <boost/beast.hpp>
#include <boost/json.hpp>
#include <queue>

//前方宣言
class SessionManager;
class MessageHandler;
class Room;

class Session : public std::enable_shared_from_this<Session> {
public:
	/// <summary>
	/// コンストラクタ
	/// </summary>
	Session(boost::asio::ip::tcp::socket, std::string uuid, std::weak_ptr<SessionManager> sessionManager);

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
	void Send(const boost::json::object& obj);

	/// <summary>
	/// 名前を設定する
	/// </summary>
	/// <param name="obj"></param>
	/// <returns></returns>
	const boost::json::object SetName(const boost::json::object& obj);

	/// <summary>
	/// 名前を取得するゲッター
	/// </summary>
	/// <returns></returns>
	const std::string& GetNickName() const;

	/// <summary>
	/// UUIDのゲッター
	/// </summary>
	/// <returns></returns>
	const std::string& GetUuid() const;

	/// <summary>
	/// m_currentJoinRoomのセッター
	/// </summary>
	/// <param name="targetRoom"></param>
	void SetCurrentRoom(std::weak_ptr<Room> targetRoom);

	/// <summary>
	/// 参加中の部屋を取得する
	/// </summary>
	/// <returns></returns>
	const std::weak_ptr<Room> GetCurrentRoom() const;

	/// <summary>
	///  m_currentJoinRoomを空にする
	/// </summary>
	/// <returns></returns>
	const boost::json::object LeaveCurrentRoom();

private:
	boost::beast::websocket::stream<boost::asio::ip::tcp::socket> m_ws;
	const std::string m_uuid;
	std::string m_username;
	std::queue<std::string> m_sendQueue;
	boost::beast::flat_buffer m_buffer;
	std::weak_ptr<SessionManager> m_sessionManager;
	std::shared_ptr<MessageHandler> m_messageHandler;
	std::weak_ptr<Room> m_currentJoinRoom;
};