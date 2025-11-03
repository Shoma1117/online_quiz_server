#pragma once
#include "../session/Session.h"
#include "../libs/Ovserver/ReactiveProperty.h"
#include "../GameLogic/GameManager.h"
#include <memory>
#include <vector>
#include <boost/json.hpp>
#include <mutex>

class Room : public std::enable_shared_from_this<Room> {
public:
	/// <summary>
	/// コンストラクタ
	/// </summary>
	/// <param name="m_uuid"></param>
	/// <param name="m_roomName"></param>
	Room(const std::string& uuid, const std::string& roomName, const std::string hostName, const std::string hostUuid, const std::string& category);

	/// <summary>
	/// デストラクタ
	/// 購読解除を行う
	/// </summary>
	~Room();

	/// <summary>
	/// ルームにセッションを追加する
	/// </summary>
	/// <param name="session"></param>
	void AddSession(std::weak_ptr<Session> session);

	/// <summary>
	/// セッションを削除する
	/// </summary>
	/// <param name="session">削除するセッション</param>
	const boost::json::object RemoveSession(std::weak_ptr<Session> targetSession);

	/// <summary>
	/// 部屋内のセッションにメッセ―ジを送信する
	/// </summary>
	/// <param name="message"></param>
	void Broadcast(const boost::json::object& message) const;

	/// <summary>
	/// 入室中のメンバー数を取得するゲッター
	/// </summary>
	/// <returns></returns>
	const size_t GetSessionNum() const;

	/// <summary>
	/// 部屋のuuidを取得するゲッター
	/// </summary>
	/// <returns></returns>
	const std::string& GetUuid() const;

	/// <summary>
	/// 部屋名を取得するゲッター
	/// </summary>
	/// <returns></returns>
	const std::string& GetRoomName() const;

	/// <summary>
	/// 部屋情報をjsonに整形して取得する
	/// </summary>
	/// <returns></returns>
	boost::json::object GetRoomInfo() const;

	/// <summary>
	/// 部屋に参加している人のニックネームをjson配列形式で取得する
	/// </summary>
	/// <returns></returns>
	const boost::json::array GetAllSessionName() const;

	/// <summary>
	/// ホストのUuidを取得する
	/// </summary>
	/// <returns></returns>
	const std::string GetHostUuid() const;

	/// <summary>
	/// m_sessionNumが0人になった時の処理を購読する
	/// </summary>
	void SetCallbackOnEmptyMember(std::function<void(const std::shared_ptr<Room>)> callback);

	const std::weak_ptr<GameManager> GetGameManager() const;

	const std::vector<std::weak_ptr<Session>> GetSessions() const;

	const std::string& GetCategory() const;

private:
	std::vector<std::weak_ptr<Session>> m_sessions;
	mutable std::mutex m_sessionMutex;
	const std::string m_uuid;
	const std::string m_roomName;
	const std::string m_category;
	std::string m_hostName;
	std::string m_hostUuid;
	ReactiveProperty<uint8_t> m_sessionNum;	//そんなに人数いらないはずなのでuint_8
	std::shared_ptr<Disposable<uint8_t>> m_disposable;
	std::shared_ptr<GameManager> m_gameManager;
};