#include "RoleManager.h"
#include "Player.h"

RoleManager::RoleManager():
	m_rng(std::random_device{}()) {	//乱数を初期化しておく

}

RoleDistributionResult RoleManager::DistributeRole(std::vector<std::shared_ptr<Player>> players) {
	RoleDistributionResult result;

	//インサイダーとなる人をランダムに選択する
	std::uniform_int_distribution<> dis(0, players.size() - 1);
	int insiderIndex = dis(m_rng);

	//とりあえず全員市民にしておいて、最後にインサイダーを設定する。
	for (auto& player : players) {
		player->SetRole(Role::CITIZEN);
	}
	players[insiderIndex]->SetRole(Role::INSIDER);

	//インサイダーのIDとニックネームを返す
	if (auto session = players[insiderIndex]->GetSession().lock()) {
		result.insiderId = session->GetUuid();
		result.insiderNickName = session->GetNickName();
	}

	return result;
}