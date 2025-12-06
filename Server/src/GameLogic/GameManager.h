#pragma once
#include "./PhaseManager.h"
#include "./RoleManager.h"
#include "./Player.h"
#include "./VotingSystem.h"
#include "../Room/RoomSettings.h"
#include "LLMGameMaster.h"
#include <memory>
#include <vector>
#include <mutex>
#include <boost/json.hpp>
#include <boost/asio/awaitable.hpp>
#include <boost/asio/steady_timer.hpp>
#include <functional>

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

	/// <summary>
	/// 投票を記録する
	/// </summary>
	/// <param name="voterId">投票者のID</param>
	/// <param name="targetId">投票対象のID</param>
	/// <returns>成功した場合true</returns>
	bool RecordVote(const std::string& voterId, const std::string& targetId);

	/// <summary>
	/// 指定プレイヤーが既に投票済みか確認
	/// </summary>
	/// <param name="playerId">確認するプレイヤーID</param>
	/// <returns>投票済みの場合true</returns>
	bool HasPlayerVoted(const std::string& playerId) const;

	/// <summary>
	/// 投票対象として有効か確認
	/// </summary>
	/// <param name="targetId">確認する対象ID</param>
	/// <returns>有効な対象の場合true</returns>
	bool IsValidVoteTarget(const std::string& targetId) const;

	/// <summary>
	/// 全員が投票完了したか確認
	/// </summary>
	/// <returns>全員投票済みの場合true</returns>
	bool AreAllVotesCast() const;

	/// <summary>
	/// ゲーム終了メッセージを生成する
	/// </summary>
	/// <returns>GAME_ENDEDメッセージ</returns>
	boost::json::object GenerateGameEndedMessage() const;

	/// <summary>
	/// インサイダーのIDを取得する
	/// </summary>
	/// <returns>インサイダーのUUID</returns>
	const std::string& GetInsiderId() const;

	/// <summary>
	/// インサイダーのニックネームを取得する
	/// </summary>
	/// <returns>インサイダーのニックネーム</returns>
	const std::string& GetInsiderNickName() const;

	/// <summary>
	/// ゲーム状態をリセットしてWAITING状態に戻す
	/// </summary>
	void ResetGame();

	/// <summary>
	/// 制限時間のカウントを開始する
	/// </summary>
	/// <param name="seconds">時間切れ秒数</param>
	/// <param name="onTimeout">時間切れ時のコールバック</param>
	void StartPhaseTimer(int seconds, std::function<void()> onTimeout);

	/// <summary>
	/// 時間を止める
	/// </summary>
	void CancelPhaseTimer();

private:
	void RegisterPhaseEvent();
	void HandleQuestioningTimeout();
	void HandleVotingTimeout();
	void BroadcastToPlayers(const boost::json::object& message);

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

	std::shared_ptr<VotingSystem> m_votingSystem;

	//インサイダー情報
	std::string m_insiderId;
	std::string m_insiderNickName;

	//制限時間
	std::shared_ptr<boost::asio::steady_timer> m_phaseTimer;
};