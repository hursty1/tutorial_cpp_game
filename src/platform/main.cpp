#include <iostream>
#include <raylib.h>
#include <imgui.h>
#include <rlImGui.h>
#include <array>
#include <imguiThemes.h>
#include <gameMain.h>

int main()
{

#if PRODUCTION_BUILD == 1
	SetTraceLogCallback(LOG_NONE);
#endif

	SetConfigFlags(FLAG_WINDOW_RESIZABLE);
	int WindowHeight = 400*2;
	int WindowWidth = 800*2;
	InitWindow(WindowWidth, WindowHeight, "window name");
	SetExitKey(KEY_NULL);
	SetTargetFPS(240);

	#pragma region imgui
	rlImGuiSetup(true);
	ImGuiIO &io = ImGui::GetIO();
	io.FontGlobalScale = 2;
	io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;
	SetupImGuiStyle();
#pragma endregion

	if (!initGame())
	{
		return 0;
	}
	while (!WindowShouldClose())
	{
		BeginDrawing();
		ClearBackground(BLACK);

		rlImGuiBegin();
		ImGui::PushStyleColor(ImGuiCol_WindowBg, {});
		ImGui::PushStyleColor(ImGuiCol_DockingEmptyBg, {});
		ImGui::DockSpaceOverViewport(ImGui::GetMainViewport());
		ImGui::PopStyleColor(2);

		if (!updateGame())
		{
			CloseWindow();
		}
		// DrawFPS(GetScreenWidth() - 100,10);
		rlImGuiEnd();
		EndDrawing();
	}

	CloseWindow();
	closeGame();
	rlImGuiShutdown();
	return 0;
}