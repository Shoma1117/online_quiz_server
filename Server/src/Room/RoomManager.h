#pragma once
#include "Room.h"
#include "../libs/Uuid/UuidGenerator.h"
#include <boost/json.hpp>
#include <vector>
#include <memory>
#include <boost/uuid/uuid.hpp>
#include <boost/uuid/uuid_generators.hpp>
#include <mutex>

class RoomManager {
public:
	RoomManager();
	~RoomManager() = default;

	/// <summary>
	/// •”‰®‚ğì¬‚·‚é
	/// </summary>
	void CreateRoom(std::weak_ptr<Session> session, const boost::json::object& message);

	/// <summary>
	/// •”‰®‚ğíœ‚·‚é
	/// </summary>
	void RemoveRoom();

	/// <summary>
	/// •”‰®‚Ì”‚ğæ“¾‚·‚é
	/// </summary>
	/// <returns></returns>
	size_t GetRoomNum() const;

	/// <summary>
	/// ‚·‚×‚Ä‚Ì•”‰®‚Ìî•ñ‚ğjsonŒ`®‚Åæ“¾‚·‚é
	/// </summary>
	/// <returns></returns>
	boost::json::object GetAllRoomJson() const;

private:
	std::vector<std::shared_ptr<Room>> m_rooms;
	mutable std::mutex m_roomsMutex;
	std::shared_ptr<UuidGenerator> m_uuidGenetator;
};