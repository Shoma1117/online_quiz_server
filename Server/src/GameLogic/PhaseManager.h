#pragma once
#include <functional>
#include "../libs/Ovserver/ReactiveProperty.h"
#include <memory>

enum class GamePhase {
	WAITING,			//待機中
	ROLE_ASSIGNING,		//ロール配布中
	QUESTIONING,		//質問中
	VOTING,				//投票中
	RESULTS				//結果表示中
};

class PhaseManager {
public:
	PhaseManager();
	~PhaseManager();

	/// <summary>
	/// 現在の状態を変化させる
	/// </summary>
	/// <param name="nextPhase"></param>
	void ChangePhase(GamePhase nextPhase);

	/// <summary>
	/// 現在の状態が変化したときに、コールバックを実行する
	/// </summary>
	/// <param name="callback"></param>
	/// <param name="notifyPhase">コールバックを実行したいフェーズ</param>
	void SetCallbackChangePhase(std::function<void()> callback, GamePhase notifyPhase);

	/// <summary>
	/// 現在のフェーズを取得する
	/// </summary>
	/// <returns>現在のゲームフェーズ</returns>
	GamePhase GetCurrentPhase() const;

	/// <summary>
	/// フェーズをWAITINGにリセットする
	/// </summary>
	void Reset();

private:
	ReactiveProperty<GamePhase> m_currentPhase;
	std::shared_ptr<Disposable<GamePhase>> m_disposable;
};