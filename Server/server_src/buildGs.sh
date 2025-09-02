#!/bin/bash
cd /app/server_src
cmake -B out -G Ninja
cmake --build out