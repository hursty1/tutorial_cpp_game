#include <raylib.h>
#include <gameMain.h>
#include <iostream>
#include <fstream>
#include <asserts.h>
#include <assetManager.h>
#include <blocks.h>
#include "gameMap.h"
#include <helpers.h>
#include <imgui.h>
#include <blocks.h>
#include <raymath.h>
#include <cstdlib>
#include <random>
#include <randomStuff.h>

struct GameData 
{
	GameMap gameMap;
	GameMap backgroundMap;
	Camera2D camera;
	float movementSpeed = 7.f;
	int currentBlock = Block::dirt;
	std::ranlux24_base rng{std::random_device{}()};

}gameData;

AssetManager assetManager;

bool initGame() {
	assetManager.loadAll();

	std::ranlux24_base rng(std::random_device{}());
	


	gameData.gameMap.create(30, 10);
	gameData.backgroundMap.create(30,10);
	for (int x = 0; x < gameData.backgroundMap.h; x++)
	{
		gameData.backgroundMap.getBlocUnsafe(x, 1).type = BackgroundBlock::dirtWall;	
	}
	for (int y = 0; y < gameData.gameMap.h; y++)
		for (int x = 0; x < gameData.gameMap.w; x++)
		{
			float s = (std::sin(x) + 1.f)*.2f;
 
			if (gameData.gameMap.h - (gameData.gameMap.h * 0.3 * s) - gameData.gameMap.h * 0.5 < y)
			{
				gameData.gameMap.getBlocUnsafe(x, y).type = Block::dirt;
			}
			else
			{
				gameData.gameMap.getBlocUnsafe(x, y).type = Block::air;		
		}
	}

	gameData.camera.target = {5,5};
	gameData.camera.rotation = 0.f;
	gameData.camera.zoom = 50.0f;

	return true;
}

bool updateGame()
{
	float deltaTime = GetFrameTime();
	if (deltaTime > 1.f / 5) {deltaTime = 1/5.f;}

	gameData.camera.offset = {
		GetScreenWidth()/2.0f, GetScreenHeight()/2.0f
	};

	ClearBackground({75, 75, 150, 255});

	BeginMode2D(gameData.camera);

#pragma region cameraMovement;
	if (IsKeyDown(KEY_LEFT)) gameData.camera.target.x -= gameData.movementSpeed * deltaTime;
	if (IsKeyDown(KEY_RIGHT)) gameData.camera.target.x += gameData.movementSpeed * deltaTime;
	if (IsKeyDown(KEY_UP)) gameData.camera.target.y -= gameData.movementSpeed * deltaTime;
	if (IsKeyDown(KEY_DOWN)) gameData.camera.target.y += gameData.movementSpeed * deltaTime;
#pragma endregion;
	
	Vector2 worldPos = GetScreenToWorld2D(GetMousePosition(), gameData.camera);
	int blockX = (int)floor(worldPos.x);
	int blockY = (int)floor(worldPos.y);

#pragma region debugPannel
	ImGui::SetNextWindowBgAlpha(0.35f);
	ImGui::Begin("Debug Pannel");
	
	ImGui::SliderFloat("Zoom", &gameData.camera.zoom, 0.f, 200.f);
	ImGui::SliderFloat("Movement Speed", &gameData.movementSpeed, 0.f, 21.f);
	ImGui::Text("Mouse Pos %d:%d", blockX, blockY);
	ImGui::Combo("Blocks", &gameData.currentBlock, BlockNames, Block::BLOCKS_COUNT);
	ImGui::End();

#pragma endregion

#pragma region draw map

	Vector2 topLeftView = GetScreenToWorld2D({0,0}, gameData.camera);
	Vector2 bottomRightView = GetScreenToWorld2D({(float)GetScreenWidth(), (float)GetScreenHeight()}, gameData.camera);
	int startXView = (int)floorf(topLeftView.x -1);
	int startYView = (int)floorf(topLeftView.y - 1);
	int endXView = (int)floorf(bottomRightView.x + 1);
	int endYView = (int)floorf(bottomRightView.y + 1);

	startXView = Clamp(startXView, 0, gameData.gameMap.w - 1);
	endXView = Clamp(endXView, 0, gameData.gameMap.w -1);
	startYView = Clamp(startYView, 0, gameData.gameMap.h - 1);
	endYView = Clamp(endYView, 0, gameData.gameMap.h -1);
#pragma region background Render
	for (int y = startYView; y <= endYView; y++)
	{
		for (int x = startXView ; x <= endXView; x++)
		{
			auto &b = gameData.backgroundMap.getBlocUnsafe(x, y);
			if (b.type != BackgroundBlock::air)
			{
				int rnd = 0;
				DrawTexturePro(
					assetManager.backGroundTextures,
					getTextureAtlas(b.type, rnd*32, 32, 32),
					{(float)x, (float)y, 1, 1},
					{0, 0},
					0.0f,
					WHITE
				);
			}
		}
	}
#pragma endregion
	for (int y = startYView; y <= endYView; y++)
	{
		for (int x = startXView ; x <= endXView; x++)
		{
			auto &b = gameData.gameMap.getBlocUnsafe(x, y);
			if (b.type != Block::air)
			{
				if (b.type == Block::woodLog)
				{//render tree conditionally
					int randomNumber = y % 4; //controls it from cycling
					auto t = randomNumber * 32;
					int atlasX = 0;
					bool logAbove = gameData.gameMap.getBlockSafe(x, y-1)->type == Block::woodLog;
					bool logBelow = gameData.gameMap.getBlockSafe(x, y+1)->type == Block::woodLog;

					bool leavesAbove = gameData.gameMap.getBlockSafe(x, y-1)->type == Block::leaves;
					bool leavesLeft = gameData.gameMap.getBlockSafe(x-1, y)->type == Block::leaves;
					bool leavesRight = gameData.gameMap.getBlockSafe(x+1, y)->type == Block::leaves;
					//conditionally select the X in the atlas
					if (!logBelow && !logAbove)
					{ //if the blow below is not a log make it a stump
						atlasX = 7;
					}
					else if (!logBelow)
					{ //if the blow below is not a log make it a stump
						atlasX = 4;
					}
					else if (leavesLeft && leavesRight && leavesAbove)
    				{
						atlasX = 5;
					}
					else if (leavesLeft && leavesRight)
					{
						atlasX = 1;
					}
					
					else if (leavesRight)
					{ //leaves only on the right
						atlasX = 2;
					}
					else if (leavesLeft)
					{ //leaves only on the right
						atlasX = 3;
					}

					atlasX *= 32;
					DrawTexturePro(
						assetManager.treeTexture,
						{(float)atlasX,(float)t, 32, 32},
						{(float)x, (float)y, 1, 1},
						{0, 0},
						0.0f,
						WHITE
					);
				}
				else
				{
					int rnd = getBlockVariation(x, y);
					if (b.type == Block::door){ //except doors
						rnd = 0;
					}
					DrawTexturePro(
						assetManager.textures,
						getTextureAtlas(b.type, rnd, 32, 32),
						{(float)x, (float)y, 1, 1},
						{0, 0},
						0.0f,
						WHITE
					);

				}
				
			}
			
		}
	}

#pragma endregion
#pragma region Mouse
	if (IsMouseButtonDown(MOUSE_BUTTON_LEFT))
	{
		auto b = gameData.gameMap.getBlockSafe(blockX, blockY);
		
		
		if(b)
		{
			*b = {};
		}
	}
	if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT))
	{
		auto b = gameData.gameMap.getBlockSafe(blockX, blockY);
		if(b)
		{
			b->type = gameData.currentBlock;
		}
	}
#pragma endregion
	DrawTexturePro(
		assetManager.frame,
		{0, 0, (float)assetManager.frame.width, (float)assetManager.frame.height},
		{(float)blockX, (float)blockY, 1, 1},
		{0, 0},
		0.0f,
		WHITE
	);
	EndMode2D();
	return true;
}

bool closeGame()
{
	std::ofstream f(RESOURCES_PATH "f.txt");
	f << "\nCLOSED\n";
	f.close();
	return true;
}
