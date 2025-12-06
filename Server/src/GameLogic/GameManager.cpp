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
	, m_votingSystem(std::make_shared<VotingSystem>())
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

boost::asio::awaitable<bool> GameManager::CheckAnswerAsync(const std::string& answer) {
	co_return co_await m_llmGameMaster->CheckAnswerAsync(m_currentTopic, answer);
}

bool GameManager::IsAnswered() const {
	std::lock_guard<std::mutex> lock(m_answerMutex);
	return m_isAnswered;
}

void GameManager::SetAnsweredPlayer(const std::string& playerId, const std::string& playerName) {
	std::lock_guard<std::mutex> lock(m_answerMutex);
	m_isAnswered = true;
	m_answeredPlayerId = playerId;
	m_answeredPlayerName = playerName;
}

GamePhase GameManager::GetCurrentPhase() const {
	return m_phaseManager->GetCurrentPhase();
}

void GameManager::TransitionToVoting() {
	m_phaseManager->ChangePhase(GamePhase::VOTING);
}

const std::string& GameManager::GetCurrentTopic() const {
	return m_currentTopic;
}

const std::vector<std::shared_ptr<Player>>& GameManager::GetPlayers() const {
	return m_players;
}

void GameManager::RegisterPhaseEvent() {
	m_phaseManager->SetCallbackChangePhase([this]() {
		//役職を配布し、クライアントに役割を通知する
		auto roleResult = m_roleManager->DistributeRole(m_players);
		m_insiderId = roleResult.insiderId;
		m_insiderNickName = roleResult.insiderNickName;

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

				//質問フェーズタイマー開始
				StartPhaseTimer(m_roomSettings->GetQuestioningTimeLimit(), [this]() {
					HandleQuestioningTimeout();
				});
			},
			boost::asio::detached
		);
		}, GamePhase::ROLE_ASSIGNING);

	//投票フェーズ開始時のコールバック
	m_phaseManager->SetCallbackChangePhase([this]() {
		//VotingSystemを初期化
		std::vector<std::string> playerIds;
		for (const auto& player : m_players) {
			if (auto sess = player->GetSession().lock()) {
				playerIds.push_back(sess->GetUuid());
			}
		}
		m_votingSystem->Initialize(playerIds);

		//VOTING_STARTEDメッセージを構築
		boost::json::object votingMsg;
		votingMsg[Field::TYPE] = ServerMessage::VOTING_STARTED;
		votingMsg[Field::TIME_LIMIT] = m_roomSettings->GetVotingTimeLimit();

		//投票可能プレイヤーリスト
		boost::json::array votablePlayers;
		for (const auto& player : m_players) {
			if (auto sess = player->GetSession().lock()) {
				boost::json::object playerObj;
				playerObj[Field::PLAYER_ID] = sess->GetUuid();
				playerObj[Field::NICK_NAME] = sess->GetNickName();
				votablePlayers.push_back(playerObj);
			}
		}
		votingMsg[Field::VOTABLE_PLAYERS] = votablePlayers;

		//全プレイヤーに送信
		for (const auto& player : m_players) {
			if (auto session = player->GetSession().lock()) {
				session->Send(votingMsg);
			}
		}

		//投票フェーズタイマー開始
		StartPhaseTimer(m_roomSettings->GetVotingTimeLimit(), [this]() {
			HandleVotingTimeout();
		});
	}, GamePhase::VOTING);
}

bool GameManager::RecordVote(const std::string& voterId, const std::string& targetId) {
	return m_votingSystem->Vote(voterId, targetId);
}

bool GameManager::HasPlayerVoted(const std::string& playerId) const {
	return m_votingSystem->HasVoted(playerId);
}

bool GameManager::IsValidVoteTarget(const std::string& targetId) const {
	return m_votingSystem->IsValidTarget(targetId);
}

bool GameManager::AreAllVotesCast() const {
	return m_votingSystem->AreAllVotesCast();
}

boost::json::object GameManager::GenerateGameEndedMessage() const {
	boost::json::object message;
	message[Field::TYPE] = ServerMessage::GAME_ENDED;
	message[Field::REASON] = "VOTING_COMPLETED";

	//投票結果を取得
	auto voteResults = m_votingSystem->GetVoteResults();
	boost::json::object votesObj;
	for (const auto& [targetId, voterIds] : voteResults) {
		boost::json::array voterArray;
		for (const auto& voterId : voterIds) {
			voterArray.push_back(boost::json::value(voterId));
		}
		votesObj[targetId] = voterArray;
	}
	message[Field::VOTES] = votesObj;

	//インサイダー情報
	message[Field::INSIDER_ID] = m_insiderId;
	message[Field::INSIDER_NICKNAME] = m_insiderNickName;

	//勝敗判定
	std::string mostVotedId = m_votingSystem->GetMostVotedPlayerId();
	bool insiderCaught = (!mostVotedId.empty() && mostVotedId == m_insiderId);
	std::string winnerTeam = insiderCaught ? "CITIZEN" : "INSIDER";

	message[Field::INSIDER_CAUGHT] = insiderCaught;
	message[Field::WINNER_TEAM] = winnerTeam;
	message[Field::CORRECT_ANSWER] = m_currentTopic;

	return message;
}

const std::string& GameManager::GetInsiderId() const {
	return m_insiderId;
}

const std::string& GameManager::GetInsiderNickName() const {
	return m_insiderNickName;
}

void GameManager::ResetGame() {
	//タイマーキャンセル
	CancelPhaseTimer();

	//フェーズをWAITINGに戻す
	m_phaseManager->Reset();

	//プレイヤーリストクリア
	m_players.clear();

	//回答状態リセット
	{
		std::lock_guard<std::mutex> lock(m_answerMutex);
		m_isAnswered = false;
		m_answeredPlayerId.clear();
		m_answeredPlayerName.clear();
	}

	//トピック・インサイダー情報クリア
	m_currentTopic.clear();
	m_insiderId.clear();
	m_insiderNickName.clear();

	//投票システムリセット
	m_votingSystem->Reset();
}

void GameManager::StartPhaseTimer(int seconds, std::function<void()> onTimeout) {
	//既存タイマーをキャンセル
	CancelPhaseTimer();

	//プレイヤーからexecutorを取得
	if (m_players.empty()) return;
	auto firstSession = m_players[0]->GetSession().lock();
	if (!firstSession) return;

	m_phaseTimer = std::make_shared<boost::asio::steady_timer>(
		firstSession->GetExecutor(),
		boost::asio::chrono::seconds(seconds)
	);

	m_phaseTimer->async_wait([onTimeout](const boost::system::error_code& ec) {
		if (!ec) {
			onTimeout();
		}
		//ec == operation_aborted の場合はキャンセルされた
	});
}

void GameManager::CancelPhaseTimer() {
	if (m_phaseTimer) {
		m_phaseTimer->cancel();
		m_phaseTimer.reset();
	}
}

void GameManager::HandleQuestioningTimeout() {
	//質問フェーズ時間切れ時。インサイダーが答えに導けなかったということで市民勝利
	boost::json::object message;
	message[Field::TYPE] = ServerMessage::GAME_ENDED;
	message[Field::REASON] = "TIME_LIMIT";
	message[Field::WINNER_TEAM] = "CITIZEN";
	message[Field::CORRECT_ANSWER] = m_currentTopic;
	message[Field::INSIDER_ID] = m_insiderId;
	message[Field::INSIDER_NICKNAME] = m_insiderNickName;
	message[Field::INSIDER_CAUGHT] = false;

	BroadcastToPlayers(message);
}

void GameManager::HandleVotingTimeout() {
	//投票時間切れ。投票した人でのみ集計
	boost::json::object message = GenerateGameEndedMessage();
	message[Field::REASON] = "VOTING_TIMEOUT";

	BroadcastToPlayers(message);
}

void GameManager::BroadcastToPlayers(const boost::json::object& message) {
	for (const auto& player : m_players) {
		if (auto session = player->GetSession().lock()) {
			session->Send(message);
		}
	}
}