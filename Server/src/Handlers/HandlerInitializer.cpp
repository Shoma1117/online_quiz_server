#include "HandlerInitializer.h"

HandlerInitializer::HandlerInitializer()
	: m_roomHandlers(std::make_shared<RoomHandlers>())
	, m_utilHandlers(std::make_shared<UtilHandlers>()){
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
}