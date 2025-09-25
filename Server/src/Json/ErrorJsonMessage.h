#pragma once
#include <boost//json.hpp>
#include <string>

/// <summary>
/// 処理に失敗した際、Jsonのエラーメッセージを作成するクラス
/// </summary>
class ErrorJsonMessage {
public:
	ErrorJsonMessage();
	~ErrorJsonMessage() = default;

	/// <summary>
	/// エラーレスポンスを作成する
	/// </summary>
	/// <param name="">エラーの種類</param>
	/// <returns>エラーのタイプとメッセージのjson</returns>
	boost::json::object CreateErrorMessage(const std::string_view errorType);

private:
	/// <summary>
	/// jsonファイルからエラーメッセージを読み込む
	/// </summary>
	void ReadErrorJson();

private:
	const std::string m_errorJsonPath;
	boost::json::object m_errorMessages;
};