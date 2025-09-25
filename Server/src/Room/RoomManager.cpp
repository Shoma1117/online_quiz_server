#include "RoomManager.h"
#include "../ProjectInstaller.h"
#include "../Json/JsonProtocol.h"

RoomManager::RoomManager()
	: m_uuidGenetator(ProjectContext::instance().GetClass<UuidGenerator>())
	, m_errorJsonMessage(ProjectContext::instance().GetClass<ErrorJsonMessage>() ){

}

boost::json::object RoomManager::CreateRoom(std::weak_ptr<Session> session, const boost::json::object& message) {
	namespace F = JsonProtocol::Field;
	namespace SM = JsonProtocol::ServerMessage;
	namespace SEMT = JsonProtocol::ServerErrorMessageType;

	std::shared_ptr<Session> sp = session.lock();

	//nullチェック
	if (sp->GetNickName().empty()) return m_errorJsonMessage->CreateErrorMessage(SEMT::NOT_SET_NAME);

	//部屋の作成に必要な情報を取り出す
	std::string uuid = m_uuidGenetator->GenerateUuid();
	std::string roomName(message.at(F::ROOM_NAME).as_string());
	std::string category(message.at(F::CATEGORY).as_string());

	//ルームを作成する。引数は構造体にまとめてもいいかも。そんなに多くないからとりあえず別々に渡す
	std::shared_ptr<Room> room = std::make_shared<Room>(uuid, roomName, sp->GetNickName(), sp->GetUuid(), category);

	//roomとsessionにそれぞれの参照を渡す。weak_ptrだからメモリリークはしないはず
	room->AddSession(session);
	sp->SetCurrentRoom(room);

	std::lock_guard<std::mutex>lock(m_roomsMutex);
	m_rooms.push_back(room);

	//成否通知を作成する
	boost::json::object response;
	response[F::TYPE] = SM::ROOM_CREATED;
	response[F::ROOM_ID] = uuid;

	return response;
}

boost::json::object RoomManager::JoinRoom(std::weak_ptr<Session> session, const boost::json::object& message) {
	namespace F = JsonProtocol::Field;
	namespace SM = JsonProtocol::ServerMessage;

	//uuidを取り出し、部屋の一覧から一致する部屋を探す
	std::string targetRoomUuid(message.at(F::ROOM_ID).as_string());

	std::lock_guard<std::mutex> lock(m_roomsMutex);
	boost::json::object response;

	//部屋を検索
	for (auto room : m_rooms) {
		if (room->GetUuid() == targetRoomUuid) {
			room->AddSession(session);
			session.lock()->SetCurrentRoom(room);

			//クライアントへ送信するレスポンス作成
			response[F::TYPE] = SM::PLAYER_JOINED;
			response[F::NICK_NAME] = session.lock()->GetNickName();
			response[F::PLAYER_LIST] = room->GetAllSessionName();
			response[F::CURRENT_COUNT] = room->GetSessionNum();
			return response;
		}
	}

	//部屋が見つからない場合

}

const boost::json::object RoomManager::DeleteRoom(std::weak_ptr<Session> session) {
	if (std::shared_ptr<Session> sp = session.lock()) {
		if (std::shared_ptr<Room> targetRoom = sp->GetCurrentRoom().lock()) {
			std::lock_guard<std::mutex> lock(m_roomsMutex);
	
			//削除する部屋を検索する
			auto itr = std::find_if(m_rooms.begin(), m_rooms.end(), [&targetRoom](std::shared_ptr<Room> room) {
				return targetRoom == room;
				});

			//とりあえず例外投げとく
			if (itr == m_rooms.end()) throw;

			//ホスト以外は消せないので例外
			if (session.lock()->GetUuid() != targetRoom->GetHostUuid()) throw;

			{
				namespace F = JsonProtocol::Field;
				namespace SM = JsonProtocol::ServerMessage;

				//レスポンス作成
				boost::json::object response;

				//削除する前に全員に通知する
				response[F::TYPE] = SM::ROOM_WILL_DELETE;
				targetRoom->Broadcast(response);

				//削除する
				m_rooms.erase(itr);

				//削除したことを通知する
				response[F::TYPE] = SM::ROOM_DELETED;

				return response;
			}
		}

		//部屋に参加していない場合

	}

	//セッション切れの場合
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

	{
		namespace F = JsonProtocol::Field;
		namespace SM = JsonProtocol::ServerMessage;

		response[F::TYPE] = SM::ROOM_LIST;

		//Room情報を取り出してjson配列へ格納
		for (auto itr : m_rooms) {
			roomObjArray.push_back(itr->GetRoomInfo());
		}

		//結合する
		response[F::ROOMS] = roomObjArray;

		return response;
	}
}