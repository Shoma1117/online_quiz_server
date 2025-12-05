#include "SessionManager.h"
#include "../ProjectInstaller.h"
#include <boost/uuid/uuid_io.hpp>

SessionManager::SessionManager()
    :m_uuidGenerator(ProjectContext::instance().GetClass<UuidGenerator>()) {

}

void SessionManager::CreateSession(boost::asio::ip::tcp::socket socket) {
    //uuidを作成し、セッションと紐づける
    std::string uuid = m_uuidGenerator->GenerateUuid();

    auto session = std::make_shared<Session>(std::move(socket), uuid, shared_from_this());
    {
        std::lock_guard<std::mutex> lock(m_sessionsMutex);
        m_sessions[uuid] = session;
    }

    session->Handshake();
}

void SessionManager::RemoveSession(const std::string& uuid) {
    m_sessions.erase(uuid);
}