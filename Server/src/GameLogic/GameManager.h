#pragma once
#include "./PhaseManager.h"
#include "./RoleManager.h"
#include "./Player.h"
#include "../Room/RoomSettings.h"
#include "LLMGameMaster.h"
#include <memory>
#include <vector>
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
	/// LLM に質問する（非同期版）
	/// </summary>
	/// <param name="question">質問内容</param>
	/// <returns>LLMの回答</returns>
	boost::asio::awaitable<std::string> AskQuestionAsync(const std::string& question);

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
};