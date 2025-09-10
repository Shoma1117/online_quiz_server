FROM ubuntu:24.04

RUN apt-get update && apt-get install -y \
    g++-13 \
    clang-17 \
    cmake \
    ninja-build \
    libboost-all-dev \
    gdb

RUN update-alternatives --install /usr/bin/g++ g++ /usr/bin/g++-13 100

WORKDIR /app

#本番用ではビルドも行い、Dockerイメージに含める
COPY src ./src
COPY build ./build

RUN chmod +x /app/build/buildGs.sh

WORKDIR /app/build
RUN cmake -B . -S . -G Ninja -DCMAKE_BUILD_TYPE=Release && \
    cmake --build .

EXPOSE 8080

WORKDIR /app

CMD ["./build/bin/QuizGs"]