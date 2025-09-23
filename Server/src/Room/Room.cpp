#include "Room.h"

Room::Room(const std::string& uuid, const std::string& roomName, const std::string hostName, const std::string& category)
	: m_uuid(uuid)
	, m_roomName(roomName)
	, m_hostName(hostName)
	, m_category(category){

}

void Room::AddSession(std::weak_ptr<Session> session) {
	std::lock_guard<std::mutex> lock(m_sessionMutex);
	m_sessions.push_back(session);
}

void Room::RemoveSession(std::weak_ptr<Session> session) {
	
}

void Room::Broadcast(const boost::json::object& message) const {
	std::lock_guard<std::mutex>lock(m_sessionMutex);

	//部屋内全員にメッセージを送信する
	for (const auto& weakSession : m_sessions) {
		//切断されていないかチェック
		if (auto session = weakSession.lock()) {
			session.get()->Send(message);
		}
	}
}

const size_t Room::GetSessionNum() const {
	std::lock_guard<std::mutex>lock(m_sessionMutex);
	return m_sessions.size();
}

const std::string& Room::GetUuid() const {
	return m_uuid;
}

const std::string& Room::GetRoomName() const {
	return m_roomName;
}

boost::json::object Room::GetRoomInfo() const {
	boost::json::object roomInfoObj;

	//一旦最低限の情報を返す。後で追加する
	roomInfoObj["roomId"] = m_uuid;
	roomInfoObj["roomName"] = m_roomName;
	roomInfoObj["hostName"] = m_hostName;
	roomInfoObj["category"] = m_category;
	roomInfoObj["playerCount"] = GetSessionNum();

	return roomInfoObj;
}

const boost::json::array Room::GetAllSessionName() const {
	boost::json::array nickNames;

	for (auto session : m_sessions) {
		nickNames.emplace_back(session.lock()->GetNickName());
	}

	return nickNames;
}