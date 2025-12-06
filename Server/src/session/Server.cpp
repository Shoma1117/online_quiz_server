#include <iostream>
#include "Server.h"
#include "SessionManager.h"
#include "../libs/ServiceLocator/ProjectContext.h"

Server::Server(boost::asio::io_context& ioc, int32_t port)
    : m_ioc(ioc)
    , m_port(port)
    , m_acceptor(m_ioc, boost::asio::ip::tcp::endpoint(boost::asio::ip::tcp::v4(), port))
    , m_sessionManager(ProjectContext::instance().GetClass<SessionManager>()){
}

void Server::AcceptLoop() {
    //接続を非同期で待つ。接続されたらセッション作成
    m_acceptor.async_accept(
        [this](boost::system::error_code ec, boost::asio::ip::tcp::socket socket) {
            if (!ec) {
                m_sessionManager->CreateSession(std::move(socket));

                //次の処理を待つ
                AcceptLoop();
            }
            //エラー処理
            else {

            }
        }
    );
}

void Server::Run() {
    AcceptLoop();
    m_ioc.run();
}