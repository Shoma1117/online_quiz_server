#pragma once
#include "./PhaseManager.h"
#include "./RoleManager.h"
#include "./Player.h"
#include "../Room/RoomSettings.h"
#include "LLMGameMaster.h"
#include <memory>
#include <vector>
#include <mutex>
#include <boost/json.hpp>
#include <boost/asio/awaitable.hpp>

class GameManager {
public:
	GameManager(const std::string category);
	~GameManager() = default;

	/// <summary>
	/// ゲームを開始する
	/// </summary>
	/// <returns></returns>
	const boost::json::object StartGame();

	/// <summary>
	/// プレイヤーを作成する
	/// </summary>
	/// <param name="sessions"></param>
	void CreatePlayers(std::vector<std::weak_ptr<Session>> sessions);

	/// <summary>
	/// LLMに質問する
	/// </summary>
	/// <param name="question">質問内容</param>
	/// <returns>LLMの回答</returns>
	boost::asio::awaitable<std::string> AskQuestionAsync(const std::string& question);

	/// <summary>
	/// ユーザーの回答を判定する
	/// </summary>
	/// <param name="answer">ユーザーの回答</param>
	/// <returns>正解の場合true</returns>
	boost::asio::awaitable<bool> CheckAnswerAsync(const std::string& answer);

	/// <summary>
	/// 既に正解が出たかどうかを取得する
	/// </summary>
	/// <returns>正解が出ていればtrue</returns>
	bool IsAnswered() const;

	/// <summary>
	/// 正解者情報を設定する
	/// </summary>
	/// <param name="playerId">正解者のUUID</param>
	/// <param name="playerName">正解者のニックネーム</param>
	void SetAnsweredPlayer(const std::string& playerId, const std::string& playerName);

	/// <summary>
	/// 現在のフェーズを取得する
	/// </summary>
	/// <returns>現在のゲームフェーズ</returns>
	GamePhase GetCurrentPhase() const;

	/// <summary>
	/// 投票フェーズへ遷移する
	/// </summary>
	void TransitionToVoting();

	/// <summary>
	/// 現在のお題を取得する
	/// </summary>
	/// <returns>現在のお題</returns>
	const std::string& GetCurrentTopic() const;

	/// <summary>
	/// プレイヤーリストを取得する
	/// </summary>
	/// <returns>プレイヤーリスト</returns>
	const std::vector<std::shared_ptr<Player>>& GetPlayers() const;

private:
	void RegisterPhaseEvent();

private:
	std::shared_ptr<PhaseManager> m_phaseManager;
	std::vector<std::shared_ptr<Player>> m_players;
	std::shared_ptr<RoleManager> m_roleManager;
	std::shared_ptr<RoomSettings> m_roomSettings;
	const std::string m_category;
	std::string m_currentTopic;
	std::shared_ptr<LLMGameMaster> m_llmGameMaster;

	bool m_isAnswered = false;
	std::string m_answeredPlayerId;
	std::string m_answeredPlayerName;
	mutable std::mutex m_answerMutex;
};