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