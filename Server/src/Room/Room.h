#pragma once
#include "../session/Session.h"
#include <memory>
#include <vector>
#include <boost/json.hpp>

class Room {
public:
	Room();
	~Room() = default;

	/// <summary>
	/// ルームにセッションを追加する
	/// </summary>
	/// <param name="session"></param>
	void AddSession(std::weak_ptr<Session> session);

	/// <summary>
	/// 部屋内のセッションにメッセ―ジを送信する
	/// </summary>
	/// <param name="message"></param>
	void Broadcast(const boost::json::object& message);

private:
	std::vector<std::weak_ptr<Session>> m_sessions;
	const std::string m_uuid;
	const std::string m_roomName;
};