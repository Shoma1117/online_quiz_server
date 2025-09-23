#pragma once
#include "Room.h"
#include "../libs/Uuid/UuidGenerator.h"
#include <boost/json.hpp>
#include <vector>
#include <memory>
#include <boost/uuid/uuid.hpp>
#include <boost/uuid/uuid_generators.hpp>
#include <mutex>
#include <boost/json.hpp>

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
	/// <returns>成否判定</returns>
	boost::json::object JoinRoom(std::weak_ptr<Session> session, const boost::json::object& message);

	/// <summary>
	/// 部屋を削除する
	/// </summary>
	void RemoveRoom();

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
	std::vector<std::shared_ptr<Room>> m_rooms;
	mutable std::mutex m_roomsMutex;
	std::shared_ptr<UuidGenerator> m_uuidGenetator;
};