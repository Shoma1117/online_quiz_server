#pragma once
#include <string>
#include <map>
#include <set>
#include <vector>
#include <mutex>

/// <summary>
/// 投票システムを管理するクラス
/// インサイダー特定のための投票を収集・集計・結果判定する
/// </summary>
class VotingSystem {
public:
	VotingSystem() = default;
	~VotingSystem() = default;

	/// <summary>
	/// 投票可能プレイヤーを初期化
	/// </summary>
	/// <param name="playerIds">投票可能なプレイヤーIDのリスト</param>
	void Initialize(const std::vector<std::string>& playerIds);

	/// <summary>
	/// 投票を記録する
	/// </summary>
	/// <param name="voterId">投票者のID</param>
	/// <param name="targetId">投票対象のID</param>
	/// <returns>成功した場合true、失敗した場合false</returns>
	bool Vote(const std::string& voterId, const std::string& targetId);

	/// <summary>
	/// 指定プレイヤーが既に投票済みか確認
	/// </summary>
	/// <param name="playerId">確認するプレイヤーID</param>
	/// <returns>投票済みの場合true</returns>
	bool HasVoted(const std::string& playerId) const;

	/// <summary>
	/// 投票対象として有効か確認
	/// </summary>
	/// <param name="targetId">確認する対象ID</param>
	/// <returns>有効な対象の場合true</returns>
	bool IsValidTarget(const std::string& targetId) const;

	/// <summary>
	/// 全員が投票完了したか確認
	/// </summary>
	/// <returns>全員投票済みの場合true</returns>
	bool AreAllVotesCast() const;

	/// <summary>
	/// 投票結果を取得する
	/// </summary>
	/// <returns>投票結果のマップ</returns>
	std::map<std::string, std::vector<std::string>> GetVoteResults() const;

	/// <summary>
	/// 最多得票者IDを取得
	/// 同票の場合は空文字列を返す。インサイダー勝利扱い
	/// </summary>
	/// <returns>最多得票者のID、同票の場合は空文字列</returns>
	std::string GetMostVotedPlayerId() const;

	/// <summary>
	/// 投票システムをリセット
	/// </summary>
	void Reset();

private:
	std::map<std::string, std::string> m_votes;  //voterId → targetId
	std::set<std::string> m_validTargets;        //投票対象プレイヤー
	mutable std::mutex m_mutex;
};
