#include "PhaseManager.h"

PhaseManager::PhaseManager()
:m_currentPhase(GamePhase::WAITING){

}

PhaseManager::~PhaseManager() {
	if (m_disposable) {
		m_disposable->Dispose();
	}
}

void PhaseManager::ChangePhase(GamePhase nextPhase) {
	m_currentPhase = nextPhase;
}

void PhaseManager::SetCallbackChangePhase(std::function<void()> callback, GamePhase notifyPhase) {
	//notifyPhaseになったらコールバックを実行する
	m_disposable = m_currentPhase
		.Where([this, notifyPhase]() {
			return m_currentPhase.GetValue() == notifyPhase;
		})
		.Subscribe([this, callback](GamePhase nextPhase) {
			callback();
		});
}

GamePhase PhaseManager::GetCurrentPhase() const {
	return m_currentPhase.GetValue();
}

void PhaseManager::Reset() {
	m_currentPhase = GamePhase::WAITING;
}