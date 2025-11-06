#include "./GameManager.h"
#include "../ProjectInstaller.h"
#include "../Json/JsonProtocol.h"
#include <iostream>

using namespace JsonProtocol;

GameManager::GameManager(const std::string category)
	: m_roleManager(ProjectContext::instance().GetClass<RoleManager>())
	, m_phaseManager(std::make_shared<PhaseManager>())
	, m_roomSettings(ProjectContext::instance().GetClass<RoomSettings>())
	, m_llmGameMaster(ProjectContext::instance().GetClass<LLMGameMaster>())
	, m_category(category){
	RegisterPhaseEvent();
}

const boost::json::object GameManager::StartGame() {
	m_phaseManager->ChangePhase(GamePhase::ROLE_ASSIGNING);

	boost::json::object response;
	response[Field::TYPE] = ServerMessage::GAME_START;

	return response;
}

void GameManager::CreatePlayers(std::vector<std::weak_ptr<Session>> sessions) {
	//前回のゲームのデータが残っているかもしれないのでクリアしておく
	m_players.clear();
	for (const auto& session : sessions) {
		m_players.push_back(std::make_shared<Player>(session));
	}
}

std::string GameManager::AskQuestion(const std::string& question) {
	return m_llmGameMaster->AskQuestion(m_currentTopic, question);
}

void GameManager::RegisterPhaseEvent() {
	m_phaseManager->SetCallbackChangePhase([this]() {
		//役職を配布し、クライアントに役割を通知する
		m_roleManager->DistributeRole(m_players);

		//LLMにカテゴリの中からお題を決めてもらう
		LLMGameMaster::GameInitResult result = m_llmGameMaster->InitializeGame("動物");
		if (!result.success) {
			//エラーログ
			std::cout << "Failed to initialize game" << std::endl;
			return;
		}
		m_currentTopic = result.topic;

		//レスポンス作成
		for (auto& player : m_players) {
			if (auto session = player->GetSession().lock()) {
				boost::json::object message;
				message[Field::TYPE] = ServerMessage::ROLE_ASSIGNED;
				message[Field::ROLE] = (player->GetRole() == Role::INSIDER) ? "INSIDER" : "CITIZEN";

				//インサイダーの場合のみお題を知らせる
				if (player->GetRole() == Role::INSIDER) {
					message[Field::TOPIC] = m_currentTopic;
				}

				session->Send(message);
			}
		}

		m_phaseManager->ChangePhase(GamePhase::QUESTIONING);
		}, GamePhase::ROLE_ASSIGNING);
}