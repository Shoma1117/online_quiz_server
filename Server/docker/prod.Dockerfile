FROM ubuntu:24.04

RUN apt-get update && apt-get install -y \
    g++-14 \
    clang-17 \
    cmake \
    ninja-build \
    libboost-all-dev \
    libssl-dev \
    gdb

RUN update-alternatives --install /usr/bin/g++ g++ /usr/bin/g++-14 100

WORKDIR /app

#本番用ではビルドも行い、Dockerイメージに含める
COPY game_settings ./game_settings
COPY src ./src
COPY build ./build

RUN chmod +x /app/build/buildGs.sh

WORKDIR /app/build
RUN cmake -B . -S . -G Ninja -DCMAKE_BUILD_TYPE=Release && \
    cmake --build .

#設定ファイルの環境変数を設定する
ENV ROOM_SETTING_PATH=/app/game_settings/RoomSetting.json
ENV ERROR_MESSAGE_PATH=/app/src/Json/ErrorMessage.json
ENV LLM_PROMPTS_PATH=/app/game_settings/LLMPrompts.json

EXPOSE 8080

WORKDIR /app

CMD ["./build/bin/QuizGs"]