#include "SessionManager.h"
#include <boost/uuid/uuid_io.hpp>

void SessionManager::CreateSession(boost::asio::ip::tcp::socket socket) {
    //uuidを作成し、セッションと紐づける
    boost::uuids::uuid uuid;
    {
        std::lock_guard<std::mutex> lock(m_generatorMutex);
        uuid = m_generator();
    }

    auto session = std::make_shared<Session>(std::move(socket), boost::uuids::to_string(uuid), shared_from_this());
    {
        std::lock_guard<std::mutex> lock(m_sessionsMutex);
        m_sessions[boost::uuids::to_string(uuid)] = session;
    }

    session->Handshake();
}

void SessionManager::RemoveSession(const std::string& uuid) {
    m_sessions.erase(uuid);
}