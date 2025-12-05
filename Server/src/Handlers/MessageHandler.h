#pragma once
#include <functional>
#include <unordered_map>
#include <boost/json.hpp>
#include <string>
#include <memory>

class Session;

class MessageHandler {
public:
	/// <summary>
	/// コンストラクタ
	/// </summary>
	MessageHandler();

	/// <summary>
	/// デストラクタ
	/// </summary>
	~MessageHandler() = default;

	/// <summary>
	/// 処理を登録する
	/// </summary>
	/// <param name="type">処理のキー</param>
	/// <param name="handler">行う処理</param>
	void RegisterHandler(const std::string_view type, std::function<void(std::shared_ptr<Session>, const boost::json::object&)> handler);

	/// <summary>
	/// 処理を振り分ける
	/// </summary>
	/// <param name="sesstion"></param>
	/// <param name="message"></param>
	void Dispatch(std::shared_ptr<Session> session, const boost::json::object& message);

private:
	std::unordered_map<std::string_view, std::function<void(std::shared_ptr<Session>, const boost::json::object&)>> m_handlers;
};
