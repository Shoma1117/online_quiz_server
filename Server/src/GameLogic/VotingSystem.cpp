#include "VotingSystem.h"
#include <algorithm>

void VotingSystem::Initialize(const std::vector<std::string>& playerIds) {
	std::lock_guard<std::mutex> lock(m_mutex);
	m_votes.clear();
	m_validTargets.clear();
	for (const auto& id : playerIds) {
		m_validTargets.insert(id);
	}
}

bool VotingSystem::Vote(const std::string& voterId, const std::string& targetId) {
	std::lock_guard<std::mutex> lock(m_mutex);

	//投票対象が有効か確認
	if (m_validTargets.find(targetId) == m_validTargets.end()) {
		return false;
	}

	//既に投票済みか確認
	if (m_votes.find(voterId) != m_votes.end()) {
		return false;
	}

	//投票を記録
	m_votes[voterId] = targetId;
	return true;
}

bool VotingSystem::HasVoted(const std::string& playerId) const {
	std::lock_guard<std::mutex> lock(m_mutex);
	return m_votes.find(playerId) != m_votes.end();
}

bool VotingSystem::IsValidTarget(const std::string& targetId) const {
	std::lock_guard<std::mutex> lock(m_mutex);
	return m_validTargets.find(targetId) != m_validTargets.end();
}

bool VotingSystem::AreAllVotesCast() const {
	std::lock_guard<std::mutex> lock(m_mutex);
	return m_votes.size() == m_validTargets.size();
}

std::map<std::string, std::vector<std::string>> VotingSystem::GetVoteResults() const {
	std::lock_guard<std::mutex> lock(m_mutex);
	std::map<std::string, std::vector<std::string>> results;

	//被投票者ごとに投票者リストを作成
	for (const auto& [voterId, targetId] : m_votes) {
		results[targetId].push_back(voterId);
	}

	return results;
}

std::string VotingSystem::GetMostVotedPlayerId() const {
	std::lock_guard<std::mutex> lock(m_mutex);

	//各プレイヤーの得票数をカウントする
	std::map<std::string, int> voteCounts;
	for (const auto& [voterId, targetId] : m_votes) {
		voteCounts[targetId]++;
	}

	//最多得票者を探す
	std::string mostVotedId;
	int maxVotes = 0;
	bool hasTie = false;

	for (const auto& [playerId, count] : voteCounts) {
		if (count > maxVotes) {
			maxVotes = count;
			mostVotedId = playerId;
			hasTie = false;
		} else if (count == maxVotes && maxVotes > 0) {
			hasTie = true;
		}
	}

	//同票の場合は空文字列を返す。インサイダー勝利扱い
	if (hasTie) {
		return "";
	}

	return mostVotedId;
}

void VotingSystem::Reset() {
	std::lock_guard<std::mutex> lock(m_mutex);
	m_votes.clear();
	m_validTargets.clear();
}
