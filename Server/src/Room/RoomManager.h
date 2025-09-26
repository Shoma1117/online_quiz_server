#pragma once
#include "Room.h"
#include "../libs/Uuid/UuidGenerator.h"
#include "../Json/ErrorJsonMessage.h"
#include "RoomSettings.h"
#include <boost/json.hpp>
#include <vector>
#include <memory>
#include <boost/uuid/uuid.hpp>
#include <boost/uuid/uuid_generators.hpp>
#include <mutex>
#include <expected>

class RoomManager {
public:
	RoomManager();
	~RoomManager() = default;

	/// <summary>
	/// 部屋を作成する
	/// </summary>
	/// <param name="session">部屋を制作するクライアント</param>
	/// <param name="message"></param>
	/// <returns>成否判定</returns>
	boost::json::object CreateRoom(std::weak_ptr<Session> session, const boost::json::object& message);

	/// <summary>
	/// クライアントを部屋に追加する
	/// </summary>
	/// <param name="session">追加するクライアント</param>
	/// <param name="message"></param>
	/// <returns>成否判定。参加したら全員に通知、失敗したら参加を試みた人にのみ送信したいのでexpectedで分岐できるように</returns>
	std::expected<boost::json::object, boost::json::object> JoinRoom(std::weak_ptr<Session> session, const boost::json::object& message);

	/// <summary>
	/// クライアントが参加している部屋を特定し、削除する
	/// </summary>
	/// <param name="session">退出するクライアント</param>
	/// <param name="message"></param>
	/// <returns>成否判定</returns>
	const boost::json::object DeleteRoom(std::weak_ptr<Session> session);

	/// <summary>
	/// 部屋の数を取得する
	/// </summary>
	/// <returns></returns>
	size_t GetRoomNum() const;

	/// <summary>
	/// すべての部屋の情報をjson形式で取得する
	/// </summary>
	/// <returns></returns>
	boost::json::object GetAllRoomJson() const;
	
private:
	/// <summary>
	/// 部屋内の人数を監視し、0人になれば削除する
	/// </summary>
	void MonitorRoomDeleter(std::shared_ptr<Room> targetRoom);

private:
	std::vector<std::shared_ptr<Room>> m_rooms;
	mutable std::mutex m_roomsMutex;
	std::shared_ptr<UuidGenerator> m_uuidGenetator;
	std::shared_ptr<ErrorJsonMessage> m_errorJsonMessage;
	std::shared_ptr<RoomSettings> m_roomSettings;
};