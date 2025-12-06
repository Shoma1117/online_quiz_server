#pragma once
#include <vector>
#include <memory>
#include <random>
#include <string>

//前方宣言
class Player;

enum class Role {
	NONE,		//ロール無し
	INSIDER,	//インサイダー
	CITIZEN,	//市民
};

/// <summary>
/// 役職配布の結果を格納する構造体
/// </summary>
struct RoleDistributionResult {
	std::string insiderId;
	std::string insiderNickName;
};

class RoleManager {
public:
	RoleManager();
	~RoleManager() = default;

	/// <summary>
	/// 引数のプレイヤー達に役職を配布する。
	/// </summary>
	/// <param name="players">プレイヤーリスト</param>
	/// <returns>インサイダー情報を含む結果</returns>
	RoleDistributionResult DistributeRole(std::vector<std::shared_ptr<Player>> players);

private:
	std::mt19937 m_rng;
};