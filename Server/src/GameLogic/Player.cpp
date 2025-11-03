#include "Player.h"

Player::Player(std::weak_ptr<Session> session)
	:m_session(session) {

}

void Player::SetRole(Role role) {
	m_currentRole = role;
}

const Role Player::GetRole() const {
	return m_currentRole;
}

const std::weak_ptr<Session> Player::GetSession() const {
	return m_session;
}