#include "RoomSettings.h"
#include <fstream>
#include <boost/json.hpp>
#include <cstdlib>

RoomSettings::RoomSettings()
	: m_minRoomPlayerNum(3)
	, m_maxRoomPlayerNum(4)
	, m_questioningTimeLimit(300)
	, m_votingTimeLimit(120) {
	const char* envPath = std::getenv("ROOM_SETTING_PATH");
	m_roomSettingJsonPath = envPath ? envPath : "../../game_settings/RoomSetting.json";
}

void RoomSettings::ReadRoomSettingJson() {
	//jsonファイルを読み込んで部屋の設定を取得する
	std::ifstream file(m_roomSettingJsonPath);

	if (!file.is_open()) {
		throw std::runtime_error("RoomSetting.jsonが開けませんでした");
	}
	
	std::string message((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
	boost::json::object obj = boost::json::parse(message).as_object();

	m_minRoomPlayerNum = obj["MIN_PLAYER_NUM"].as_int64();
	m_maxRoomPlayerNum = obj["MAX_PLAYER_NUM"].as_int64();
	m_questioningTimeLimit = obj["QUESTIONING_TIME_LIMIT"].as_int64();
	m_votingTimeLimit = obj["VOTING_TIME_LIMIT"].as_int64();
}

const int32_t RoomSettings::GetMinRoomPlayerNum() const {
	return m_minRoomPlayerNum;
}

const int32_t RoomSettings::GetMaxRoomPlayerNum() const {
	return m_maxRoomPlayerNum;
}

const int32_t RoomSettings::GetQuestioningTimeLimit() const {
	return m_questioningTimeLimit;
}

const int32_t RoomSettings::GetVotingTimeLimit() const {
	return m_votingTimeLimit;
}