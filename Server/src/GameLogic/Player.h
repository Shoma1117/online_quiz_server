#pragma once
#include "./RoleManager.h"
#include "../session/Session.h"
#include <memory>

class Player {
public:
	Player(std::weak_ptr<Session> m_session);
	~Player() = default;

	/// <summary>
	/// ロールをセットする
	/// </summary>
	/// <param name="role"></param>
	void SetRole(Role role);

	/// <summary>
	/// ロールを取得する
	/// </summary>
	/// <returns></returns>
	const Role GetRole() const;

	/// <summary>
	/// セッションを取得する
	/// </summary>
	const std::weak_ptr<Session> GetSession() const;

private:
	Role m_currentRole;
	std::weak_ptr<Session> m_session;
};