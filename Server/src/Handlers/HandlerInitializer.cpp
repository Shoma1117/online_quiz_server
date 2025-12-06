#include "HandlerInitializer.h"

HandlerInitializer::HandlerInitializer()
	: m_roomHandlers(std::make_shared<RoomHandlers>())
	, m_utilHandlers(std::make_shared<UtilHandlers>())
	, m_gameHandlers(std::make_shared<GameHandlers>()) {
	RegisterHandlers();
}

void HandlerInitializer::RegisterHandlers() {

	m_utilHandlers->RegisterSetSessionName();

	m_roomHandlers->RegisterCreateRoom();
	m_roomHandlers->RegisterGetRoomInfos();
	m_roomHandlers->RegisterJoinRoom();
	m_roomHandlers->RegisterLeaveRoom();
	m_roomHandlers->RegisterDeleteRoom();
	m_roomHandlers->RegisterChatBroadcast();

	m_gameHandlers->RegisterStartGame();
	m_gameHandlers->RegisterAskQuestion();
	m_gameHandlers->RegisterSubmitAnswer();
	m_gameHandlers->RegisterVoteInsider();
	m_gameHandlers->RegisterRestartGame();
}