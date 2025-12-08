#include "./GameHandlers.h"
#include "../../ProjectInstaller.h"
#include "../../Json/JsonProtocol.h"
#include "../../Json/ErrorJsonMessage.h"
#include <boost/json.hpp>
#include <boost/asio/co_spawn.hpp>
#include <boost/asio/detached.hpp>

using namespace JsonProtocol;

GameHandlers::GameHandlers()
	: m_messageHandler(ProjectContext::instance().GetClass<MessageHandler>())
	, m_roomManager(ProjectContext::instance().GetClass<RoomManager>())
	, m_roomSettings(ProjectContext::instance().GetClass<RoomSettings>()) {

}

void GameHandlers::RegisterStartGame() {
	std::weak_ptr<GameHandlers> weakSelf = shared_from_this();
	auto errorMessage = ProjectContext::instance().GetClass<ErrorJsonMessage>();
	auto roomSettings = m_roomSettings;

	m_messageHandler->RegisterHandler(ClientMessage::START_GAME,
		[weakSelf, errorMessage, roomSettings](std::shared_ptr<Session> session, const boost::json::object& obj) {

		std::shared_ptr<Room> currentRoom = session->GetCurrentRoom().lock();
		if (!currentRoom) {
			session->Send(errorMessage->CreateErrorMessage(ServerErrorMessageType::NOT_IN_ROOM));
			return;
		}

		//ホストのみゲーム開始可能にする
		if (session->GetUuid() != currentRoom->GetHostUuid()) {
			session->Send(errorMessage->CreateErrorMessage(ServerErrorMessageType::NOT_HOST));
			return;
		}

		std::shared_ptr<GameManager> currentGame = currentRoom->GetGameManager().lock();
		if (!currentGame) {
			return;
		}

		//最小人数チェック
		auto sessions = currentRoom->GetSessions();
		if (static_cast<int32_t>(sessions.size()) < roomSettings->GetMinRoomPlayerNum()) {
			session->Send(errorMessage->CreateErrorMessage(ServerErrorMessageType::INSUFFICIENT_PLAYERS));
			return;
		}

		//プレイヤークラスを作成し、フェーズを役職決めフェーズへ遷移させる
		currentGame->CreatePlayers(sessions);
		boost::json::object response = currentGame->StartGame();

		currentRoom->Broadcast(response);
	});
}

void GameHandlers::RegisterAskQuestion() {
    std::weak_ptr<GameHandlers> weakSelf = shared_from_this();

    m_messageHandler->RegisterHandler(ClientMessage::ASK_QUESTION, [weakSelf](std::shared_ptr<Session> session, const boost::json::object& obj) {
        if (std::shared_ptr<Room> currentRoom = session->GetCurrentRoom().lock()) {
            if (std::shared_ptr<GameManager> currentGame = currentRoom->GetGameManager().lock()) {

                //質問を取得
                std::string question = obj.at(Field::QUESTION).as_string().c_str();
                std::string playerName = session->GetNickName();

                //非同期でLLMに質問して回答を取得
                boost::asio::co_spawn(
                    session->GetExecutor(),
                    [currentGame, currentRoom, question, playerName]() -> boost::asio::awaitable<void> {
                        //LLMに非同期で質問
                        std::string answer = co_await currentGame->AskQuestionAsync(question);

                        //全員に質問と回答をブロードキャスト
                        boost::json::object broadcast;
                        broadcast[Field::TYPE] = ServerMessage::LLM_ANSWER;
                        broadcast[Field::QUESTION] = question;
                        broadcast[Field::PLAYER_NICKNAME] = playerName;
                        broadcast[Field::ANSWER] = answer;

                        currentRoom->Broadcast(broadcast);
                    },
                    boost::asio::detached
                );
            }
        }
        });
}

void GameHandlers::RegisterSubmitAnswer() {
    std::weak_ptr<GameHandlers> weakSelf = shared_from_this();
    auto errorMessage = ProjectContext::instance().GetClass<ErrorJsonMessage>();

    m_messageHandler->RegisterHandler(ClientMessage::SUBMIT_ANSWER,
        [weakSelf, errorMessage](std::shared_ptr<Session> session, const boost::json::object& obj) {

        //ルーム・ゲーム取得
        std::shared_ptr<Room> currentRoom = session->GetCurrentRoom().lock();
        if (!currentRoom) {
            session->Send(errorMessage->CreateErrorMessage(ServerErrorMessageType::NOT_IN_ROOM));
            return;
        }
        std::shared_ptr<GameManager> currentGame = currentRoom->GetGameManager().lock();
        if (!currentGame) {
            return;
        }

        //フェーズチェック
        if (currentGame->GetCurrentPhase() != GamePhase::QUESTIONING) {
            session->Send(errorMessage->CreateErrorMessage(ServerErrorMessageType::NOT_QUESTIONING_PHASE));
            return;
        }

        //既回答チェック
        if (currentGame->IsAnswered()) {
            session->Send(errorMessage->CreateErrorMessage(ServerErrorMessageType::ALREADY_ANSWERED));
            return;
        }

        //回答取得・バリデーション
        std::string answer;
        try {
            answer = obj.at(Field::ANSWER).as_string().c_str();
        } catch (...) {
            session->Send(errorMessage->CreateErrorMessage(ServerErrorMessageType::EMPTY_ANSWER));
            return;
        }
        if (answer.empty()) {
            session->Send(errorMessage->CreateErrorMessage(ServerErrorMessageType::EMPTY_ANSWER));
            return;
        }

        std::string playerId = session->GetUuid();
        std::string playerName = session->GetNickName();

        //LLMに判定させる
        boost::asio::co_spawn(
            session->GetExecutor(),
            [currentGame, currentRoom, answer, playerId, playerName]() -> boost::asio::awaitable<void> {
                //レースコンディション対策
                if (currentGame->IsAnswered()) {
                    co_return;
                }

                //LLMに正誤判定を依頼
                bool isCorrect = co_await currentGame->CheckAnswerAsync(answer);

                //レスポンス作成
                boost::json::object broadcast;
                broadcast[Field::TYPE] = ServerMessage::ANSWER_RESULT;
                broadcast[Field::CORRECT] = isCorrect;
                broadcast[Field::PLAYER_ID] = playerId;
                broadcast[Field::PLAYER_NICKNAME] = playerName;

                if (isCorrect) {
                    //正解の場合
                    broadcast[Field::CORRECT_ANSWER] = currentGame->GetCurrentTopic();
                    currentGame->SetAnsweredPlayer(playerId, playerName);
                    currentRoom->Broadcast(broadcast);

                    //質問フェーズタイマーをキャンセルして投票フェーズへ遷移
                    currentGame->CancelPhaseTimer();
                    currentGame->TransitionToVoting();
                } else {
                    //不正解の場合
                    currentRoom->Broadcast(broadcast);
                }
            },
            boost::asio::detached
        );
    });
}

void GameHandlers::RegisterVoteInsider() {
    std::weak_ptr<GameHandlers> weakSelf = shared_from_this();
    auto errorMessage = ProjectContext::instance().GetClass<ErrorJsonMessage>();

    m_messageHandler->RegisterHandler(ClientMessage::VOTE_INSIDER,
        [weakSelf, errorMessage](std::shared_ptr<Session> session, const boost::json::object& obj) {

        //ルーム・ゲーム取得
        std::shared_ptr<Room> currentRoom = session->GetCurrentRoom().lock();
        if (!currentRoom) {
            session->Send(errorMessage->CreateErrorMessage(ServerErrorMessageType::NOT_IN_ROOM));
            return;
        }
        std::shared_ptr<GameManager> currentGame = currentRoom->GetGameManager().lock();
        if (!currentGame) {
            return;
        }

        //投票フェーズのみ受付する
        if (currentGame->GetCurrentPhase() != GamePhase::VOTING) {
            session->Send(errorMessage->CreateErrorMessage(ServerErrorMessageType::NOT_VOTING_PHASE));
            return;
        }

        //投票対象のプレイヤーIDを取得
        std::string targetPlayerId;
        try {
            targetPlayerId = obj.at(Field::TARGET_PLAYER_ID).as_string().c_str();
        } catch (...) {
            session->Send(errorMessage->CreateErrorMessage(ServerErrorMessageType::INVALID_VOTE_TARGET));
            return;
        }

        //投票対象が有効か確認
        if (!currentGame->IsValidVoteTarget(targetPlayerId)) {
            session->Send(errorMessage->CreateErrorMessage(ServerErrorMessageType::INVALID_VOTE_TARGET));
            return;
        }

        //既に投票済みか確認
        std::string voterId = session->GetUuid();
        if (currentGame->HasPlayerVoted(voterId)) {
            session->Send(errorMessage->CreateErrorMessage(ServerErrorMessageType::ALREADY_VOTED));
            return;
        }

        //投票を記録
        if (!currentGame->RecordVote(voterId, targetPlayerId)) {
            session->Send(errorMessage->CreateErrorMessage(ServerErrorMessageType::ALREADY_VOTED));
            return;
        }

        //VOTE_ACCEPTEDを投票者に送信
        boost::json::object response;
        response[Field::TYPE] = ServerMessage::VOTE_ACCEPTED;
        response[Field::TARGET_PLAYER_ID] = targetPlayerId;
        session->Send(response);

        //全員が投票完了したか確認
        if (currentGame->AreAllVotesCast()) {
            //投票フェーズタイマーをキャンセル
            currentGame->CancelPhaseTimer();
            //ゲーム終了メッセージを生成してブロードキャスト
            boost::json::object gameEndedMsg = currentGame->GenerateGameEndedMessage();
            currentRoom->Broadcast(gameEndedMsg);
        }
    });
}

void GameHandlers::RegisterRestartGame() {
    std::weak_ptr<GameHandlers> weakSelf = shared_from_this();
    auto errorMessage = ProjectContext::instance().GetClass<ErrorJsonMessage>();

    m_messageHandler->RegisterHandler(ClientMessage::RESTART_GAME,
        [weakSelf, errorMessage](std::shared_ptr<Session> session, const boost::json::object& obj) {

        //ルーム取得
        std::shared_ptr<Room> currentRoom = session->GetCurrentRoom().lock();
        if (!currentRoom) {
            session->Send(errorMessage->CreateErrorMessage(ServerErrorMessageType::NOT_IN_ROOM));
            return;
        }

        //ホストのみリセットできるように
        if (session->GetUuid() != currentRoom->GetHostUuid()) {
            session->Send(errorMessage->CreateErrorMessage(ServerErrorMessageType::NOT_HOST));
            return;
        }

        //ゲームをリセットする
        std::shared_ptr<GameManager> currentGame = currentRoom->GetGameManager().lock();
        if (!currentGame) {
            return;
        }
        currentGame->ResetGame();

        //全員にリスタート通知
        boost::json::object broadcast;
        broadcast[Field::TYPE] = ServerMessage::GAME_RESTARTED;
        broadcast[Field::ROOM_ID] = currentRoom->GetUuid();
        currentRoom->Broadcast(broadcast);
    });
}