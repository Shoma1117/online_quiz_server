#pragma once

#include "Session.h"
#include <boost/uuid/uuid.hpp>
#include <boost/uuid/uuid_generators.hpp>
#include <boost/asio.hpp>
#include <map>
#include <string>
#include <mutex>
#include "../libs/Uuid/UuidGenerator.h"

class SessionManager : public std::enable_shared_from_this<SessionManager> {
public:
	/// <summary>
	/// コンストラクタ
	/// </summary>
	SessionManager();

	/// <summary>
	/// デストラクタ
	/// </summary>
	~SessionManager() = default;

	/// <summary>
	/// uuidを作成し、ハンドシェイクを開始する
	/// </summary>
	void CreateSession(boost::asio::ip::tcp::socket socket);

	/// <summary>
	/// 切断時の処理。セッションを削除する
	/// </summary>
	void RemoveSession(const std::string& uuid);

private:
	std::map<std::string, std::shared_ptr<Session>> m_sessions;
	std::shared_ptr<UuidGenerator> m_uuidGenerator;
	std::mutex m_sessionsMutex;
};