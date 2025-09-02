@echo off
cd ../docker

echo Building in Docker...
docker-compose exec game-server bash /app/server_src/buildGs.sh

echo Build complete!

pause