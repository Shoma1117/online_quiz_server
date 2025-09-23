#include "RoomManager.h"
#include "../ProjectInstaller.h"

RoomManager::RoomManager()
	: m_uuidGenetator(ProjectContext::instance().GetClass<UuidGenerator>()) {

}

boost::json::object RoomManager::CreateRoom(std::weak_ptr<Session> session, const boost::json::object& message) {
	//部屋の作成に必要な情報を取り出す
	std::string uuid = m_uuidGenetator->GenerateUuid();
	std::string roomName(message.at("roomName").as_string());
	std::string category(message.at("category").as_string());

	//ルームを作成する。引数は構造体にまとめてもいいかも。そんなに多くないからとりあえず別々に渡す
	std::shared_ptr<Room> room = std::make_shared<Room>(uuid, roomName, session.lock()->GetNickName(), category);

	room->AddSession(session);

	std::lock_guard<std::mutex>lock(m_roomsMutex);
	m_rooms.push_back(room);

	//成否通知を作成する
	boost::json::object response;
	response["type"] = "ROOM_CREATED";
	response["roomId"] = uuid;

	return response;
}

boost::json::object RoomManager::JoinRoom(std::weak_ptr<Session> session, const boost::json::object& message) {
	//uuidを取り出し、部屋の一覧から一致する部屋を探す
	std::string targetRoomUuid(message.at("roomId").as_string());

	std::lock_guard<std::mutex> lock(m_roomsMutex);
	boost::json::object response;

	for (auto room : m_rooms) {
		if (room->GetUuid() == targetRoomUuid) {
			room->AddSession(session);

			//クライアントへ送信するレスポンス作成
			response["type"] = "PLAYER_JOINED";
			response["nickName"] = session.lock()->GetNickName();
			response["playerList"] = room->GetAllSessionName();
			response["currentCount"] = room->GetSessionNum();
			break;
		}
	}

	return response;
}

size_t RoomManager::GetRoomNum() const {
	std::lock_guard<std::mutex>lock(m_roomsMutex);
	return m_rooms.size();
}

boost::json::object RoomManager::GetAllRoomJson() const {
	//ルームの一覧。
	//{
	//  "type": "ROOM_LIST",
	//	"rooms" : [
	//  {
	//	"roomId": "uuid-1111-2222",
	//		"roomName" : "hogehoge",
	//		"hostName" : "hugahuga",
	//		"playerCount" : 2
	//  },
	//  .
	//  .
	//  .
	//	部屋の数だけ繰り返す
	// 
	//こんな形式のjsonを返す

	//jsonオブジェクト全体
	boost::json::object response;

	//roomsの部分
	boost::json::array roomObjArray;

	response["type"] = "ROOM_LIST";
	for (auto itr : m_rooms) {
		roomObjArray.push_back(itr->GetRoomInfo());
	}

	//結合する
	response["rooms"] = roomObjArray;

	return response;
}