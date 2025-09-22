#include "HandlerInitializer.h"

HandlerInitializer::HandlerInitializer()
	: m_roomHandlers(std::make_shared<RoomHandlers>()) {
	RegisterHandlers();
}

void HandlerInitializer::RegisterHandlers() {
	m_roomHandlers->RegisterCreateRoom();
	m_roomHandlers->GetRoomInfos();
}