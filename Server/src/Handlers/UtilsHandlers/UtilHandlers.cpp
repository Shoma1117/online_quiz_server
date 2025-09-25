#include "utilHandlers.h"
#include "../../ProjectInstaller.h"
#include "../../Json/JsonProtocol.h"
#include <boost/json.hpp>

UtilHandlers::UtilHandlers()
	: m_messageHandler(ProjectContext::instance().GetClass<MessageHandler>()){

}

void UtilHandlers::RegisterSetSessiontName() {
	std::weak_ptr<UtilHandlers> weakSelf = shared_from_this();

	m_messageHandler->RegisterHandler(JsonProtocol::ClientMessage::SET_NAME, [weakSelf](std::shared_ptr<Session> session, const boost::json::object& obj) {
		if (auto self = weakSelf.lock()) {
			//名前を設定する
			boost::json::object response = session->SetName(obj);

			//クライアントに成否通知を送る
			session->Send(response);
		}
		});
}
