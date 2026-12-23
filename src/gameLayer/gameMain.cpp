#include <raylib.h>
#include <gameMain.h>
#include <iostream>
#include <fstream>
#include <asserts.h>

struct GameData 
{
	float playerX = 100;
	float playerY = 100;
}gameData;


bool initGame() {
	return true;
}

bool updateGame()
{
	float deltaTime = GetFrameTime();
	if (deltaTime > 1.f / 5) {deltaTime = 1/5.f; }
	if (IsKeyDown(KEY_D)) { gameData.playerX += 200*deltaTime; }
	if (IsKeyDown(KEY_W)) { gameData.playerY -= 200*deltaTime; }
	if (IsKeyDown(KEY_A)) { gameData.playerX -= 200*deltaTime; }
	if (IsKeyDown(KEY_S)) { gameData.playerY += 200*deltaTime; }

	DrawRectangle(gameData.playerX, gameData.playerY, 100, 100, { 255, 0, 0, 127 });
	

	return true;
}

bool closeGame()
{
	std::ofstream f(RESOURCES_PATH "f.txt");
	f << "\nCLOSED\n";
	f.close();
	return true;
}