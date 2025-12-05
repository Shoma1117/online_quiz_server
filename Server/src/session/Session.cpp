#include "Session.h"
#include "SessionManager.h"
#include "../ProjectInstaller.h"
#include "../Handlers/MessageHandler.h"
#include "../Json/JsonProtocol.h"
#include <iostream>
#include <boost/json.hpp>

Session::Session(boost::asio::ip::tcp::socket socket, std::string uuid, std::weak_ptr<SessionManager> sessionManager)
	: m_ws(std::move(socket))
	, m_uuid(std::move(uuid))
	, m_sessionManager(sessionManager)
	, m_messageHandler(ProjectContext::instance().GetClass<MessageHandler>()) {
}

void Session::Handshake() {
	//websocketハンドシェイクを開始する
	m_ws.async_accept([self = shared_from_this()](boost::system::error_code ec){
		if (!ec) {
			//受信開始
			self->Read();
			}
		});
}

void Session::Read() {
	auto self = shared_from_this();
	m_ws.async_read(m_buffer, [self](boost::beast::error_code ec, std::size_t messageByte) {
		if (!ec) {
			//メッセージを読み取る
			std::string message = boost::beast::buffers_to_string(self->m_buffer.data());

			try {
				//jsonに変換
				boost::json::value json = boost::json::parse(message);
				boost::json::object obj = json.as_object();

				std::cout << obj << std::endl;

				//メッセージハンドラへ処理を投げる
				self->m_messageHandler->Dispatch(self, obj);

			}
			catch(const std::exception& e){
				std::cout << "json error" << std::endl;
			}

			//バッファをクリア
			self->m_buffer.clear();

			self->Read();
		}
		//エラー処理
		else {
			//切断されたセッションの情報を削除する
			if (auto room = self->GetCurrentRoom().lock()) {
				room->RemoveSession(self);
			}
			if (auto sessionManager = self->m_sessionManager.lock()) {
				sessionManager->RemoveSession(self->m_uuid);
			}
		}
	});
}

void Session::Send(const boost::json::object& obj) {
	std::string message = boost::json::serialize(obj);

	{
		std::lock_guard<std::mutex> lock(m_queueMutex);
		//キューに追加するだけ
		m_sendQueue.push(message);
	}

	DoWrite();
}

void Session::DoWrite() {
	std::lock_guard<std::mutex> lock(m_queueMutex);

	//送信するメッセージが無ければスキップ
	if (m_isWriting || m_sendQueue.empty()) return;

	m_isWriting = true;
	std::string message = m_sendQueue.front();

	//クライアントに送信する
	auto self = shared_from_this();
	m_ws.async_write(boost::asio::buffer(message),
		[self](boost::beast::error_code ec, std::size_t) {
			self->OnWriteComplete(ec);
		});
}

void Session::OnWriteComplete(boost::beast::error_code ec) {
	{
		std::lock_guard<std::mutex> lock(m_queueMutex);
		//送信完了したら取り出す
		m_sendQueue.pop();
		m_isWriting = false;
	}

	//空じゃなければ再起的に呼び出す
	if (!ec && !m_sendQueue.empty()) {
		DoWrite();
	}
}

const boost::json::object Session::SetName(const boost::json::object& obj) {
	namespace F = JsonProtocol::Field;
	namespace SM = JsonProtocol::ServerMessage;

	//jsonから名前を取り出しセットする
	std::string userName(obj.at(F::NICK_NAME).as_string());
	m_username = userName;

	//レスポンス作成
	boost::json::object response;
	response[F::TYPE] = SM::NAME_SET;
	response[F::NICK_NAME] = m_username;
	return response;
}

const std::string& Session::GetNickName() const {
	return m_username;
}

const std::string& Session::GetUuid() const {
	return m_uuid;
}

void Session::SetCurrentRoom(std::weak_ptr<Room> targetRoom) {
	m_currentJoinRoom = targetRoom;
}

const std::weak_ptr<Room> Session::GetCurrentRoom() const {
	return m_currentJoinRoom;
}

const boost::json::object Session::LeaveCurrentRoom() {
	//m_currentRoomの参照を消すのみでRoomからSessionの参照を消すわけではないので注意
	m_currentJoinRoom.reset();

	//レスポンス作成
	{
		namespace F = JsonProtocol::Field;
		namespace SM = JsonProtocol::ServerMessage;

		boost::json::object response;
		response[F::TYPE] = SM::LEFT_ROOM;

		return response;
	}
}