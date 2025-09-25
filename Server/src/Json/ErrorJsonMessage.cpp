#include "ErrorJsonMessage.h"
#include "JsonProtocol.h"
#include <fstream>

ErrorJsonMessage::ErrorJsonMessage()
	:m_errorJsonPath("../../src/Json/ErrorMessage.json") { //UTF-8じゃないと開けないっぽいので注意
    ReadErrorJson();
}

boost::json::object ErrorJsonMessage::CreateErrorMessage(const std::string_view errorType) {
    namespace F = JsonProtocol::Field;

    //レスポンス作成
    boost::json::object response;
    response[F::TYPE] = errorType;
    response[F::MESSAGE] = m_errorMessages[errorType];

    return response;
}

void ErrorJsonMessage::ReadErrorJson() {
	//jsonファイルを読み込んでエラーメッセージを取得する
	std::ifstream file(m_errorJsonPath);

    if (!file.is_open()) {
        throw std::runtime_error("ErrorMessage.jsonが開けませんでした");
    }

    std::string message((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
    m_errorMessages = boost::json::parse(message).as_object();
}