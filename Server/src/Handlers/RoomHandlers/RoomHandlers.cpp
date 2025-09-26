#include "RoomHandlers.h"
#include "../../ProjectInstaller.h"
#include "../../Json/JsonProtocol.h"
#include <boost/json.hpp>

using namespace JsonProtocol;

RoomHandlers::RoomHandlers()
	: m_messageHandler(ProjectContext::instance().GetClass<MessageHandler>())
	, m_roomManager(ProjectContext::instance().GetClass<RoomManager>()){

}

void RoomHandlers::RegisterCreateRoom() {
	std::weak_ptr<RoomHandlers> weakSelf = shared_from_this();

	m_messageHandler->RegisterHandler(ClientMessage::CREATE_ROOM, [weakSelf](std::shared_ptr<Session> session, const boost::json::object& obj) {
		if (auto self = weakSelf.lock()) {
			//部屋を作成する
			boost::json::object response = self->m_roomManager->CreateRoom(session, obj);

			//クライアントに成否通知を送る
			session->Send(response);
		}
		});
}

void RoomHandlers::RegisterJoinRoom() {
	std::weak_ptr<RoomHandlers> weakSelf = shared_from_this();

	m_messageHandler->RegisterHandler(ClientMessage::JOIN_ROOM, [weakSelf](std::shared_ptr<Session> session, const boost::json::object& obj) {
		if (auto self = weakSelf.lock()) {
			//部屋に参加する
			auto result = self->m_roomManager->JoinRoom(session, obj);
			
			//参加に成功した場合、部屋内全員に知らせる
			if (result.has_value()) {
				std::shared_ptr<Room> room = session->GetCurrentRoom().lock();
				room->Broadcast(result.value());
			}
			//失敗したら参加しようとした人にのみエラー文を送る
			else {
				session->Send(result.error());
			}
		}
		});
}

void RoomHandlers::RegisterGetRoomInfos() {
	std::weak_ptr<RoomHandlers> weakSelf = shared_from_this();

	m_messageHandler->RegisterHandler(ClientMessage::GET_ROOM_LIST, [weakSelf](std::shared_ptr<Session> session, const boost::json::object& obj) {
		if (auto self = weakSelf.lock()) {
			//すべての部屋情報を取得する
			boost::json::object response = self->m_roomManager->GetAllRoomJson();

			//クライアントに通知する
			session->Send(response);
		}
		});
}

void RoomHandlers::RegisterLeaveRoom() {
	m_messageHandler->RegisterHandler(ClientMessage::LEAVE_ROOM, [](std::shared_ptr<Session> session, const boost::json::object& obj) {
		if (std::shared_ptr<Room> currentRoom = session->GetCurrentRoom().lock()) {
		//SessionからRoomへの参照を消す
		boost::json::object response = session->LeaveCurrentRoom();

		//退出したクライアントに通知する
		session->Send(response);

		//RoomからSessionへの参照を消す	
		response = currentRoom->RemoveSession(session);

		//部屋に残っている人へ退出したことを知らせる
		currentRoom->Broadcast(response);
		}
		});
}

void RoomHandlers::RegisterDeleteRoom() {
	std::weak_ptr<RoomHandlers> weakSelf = shared_from_this();

	m_messageHandler->RegisterHandler(ClientMessage::DELETE_ROOM, [weakSelf](std::shared_ptr<Session> session, const boost::json::object& obj) {
		if (auto self = weakSelf.lock()) {
			//部屋を削除する
			boost::json::object response = self->m_roomManager->DeleteRoom(session);

			//クライアントに通知する
			session->Send(response);
		}
		});
}

void RoomHandlers::RegisterChatBroadcast() {
	std::weak_ptr<RoomHandlers> weakSelf = shared_from_this();

	m_messageHandler->RegisterHandler(Field::CHAT, [weakSelf](std::shared_ptr<Session> session, const boost::json::object& obj) {
		if (std::shared_ptr<Room> currentRoom = session->GetCurrentRoom().lock()) {
			//送信した人の名前をつける
			boost::json::object response; 
			response[Field::TYPE] = obj.at(Field::TYPE);
			response[Field::NICK_NAME] = session->GetNickName();
			response[Field::MESSAGE] = obj.at(Field::MESSAGE);

			//部屋内全員に送信する
			currentRoom->Broadcast(response);
		}
		});
}