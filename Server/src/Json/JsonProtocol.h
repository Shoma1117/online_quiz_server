#pragma once
#include <string_view>

namespace JsonProtocol {
	/// <summary>
	/// クライアント←→サーバーで共通で使用するjsonのkey
	/// </summary>
	namespace Field {
		constexpr std::string_view TYPE = "type";
		constexpr std::string_view ROOM_ID = "roomId";
		constexpr std::string_view ROOM_NAME = "roomName";
		constexpr std::string_view NICK_NAME = "nickName";
		constexpr std::string_view PLAYER_NAME = "playerName";
		constexpr std::string_view PLAYER_LIST = "playerList";
		constexpr std::string_view CATEGORY = "category";
		constexpr std::string_view HOST_NAME = "hostName";
		constexpr std::string_view PLAYER_COUNT = "playerCount";
		constexpr std::string_view CURRENT_COUNT = "currentCount";
		constexpr std::string_view ROOMS = "rooms";
		constexpr std::string_view MESSAGE = "message";
		constexpr std::string_view CHAT = "chat";
		constexpr std::string_view ROLE = "role";
		constexpr std::string_view TOPIC = "topic";
		constexpr std::string_view QUESTION = "question";
		constexpr std::string_view ANSWER = "answer";
		constexpr std::string_view PLAYER_NICKNAME = "playerNickName";
		constexpr std::string_view CORRECT = "correct";
		constexpr std::string_view PLAYER_ID = "playerId";
		constexpr std::string_view CORRECT_ANSWER = "correctAnswer";
		constexpr std::string_view TIME_LIMIT = "timeLimit";
		constexpr std::string_view VOTABLE_PLAYERS = "votablePlayers";
		constexpr std::string_view TARGET_PLAYER_ID = "targetPlayerId";
		constexpr std::string_view VOTES = "votes";
		constexpr std::string_view INSIDER_ID = "insiderId";
		constexpr std::string_view INSIDER_NICKNAME = "insiderNickName";
		constexpr std::string_view INSIDER_CAUGHT = "insiderCaught";
		constexpr std::string_view WINNER_TEAM = "winnerTeam";
		constexpr std::string_view REASON = "reason";
	}

	/// <summary>
	/// クライアント→サーバーで使用するjsonのkey
	/// </summary>
	namespace ClientMessage {
		constexpr std::string_view SET_NAME = "SET_NAME";
		constexpr std::string_view CREATE_ROOM = "CREATE_ROOM";
		constexpr std::string_view JOIN_ROOM = "JOIN_ROOM";
		constexpr std::string_view GET_ROOM_LIST = "GET_ROOM_LIST";
		constexpr std::string_view LEAVE_ROOM = "LEAVE_ROOM";
		constexpr std::string_view DELETE_ROOM = "DELETE_ROOM";
		constexpr std::string_view START_GAME = "START_GAME";
		constexpr std::string_view ASK_QUESTION = "ASK_QUESTION";
		constexpr std::string_view SUBMIT_ANSWER = "SUBMIT_ANSWER";
		constexpr std::string_view VOTE_INSIDER = "VOTE_INSIDER";
		constexpr std::string_view RESTART_GAME = "RESTART_GAME";
	}

	/// <summary>
	/// サーバー→クライアントで使用するjsonのkey
	/// </summary>
	namespace ServerMessage {
		constexpr std::string_view ROOM_CREATED = "ROOM_CREATED";
		constexpr std::string_view PLAYER_JOINED = "PLAYER_JOINED";
		constexpr std::string_view ROOM_WILL_DELETE = "ROOM_WILL_DELETE";
		constexpr std::string_view ROOM_DELETED = "ROOM_DELETED";
		constexpr std::string_view ROOM_LIST = "ROOM_LIST";
		constexpr std::string_view PLAYER_LEFT = "PLAYER_LEFT";
		constexpr std::string_view NAME_SET = "NAME_SET";
		constexpr std::string_view LEFT_ROOM = "LEFT_ROOM";
		constexpr std::string_view GAME_START = "GAME_STARTED";
		constexpr std::string_view ROLE_ASSIGNED = "ROLE_ASSIGNED";
		constexpr std::string_view LLM_ANSWER = "LLM_ANSWER";
		constexpr std::string_view ANSWER_RESULT = "ANSWER_RESULT";
		constexpr std::string_view VOTING_STARTED = "VOTING_STARTED";
		constexpr std::string_view VOTE_ACCEPTED = "VOTE_ACCEPTED";
		constexpr std::string_view GAME_ENDED = "GAME_ENDED";
		constexpr std::string_view GAME_RESTARTED = "GAME_RESTARTED";
	}

	/// <summary>
	/// サーバー→クライアントに送るエラーメッセージjsonのkey。valueはErrorMessage.jsonに定義しているため、keyを合わせる必要あり。要改善かも
	/// </summary>
	namespace ServerErrorMessageType {
		constexpr std::string_view ROOM_NOT_FOUND = "ROOM_NOT_FOUND";		//部屋が見つからないとき
		constexpr std::string_view ROOM_MAX_PLAYERS = "ROOM_MAX_PLAYERS";	//部屋が満員だった時
		constexpr std::string_view NOT_HOST = "NOT_HOST";					//ホストしかできない操作をホスト以外が行おうとしたとき
		constexpr std::string_view NOT_IN_ROOM = "NOT_IN_ROOM";				//部屋に参加していないにも関わらず部屋に入っていないとできない操作をしたとき
		constexpr std::string_view YOU_IN_ROOM = "YOU_IN_ROOM";				//すでに部屋に参加しているとき
		constexpr std::string_view NOT_SET_NAME = "NOT_SET_NAME";			//名前が設定されていないとき
		constexpr std::string_view NOT_QUESTIONING_PHASE = "NOT_QUESTIONING_PHASE";	//質問フェーズではないとき
		constexpr std::string_view ALREADY_ANSWERED = "ALREADY_ANSWERED";	//既に正解が出ているとき
		constexpr std::string_view EMPTY_ANSWER = "EMPTY_ANSWER";			//回答が空のとき
		constexpr std::string_view NOT_VOTING_PHASE = "NOT_VOTING_PHASE";	//投票フェーズではないとき
		constexpr std::string_view INVALID_VOTE_TARGET = "INVALID_VOTE_TARGET";	//無効な投票対象
		constexpr std::string_view ALREADY_VOTED = "ALREADY_VOTED";			//既に投票済み
		constexpr std::string_view INSUFFICIENT_PLAYERS = "INSUFFICIENT_PLAYERS";	//プレイヤーが足りない
	}
}