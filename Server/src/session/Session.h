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
	/// クライアントに送るメッセージをキューに追加する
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

	/// <summary>
	/// executorを取得する（非同期処理用）
	/// </summary>
	/// <returns></returns>
	auto GetExecutor() { return m_ws.get_executor(); }

private:
	/// <summary>
	/// キューに溜まっているメッセージを送信する
	/// </summary>
	void DoWrite();

	/// <summary>
	/// DoWriteの後処理を行う。まだメッセージが残ってるなら再帰的にDoWriteを呼び出す
	/// </summary>
	/// <param name="ec"></param>
	void OnWriteComplete(boost::beast::error_code ec);

private:
	boost::beast::websocket::stream<boost::asio::ip::tcp::socket> m_ws;
	const std::string m_uuid;
	std::string m_username;
	std::queue<std::string> m_sendQueue;
	std::mutex m_queueMutex;
	bool m_isWriting = false;
	boost::beast::flat_buffer m_buffer;
	std::weak_ptr<SessionManager> m_sessionManager;
	std::shared_ptr<MessageHandler> m_messageHandler;
	std::weak_ptr<Room> m_currentJoinRoom;
};