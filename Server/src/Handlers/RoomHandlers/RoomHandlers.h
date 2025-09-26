#pragma once
#include <memory>
#include "../MessageHandler.h"
#include "../../Room/RoomManager.h"

/// <summary>
/// ルーム関連のイベントをハンドラーに登録するクラス
/// </summary>
class RoomHandlers : public std::enable_shared_from_this<RoomHandlers>{
public:
	RoomHandlers();
	~RoomHandlers() = default;

	/// <summary>
	/// 部屋を作成して結果をクライアントに送信
	/// </summary>
	void RegisterCreateRoom();

	/// <summary>
	/// 部屋に参加して結果をクライアントに送信
	/// </summary>
	void RegisterJoinRoom();

	/// <summary>
	/// すべての部屋情報を取得して結果をクライアントに送信
	/// </summary>
	void RegisterGetRoomInfos();

	/// <summary>
	/// 部屋から退出して結果をクライアントに送信
	/// </summary>
	void RegisterLeaveRoom();

	/// <summary>
	/// 部屋を削除する
	/// </summary>
	void RegisterDeleteRoom();

	/// <summary>
	/// 部屋内全員にチャットを送信する
	/// </summary>
	void RegisterChatBroadcast();

private:
	std::shared_ptr<MessageHandler> m_messageHandler;
	std::shared_ptr<RoomManager> m_roomManager;
};