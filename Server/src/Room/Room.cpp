#include "Room.h"
#include "../Json/JsonProtocol.h"

Room::Room(const std::string& uuid, const std::string& roomName, const std::string hostName, const std::string hostUuid, const std::string& category)
	: m_uuid(uuid)
	, m_roomName(roomName)
	, m_hostName(hostName)
	, m_hostUuid(hostUuid)
	, m_category(category)
	, m_sessionNum(0)
	, m_gameManager(std::make_shared<GameManager>(m_category)){

}

Room::~Room() {
	if (m_disposable) {
		m_disposable->Dispose();
	}
}

void Room::AddSession(std::weak_ptr<Session> session) {
	std::lock_guard<std::mutex> lock(m_sessionMutex);
	m_sessions.push_back(session);
	m_sessionNum = m_sessions.size();
}

const boost::json::object Room::RemoveSession(std::weak_ptr<Session> targetSession) {
	std::lock_guard<std::mutex> lock(m_sessionMutex);

	//削除するセッションを検索する
	std::shared_ptr<Session> tsp = targetSession.lock();
	auto itr = std::find_if(m_sessions.begin(), m_sessions.end(), [&tsp](std::weak_ptr<Session> session) { 
		std::shared_ptr<Session> sp = session.lock();
		return sp == tsp;
		});

	m_sessions.erase(itr);
	m_sessionNum = m_sessions.size();

	//レスポンス作成。部屋に残っている人に送信する。退出した人には送信しない
	boost::json::object response;
	{
		namespace F = JsonProtocol::Field;
		namespace SM = JsonProtocol::ServerMessage;

		response[F::TYPE] = SM::PLAYER_LEFT;
		response[F::PLAYER_NAME] = tsp->GetNickName();
	}

	return response;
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
	return m_sessionNum.GetValue();
}

const std::string& Room::GetUuid() const {
	return m_uuid;
}

const std::string& Room::GetRoomName() const {
	return m_roomName;
}

boost::json::object Room::GetRoomInfo() const {
	boost::json::object roomInfoObj;

	//部屋情報をjsonにして返す
	{
		namespace F = JsonProtocol::Field;

		roomInfoObj[F::ROOM_ID] = m_uuid;
		roomInfoObj[F::ROOM_NAME] = m_roomName;
		roomInfoObj[F::HOST_NAME] = m_hostName;
		roomInfoObj[F::CATEGORY] = m_category;
		roomInfoObj[F::PLAYER_COUNT] = GetSessionNum();
	}

	return roomInfoObj;
}

const boost::json::array Room::GetAllSessionName() const {
	boost::json::array nickNames;

	for (auto session : m_sessions) {
		nickNames.emplace_back(session.lock()->GetNickName());
	}

	return nickNames;
}

const std::string Room::GetHostUuid() const {
	return m_hostUuid;
}

void Room::SetCallbackOnEmptyMember(std::function<void(const std::shared_ptr<Room>)> callback) {
	m_disposable = m_sessionNum
					.Where([this]() {
						return m_sessionNum.GetValue() == 0;
					})
					.Subscribe([this, callback](uint8_t count) {
						callback(shared_from_this());
					});
}

const std::weak_ptr<GameManager> Room::GetGameManager() const{
	return m_gameManager;
}

const std::vector<std::weak_ptr<Session>> Room::GetSessions() const {
	std::lock_guard<std::mutex>lock(m_sessionMutex);
	return m_sessions;
}

const std::string& Room::GetCategory() const {
	return m_category;
}