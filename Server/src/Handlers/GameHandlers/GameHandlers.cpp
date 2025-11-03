#include "./GameHandlers.h"
#include "../../ProjectInstaller.h"
#include "../../Json/JsonProtocol.h"
#include <boost/json.hpp>

using namespace JsonProtocol;

GameHandlers::GameHandlers() 
	: m_messageHandler(ProjectContext::instance().GetClass<MessageHandler>())
	, m_roomManager(ProjectContext::instance().GetClass<RoomManager>()) {

}

void GameHandlers::RegisterStartGame() {
	std::weak_ptr<GameHandlers> weakSelf = shared_from_this();

	m_messageHandler->RegisterHandler(ClientMessage::START_GAME, [weakSelf](std::shared_ptr<Session> session, const boost::json::object& obj) {
		if (std::shared_ptr<Room> currentRoom = session->GetCurrentRoom().lock()) {
			if (std::shared_ptr<GameManager> currentGame = currentRoom->GetGameManager().lock()) {

				//プレイヤークラスを作成し、フェーズを役職決めフェーズへ遷移させる
				currentGame->CreatePlayers(currentRoom->GetSessions());
				boost::json::object response = currentGame->StartGame();

				currentRoom->Broadcast(response);
			}
		}
		});
}