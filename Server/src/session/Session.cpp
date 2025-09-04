#include "Session.h"
#include "Server.h"
#include <iostream>

Session::Session(boost::asio::ip::tcp::socket socket, std::string uuid, std::weak_ptr<Server> server)
	: m_ws(std::move(socket))
	, m_uuid(std::move(uuid))
	, m_server(server){
}

void Session::Handshake() {
	//websocketハンドシェイクを開始する
	m_ws.async_accept([self = shared_from_this()](boost::system::error_code ec){
		if (!ec) {
			//受信開始
			self->Read();
			std::string welcome = "Connected! Your ID: " + self->m_uuid;
			self->Send(welcome);
			}
		});
}

void Session::Read() {
	auto self = shared_from_this();
	m_ws.async_read(m_buffer, [self](boost::beast::error_code ec, std::size_t messageByte) {
		if (!ec) {
			//メッセージを読み取る
			std::string message = boost::beast::buffers_to_string(self->m_buffer.data());

			std::cout << message << std::endl;

			//バッファをクリア
			self->m_buffer.clear();

			self->Read();
		}
		//エラー処理
		else {
			//サーバーに切断を通知する
			if (auto server = self->m_server.lock()) {
				server->RemoveClient(self->m_uuid);
			}
		}
	});
}

void Session::Send(const std::string& message) {
	auto self = shared_from_this();

	auto msg = std::make_shared<std::string>(message);

	m_ws.async_write(boost::asio::buffer(*msg), [self, msg](boost::beast::error_code ec, std::size_t bytes_written) {
			if (!ec) {
				
			}
			else {
				
			}
		}
	);
}