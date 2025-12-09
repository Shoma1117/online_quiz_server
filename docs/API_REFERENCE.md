# オンラインクイズゲーム WebSocket APIリファレンス

## 概要

オンラインクイズゲームのWebSocket APIは、リアルタイムな双方向通信を提供し、ルーム管理とゲーム進行を実現します。

## APIメッセージ一覧

### クライアント→サーバー

| メッセージタイプ | 説明 | 権限 |
|-----------------|------|------|
| `SET_NAME` | プレイヤー名を設定 | 全員 |
| `GET_ROOM_LIST` | 公開ルーム一覧を取得 | 全員 |
| `CREATE_ROOM` | 新規ルームを作成 | 全員 |
| `JOIN_ROOM` | 既存ルームに参加 | 全員 |
| `LEAVE_ROOM` | ルームから退出 | 全員 |
| `DELETE_ROOM` | ルームを削除 | ホストのみ |
| `START_GAME` | ゲームを開始 | ホストのみ |
| `RESTART_GAME` | ゲームを再開 | ホストのみ |
| `ASK_QUESTION` | 質問を送信 | ゲーム参加者 |
| `SUBMIT_ANSWER` | 回答を送信 | ゲーム参加者 |
| `VOTE_INSIDER` | インサイダーに投票 | ゲーム参加者 |
| `chat` | チャットメッセージ送信 | ルーム参加者 |

### サーバー→クライアント

| イベントタイプ | 説明 | 配信対象 |
|---------------|------|---------|
| `NAME_SET` | プレイヤー名設定完了通知 | 個別 |
| `ROOM_LIST` | ルーム一覧データ | 個別 |
| `ROOM_CREATED` | ルーム作成完了通知 | 個別 |
| `PLAYER_JOINED` | プレイヤー参加通知 | ルーム全員 |
| `PLAYER_LEFT` | プレイヤー退出通知 | ルーム全員 |
| `LEFT_ROOM` | 退出完了通知 | 個別 |
| `ROOM_WILL_DELETE` | ルーム削除予告通知 | ルーム全員 |
| `ROOM_DELETED` | ルーム削除完了通知 | ルーム全員 |
| `GAME_STARTED` | ゲーム開始通知 | ルーム全員 |
| `ROLE_ASSIGNED` | 役割配布通知 | 個別 |
| `LLM_ANSWER` | AI回答の配信 | ルーム全員 |
| `ANSWER_RESULT` | 回答結果通知 | ルーム全員 |
| `VOTING_STARTED` | 投票フェーズ開始通知 | ルーム全員 |
| `VOTE_ACCEPTED` | 投票受付確認 | 個別 |
| `GAME_ENDED` | ゲーム終了通知 | ルーム全員 |
| `GAME_RESTARTED` | ゲーム再開通知 | ルーム全員 |
| `chat` | チャットメッセージ配信 | ルーム全員 |

## メッセージ詳細仕様

### プレイヤー設定API

#### SET_NAME
接続後、プレイヤー名を設定します。この名前はセッション全体で使用されます。

**リクエスト:**
```json
{
    "type": "SET_NAME",
    "nickName": "たろう"
}
```

**パラメータ:**
| パラメータ | 型 | 必須 | 説明 |
|-----------|-----|------|------|
| nickName | string | ✓ | プレイヤー名（最大20文字） |

**レスポンス:**
```json
{
    "type": "NAME_SET",
    "nickName": "たろう"
}
```

### ルーム管理API

#### GET_ROOM_LIST
公開されているルーム一覧を取得します。

**リクエスト:**
```json
{
    "type": "GET_ROOM_LIST"
}
```

**レスポンス:**
```json
{
    "type": "ROOM_LIST",
    "rooms": [
        {
            "roomId": "550e8400-e29b-41d4-a716-446655440000",
            "roomName": "たろうの部屋",
            "hostName": "たろう",
            "category": "動物",
            "playerCount": 2
        }
    ]
}
```

#### CREATE_ROOM
新しいルームを作成し、作成者がホストになります。

**リクエスト:**
```json
{
    "type": "CREATE_ROOM",
    "roomName": "たろうの部屋",
    "category": "動物"
}
```

**パラメータ:**
| パラメータ | 型 | 必須 | 説明 |
|-----------|-----|------|------|
| roomName | string | ✓ | ルーム名（最大50文字） |
| category | string | ✓ | カテゴリー（"動物", "食べ物", "日用品", "場所"） |

**レスポンス:**
```json
{
    "type": "ROOM_CREATED",
    "roomId": "550e8400-e29b-41d4-a716-446655440000"
}
```

#### JOIN_ROOM
既存のルームに参加します。

**リクエスト:**
```json
{
    "type": "JOIN_ROOM",
    "roomId": "550e8400-e29b-41d4-a716-446655440000"
}
```

**パラメータ:**
| パラメータ | 型 | 必須 | 説明 |
|-----------|-----|------|------|
| roomId | string | ✓ | ルームID（UUID形式） |

**成功レスポンス（全員に配信）:**
```json
{
    "type": "PLAYER_JOINED",
    "nickName": "じろう",
    "playerList": ["たろう", "じろう"],
    "currentCount": 2
}
```

#### LEAVE_ROOM
ルームから退出します。

**リクエスト:**
```json
{
    "type": "LEAVE_ROOM"
}
```

**レスポンス（退出者へ）:**
```json
{
    "type": "LEFT_ROOM"
}
```

**通知（残りメンバーに配信）:**
```json
{
    "type": "PLAYER_LEFT",
    "playerName": "じろう"
}
```

#### DELETE_ROOM
ルームを削除します（ホストのみ実行可能）。

**リクエスト:**
```json
{
    "type": "DELETE_ROOM"
}
```

**通知（削除予告、全員に配信）:**
```json
{
    "type": "ROOM_WILL_DELETE"
}
```

**通知（削除完了、全員に配信）:**
```json
{
    "type": "ROOM_DELETED"
}
```

#### chat
チャットメッセージを送信します。

**リクエスト:**
```json
{
    "type": "chat",
    "message": "こんにちは"
}
```

**通知（全員に配信）:**
```json
{
    "type": "chat",
    "nickName": "たろう",
    "message": "こんにちは"
}
```

### ゲーム進行API

#### START_GAME
ゲームを開始します（ホストのみ実行可能、最低3人必要）。

**リクエスト:**
```json
{
    "type": "START_GAME"
}
```

**レスポンス（全員に配信）:**
```json
{
    "type": "GAME_STARTED"
}
```

ゲーム開始後、各プレイヤーに役割が配布されます。

**役割配布（個別に送信）:**

インサイダーへ:
```json
{
    "type": "ROLE_ASSIGNED",
    "role": "INSIDER",
    "topic": "ねこ"
}
```

市民へ:
```json
{
    "type": "ROLE_ASSIGNED",
    "role": "CITIZEN"
}
```

#### RESTART_GAME
ゲームを再開します（ホストのみ実行可能）。

**リクエスト:**
```json
{
    "type": "RESTART_GAME"
}
```

**レスポンス（全員に配信）:**
```json
{
    "type": "GAME_RESTARTED",
    "roomId": "550e8400-e29b-41d4-a716-446655440000"
}
```

#### ASK_QUESTION
お題に関する質問を送信します（質問フェーズ中のみ）。

**リクエスト:**
```json
{
    "type": "ASK_QUESTION",
    "question": "それは生き物ですか？"
}
```

**AI回答（全員へ配信）:**
```json
{
    "type": "LLM_ANSWER",
    "question": "それは生き物ですか？",
    "playerNickName": "たろう",
    "answer": "はい"
}
```

#### SUBMIT_ANSWER
お題の答えを推測して送信します（質問フェーズ中のみ）。

**リクエスト:**
```json
{
    "type": "SUBMIT_ANSWER",
    "answer": "ねこ"
}
```

**結果通知（全員へ）:**

不正解の場合:
```json
{
    "type": "ANSWER_RESULT",
    "correct": false,
    "playerId": "550e8400-e29b-41d4-a716-446655440000",
    "playerNickName": "たろう"
}
```

正解の場合（投票フェーズへ移行）:
```json
{
    "type": "ANSWER_RESULT",
    "correct": true,
    "playerId": "550e8400-e29b-41d4-a716-446655440000",
    "playerNickName": "たろう",
    "correctAnswer": "ねこ"
}
```

### 投票フェーズAPI

正解が出ると投票フェーズが開始されます。

**投票開始通知（全員に配信）:**
```json
{
    "type": "VOTING_STARTED",
    "timeLimit": 60,
    "votablePlayers": [
        {"playerId": "550e8400-...", "nickName": "たろう"},
        {"playerId": "660e8400-...", "nickName": "じろう"},
        {"playerId": "770e8400-...", "nickName": "さぶろう"}
    ]
}
```

#### VOTE_INSIDER
インサイダーだと思うプレイヤーに投票します（投票フェーズ中のみ、1人1票）。

**リクエスト:**
```json
{
    "type": "VOTE_INSIDER",
    "targetPlayerId": "660e8400-e29b-41d4-a716-446655440001"
}
```

**レスポンス（投票者へ）:**
```json
{
    "type": "VOTE_ACCEPTED",
    "targetPlayerId": "660e8400-e29b-41d4-a716-446655440001"
}
```

### ゲーム終了

全員が投票を完了すると、ゲーム終了通知が配信されます。

**ゲーム終了（全員に配信）:**

投票完了時:
```json
{
    "type": "GAME_ENDED",
    "reason": "VOTING_COMPLETED",
    "votes": {
        "550e8400-...": ["660e8400-...", "770e8400-..."],
        "660e8400-...": ["550e8400-..."]
    },
    "insiderId": "660e8400-e29b-41d4-a716-446655440001",
    "insiderNickName": "じろう",
    "insiderCaught": true,
    "winnerTeam": "CITIZEN",
    "correctAnswer": "ねこ"
}
```

質問フェーズ時間切れ時:
```json
{
    "type": "GAME_ENDED",
    "reason": "TIME_LIMIT",
    "winnerTeam": "CITIZEN",
    "correctAnswer": "ねこ",
    "insiderId": "660e8400-e29b-41d4-a716-446655440001",
    "insiderNickName": "じろう",
    "insiderCaught": false
}
```

投票時間切れ時:
```json
{
    "type": "GAME_ENDED",
    "reason": "VOTING_TIMEOUT",
    "votes": {...},
    "insiderId": "660e8400-e29b-41d4-a716-446655440001",
    "insiderNickName": "じろう",
    "insiderCaught": false,
    "winnerTeam": "INSIDER",
    "correctAnswer": "ねこ"
}
```

**フィールド説明:**
| フィールド | 型 | 説明 |
|-----------|-----|------|
| `reason` | string | 終了理由（`VOTING_COMPLETED`, `TIME_LIMIT`, `VOTING_TIMEOUT`） |
| `votes` | object | 投票結果（被投票者ID → 投票者ID配列）※投票が行われた場合のみ |
| `insiderId` | string | インサイダーのプレイヤーID |
| `insiderNickName` | string | インサイダーのプレイヤー名 |
| `insiderCaught` | boolean | インサイダーが特定されたか |
| `winnerTeam` | string | 勝利チーム（`CITIZEN` または `INSIDER`） |
| `correctAnswer` | string | お題の正解 |

**勝敗判定:**
- `CITIZEN`勝利: お題を当てて、かつインサイダーを投票で特定 / 時間切れでお題が当てられなかった
- `INSIDER`勝利: お題は当てられたが、インサイダーが特定されなかった（最多得票者が別のプレイヤー、または同票）

## エラーハンドリング

### エラーレスポンス形式

エラー発生時は、`type`フィールドにエラーコードが設定されます。

```json
{
    "type": "ROOM_NOT_FOUND",
    "message": "部屋が見つかりません"
}
```

### エラーコード一覧

| コード | 説明 | 対処法 |
|--------|------|--------|
| `ROOM_NOT_FOUND` | ルームが存在しない | ルーム一覧を再取得 |
| `ROOM_MAX_PLAYERS` | ルームが満員（4人） | 他のルームを選択 |
| `NOT_HOST` | ホスト権限なし | ホストに操作を依頼 |
| `NOT_IN_ROOM` | ルームに参加していない | ルームに参加する |
| `YOU_IN_ROOM` | 既にルームに参加中 | 現在のルームを退出する |
| `NOT_SET_NAME` | プレイヤー名未設定 | SET_NAMEで名前を設定 |
| `INSUFFICIENT_PLAYERS` | プレイヤー不足（3人未満） | 追加プレイヤーを待つ |
| `NOT_QUESTIONING_PHASE` | 質問フェーズではない | 適切なフェーズを待つ |
| `ALREADY_ANSWERED` | 既に正解が出ている | 投票フェーズに進む |
| `EMPTY_ANSWER` | 回答が空 | 有効な回答を入力 |
| `NOT_VOTING_PHASE` | 投票フェーズではない | 適切なフェーズを待つ |
| `INVALID_VOTE_TARGET` | 無効な投票対象 | 有効なプレイヤーを選択 |
| `ALREADY_VOTED` | 既に投票済み | 結果を待つ |