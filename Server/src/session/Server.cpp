#include "Server.h"
#include <boost/uuid/uuid_generators.hpp>
#include <boost/uuid/uuid_io.hpp>
#include <iostream>

Server::Server(int32_t port)
    : m_ioc()
    , m_port(port)
    , m_acceptor(m_ioc, boost::asio::ip::tcp::endpoint(boost::asio::ip::tcp::v4(), port)) {
}

void Server::AcceptLoop() {
    //接続を非同期で待つ。接続されたらセッション作成
    m_acceptor.async_accept(
        [this](boost::system::error_code ec, boost::asio::ip::tcp::socket socket) {
            if (!ec) {
                //uuidを作成し、セッションと紐づける
                boost::uuids::uuid uuid;
                {
                    std::lock_guard<std::mutex> lock(m_generatorMutex);
                    uuid = m_generator();
                }

                auto session = std::make_shared<Session>(std::move(socket), boost::uuids::to_string(uuid), shared_from_this());

                {
                    std::lock_guard<std::mutex> lock(m_clientsMutex);
                    m_cliants[boost::uuids::to_string(uuid)] = session;
                }

                session->Handshake();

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

void Server::RemoveClient(const std::string& uuid) {
    m_cliants.erase(uuid);
    std::cout << "切断！" << std:: endl;
}