#include "MessageHandler.h"

MessageHandler::MessageHandler() {

}

void MessageHandler::RegisterHandler(std::string type, std::function<void(std::shared_ptr<Session>, const boost::json::object&)> handler) {
	m_handlers[type] = handler;
}

void MessageHandler::Dispatch(std::shared_ptr<Session> session, const boost::json::object& message) {
	std::string type(message.at("type").as_string());

	m_handlers.at(type)(session, message);
}