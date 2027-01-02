#pragma once

#include "RenderManager.h"
#include <SDL3_ttf/SDL_ttf.h>
#include <algorithm>
#include <cmath>
#include <string>

namespace MinigameDrawing
{
	inline constexpr float ScreenWidth = 1360.f;
	inline constexpr float ScreenHeight = 768.f;
	inline constexpr float Pi = 3.14159265358979323846f;
	inline constexpr const char* FontPath = "resources/fonts/hyperspace.ttf";

	inline void SetColor(SDL_Color color)
	{
		SDL_SetRenderDrawColor(RM->GetRenderer(), color.r, color.g, color.b, color.a);
	}

	inline void FillRect(const SDL_FRect& rect, SDL_Color color)
	{
		SetColor(color);
		SDL_RenderFillRect(RM->GetRenderer(), &rect);
	}

	inline void DrawText(const std::string& text, float x, float y, SDL_Color color, bool centered = false)
	{
		TTF_Font* font = RM->GetFont(FontPath);
		if (!font)
		{
			SDL_Log("Gameplay font '%s' is not loaded", FontPath);
			return;
		}

		SDL_Surface* surface = TTF_RenderText_Solid(font, text.c_str(), text.size(), color);
		if (!surface)
		{
			SDL_Log("Could not render gameplay text '%s': %s", text.c_str(), SDL_GetError());
			return;
		}

		SDL_Texture* texture = SDL_CreateTextureFromSurface(RM->GetRenderer(), surface);
		if (!texture)
		{
			SDL_Log("Could not create gameplay text texture: %s", SDL_GetError());
			SDL_DestroySurface(surface);
			return;
		}

		float textWidth = 0.f;
		float textHeight = 0.f;
		if (!SDL_GetTextureSize(texture, &textWidth, &textHeight))
		{
			SDL_Log("Could not read gameplay text texture size: %s", SDL_GetError());
			SDL_DestroySurface(surface);
			SDL_DestroyTexture(texture);
			return;
		}

		if (centered)
			x -= textWidth / 2.f;
		const SDL_FRect destination{ x, y, textWidth, textHeight };
		SDL_DestroySurface(surface);
		SDL_RenderTexture(RM->GetRenderer(), texture, nullptr, &destination);
		SDL_DestroyTexture(texture);
	}

	inline void DrawCircle(float x, float y, float radius, SDL_Color color)
	{
		SetColor(color);
		for (float offset = -radius; offset <= radius; offset += 1.f)
		{
			const float halfWidth = std::sqrt(std::max(0.f, radius * radius - offset * offset));
			SDL_RenderLine(RM->GetRenderer(), x - halfWidth, y + offset,
				x + halfWidth, y + offset);
		}
	}

	inline void DrawRing(float x, float y, float radius, SDL_Color color)
	{
		SetColor(color);
		for (float segment = 0.f; segment < 64.f; segment += 1.f)
		{
			const float firstAngle = 2.f * Pi * segment / 64.f;
			const float secondAngle = 2.f * Pi * (segment + 1.f) / 64.f;
			SDL_RenderLine(RM->GetRenderer(),
				x + std::cos(firstAngle) * radius, y + std::sin(firstAngle) * radius,
				x + std::cos(secondAngle) * radius, y + std::sin(secondAngle) * radius);
		}
	}

	inline float NormalizeAngle(float angle)
	{
		while (angle < 0.f)
			angle += 2.f * Pi;
		while (angle >= 2.f * Pi)
			angle -= 2.f * Pi;
		return angle;
	}

	inline float AngleDistance(float first, float second)
	{
		const float difference = std::fabs(NormalizeAngle(first) - NormalizeAngle(second));
		return std::min(difference, 2.f * Pi - difference);
	}
}
