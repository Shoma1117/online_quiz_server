#pragma once
#include "./PhaseManager.h"
#include "./RoleManager.h"
#include "./Player.h"
#include "../Room/RoomSettings.h"
#include <memory>
#include <vector>
#include <boost/json.hpp>

class GameManager {
public:
	GameManager();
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

private:
	void RegisterPhaseEvent();

private:
	std::shared_ptr<PhaseManager> m_phaseManager;
	std::vector<std::shared_ptr<Player>> m_players;
	std::shared_ptr<RoleManager> m_roleManager;
	std::shared_ptr<RoomSettings> m_roomSettings;
};