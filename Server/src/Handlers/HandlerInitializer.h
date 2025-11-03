#pragma once
#include <memory>
#include "RoomHandlers/RoomHandlers.h"
#include "UtilsHandlers/UtilHandlers.h"
#include "GameHandlers/GameHandlers.h"

/// <summary>
/// 各種ハンドラークラスをここに集めて生成、イベント登録するクラス
/// </summary>
class HandlerInitializer {
public:
	HandlerInitializer();
	~HandlerInitializer() = default;

	/// <summary>
	/// イベント登録を行う
	/// </summary>
	void RegisterHandlers();

private:
	std::shared_ptr<RoomHandlers> m_roomHandlers;
	std::shared_ptr<UtilHandlers> m_utilHandlers;
	std::shared_ptr<GameHandlers> m_gameHandlers;
};