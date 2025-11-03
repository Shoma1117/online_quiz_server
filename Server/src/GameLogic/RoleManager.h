#pragma once
#include <vector>
#include <memory>
#include <random>

//前方宣言
class Player;

enum class Role {
	NONE,		//ロール無し
	INSIDER,	//インサイダー
	CITIZEN,	//市民
};

class RoleManager {
public:
	RoleManager();
	~RoleManager() = default;

	/// <summary>
	/// 引数のプレイヤー達に役職を配布する。
	/// </summary>
	/// <param name="plaeyrs"></param>
	void DistributeRole(std::vector<std::shared_ptr<Player>> plaeyrs);

private:
	std::mt19937 m_rng;
};