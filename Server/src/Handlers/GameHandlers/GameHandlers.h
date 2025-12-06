#pragma once
#include <memory>
#include "../MessageHandler.h"
#include "../../Room/RoomManager.h"
#include "../../Room/RoomSettings.h"

/// <summary>
/// ルーム関連のイベントをハンドラーに登録するクラス
/// </summary>
class GameHandlers : public std::enable_shared_from_this<GameHandlers> {
public:
	GameHandlers();
	~GameHandlers() = default;

	/// <summary>
	/// ゲームを開始する
	/// </summary>
	void RegisterStartGame();

	/// <summary>
	/// LLMに質問する
	/// </summary>
	void RegisterAskQuestion();

	/// <summary>
	/// ユーザーの回答を受け取って正誤判定する
	/// </summary>
	void RegisterSubmitAnswer();

	/// <summary>
	/// 投票を受け付ける
	/// </summary>
	void RegisterVoteInsider();

	/// <summary>
	/// ゲームをリスタートする
	/// </summary>
	void RegisterRestartGame();

private:
	std::shared_ptr<MessageHandler> m_messageHandler;
	std::shared_ptr<RoomManager> m_roomManager;
	std::shared_ptr<RoomSettings> m_roomSettings;
};