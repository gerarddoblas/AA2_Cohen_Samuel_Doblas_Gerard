#pragma once

#include "RenderManager.h"
#include <string>

namespace MinigameDrawing
{
	constexpr float ScreenWidth = 1360.f;
	constexpr float ScreenHeight = 768.f;
	constexpr float Pi = 3.14159265358979323846f;
	constexpr const char* FontPath = "resources/fonts/hyperspace.ttf";

	void SetColor(SDL_Color color);
	void FillRect(const SDL_FRect& rect, SDL_Color color);
	void DrawText(const std::string& text, float x, float y, SDL_Color color, bool centered = false);
	void DrawCircle(float x, float y, float radius, SDL_Color color);
	void DrawRing(float x, float y, float radius, SDL_Color color);
	float NormalizeAngle(float angle);
	float AngleDistance(float first, float second);
}
