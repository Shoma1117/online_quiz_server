#pragma once
#include <string>

class RoomSettings {
public:
	RoomSettings();
	~RoomSettings() = default;

	/// <summary>
	/// ゲームを開始するための最小プレイヤー数を返す
	/// </summary>
	/// <returns></returns>
	const int32_t GetMinRoomPlayerNum() const;

	/// <summary>
	/// 部屋に入れる人数の最大
	/// </summary>
	/// <returns></returns>
	const int32_t GetMaxRoomPlayerNum() const;

	/// <summary>
	/// 質問フェーズの制限時間を取得（秒）
	/// </summary>
	/// <returns></returns>
	const int32_t GetQuestioningTimeLimit() const;

	/// <summary>
	/// 投票フェーズの制限時間を取得（秒）
	/// </summary>
	/// <returns></returns>
	const int32_t GetVotingTimeLimit() const;

private:
	/// <summary>
	/// 部屋設定のjsonファイルを読み込む
	/// </summary>
	void ReadRoomSettingJson();

private:
	int32_t m_minRoomPlayerNum;
	int32_t m_maxRoomPlayerNum;
	int32_t m_questioningTimeLimit;
	int32_t m_votingTimeLimit;
	std::string m_roomSettingJsonPath;
};