#include "./GameManager.h"
#include "../ProjectInstaller.h"
#include "../Json/JsonProtocol.h"
#include <boost/asio/co_spawn.hpp>
#include <boost/asio/detached.hpp>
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

boost::asio::awaitable<std::string> GameManager::AskQuestionAsync(const std::string& question) {
	co_return co_await m_llmGameMaster->AskQuestionAsync(m_currentTopic, question);
}

void GameManager::RegisterPhaseEvent() {
	m_phaseManager->SetCallbackChangePhase([this]() {
		//役職を配布し、クライアントに役割を通知する
		m_roleManager->DistributeRole(m_players);

		//executorを取得（最初のプレイヤーのセッションから）
		if (m_players.empty()) {
			std::cout << "No players found" << std::endl;
			return;
		}
		auto firstSession = m_players[0]->GetSession().lock();
		if (!firstSession) {
			std::cout << "First session is invalid" << std::endl;
			return;
		}

		//LLMにカテゴリの中からお題を決めてもらう（非同期）
		boost::asio::co_spawn(
			firstSession->GetExecutor(),
			[this]() -> boost::asio::awaitable<void> {
				LLMGameMaster::GameInitResult result = co_await m_llmGameMaster->InitializeGameAsync(m_category);
				if (!result.success) {
					std::cout << "Failed to initialize game: " << result.topic << std::endl;
					co_return;
				}
				m_currentTopic = result.topic;
				std::cout << "Topic decided: " << m_currentTopic << std::endl;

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
			},
			boost::asio::detached
		);
		}, GamePhase::ROLE_ASSIGNING);
}