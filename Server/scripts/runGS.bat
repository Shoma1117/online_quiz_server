@echo off
cd ../docker

echo Starting Game Server in Docker...
docker-compose exec game-server bash -c "cd build/bin && ./QuizGS"

pause