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