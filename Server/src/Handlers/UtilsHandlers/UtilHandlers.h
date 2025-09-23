#pragma once
#include <memory>
#include "../MessageHandler.h"

/// <summary>
/// ルーム関連のイベントをハンドラーに登録するクラス
/// </summary>
class UtilHandlers : public std::enable_shared_from_this<UtilHandlers> {
public:
	UtilHandlers();
	~UtilHandlers() = default;

	/// <summary>
	/// セッションにクライアント名をセットする
	/// </summary>
	void RegisterSetSessiontName();

private:
	std::shared_ptr<MessageHandler> m_messageHandler;
};