#pragma once

#include "MinigameDrawing.h"
#include <string>

class MinigameBase
{
protected:
	bool _gameOver = false;
	int _score = 0;
	std::string _result;
	float _gameStarted = 0.f;

	void FinishGame(const std::string& result)
	{
		_gameOver = true;
		_result = result;
	}

	virtual const char* GetGameOverTitle() const { return "FI DE LA RONDA"; }

	void RenderGameOver() const
	{
		SDL_Renderer* renderer = RM->GetRenderer();
		SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
		MinigameDrawing::FillRect(
			{ 0.f, 0.f, MinigameDrawing::ScreenWidth, MinigameDrawing::ScreenHeight },
			{ 0, 0, 0, 180 });

		MinigameDrawing::DrawText(GetGameOverTitle(), MinigameDrawing::ScreenWidth / 2.f, 275.f,
			{ 255, 255, 255, 255 }, true);
		MinigameDrawing::DrawText(_result, MinigameDrawing::ScreenWidth / 2.f, 330.f,
			{ 230, 235, 245, 255 }, true);
		MinigameDrawing::DrawText("Puntuacio: " + std::to_string(_score),
			MinigameDrawing::ScreenWidth / 2.f, 380.f, { 255, 225, 110, 255 }, true);
		MinigameDrawing::DrawText("R: tornar a jugar  |  ESC: selector de minijocs",
			MinigameDrawing::ScreenWidth / 2.f, 445.f, { 255, 255, 255, 255 }, true);
		SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_NONE);
	}

public:
	virtual ~MinigameBase() = default;
	virtual void Restart() = 0;
	virtual void Update(float deltaTime, float now) = 0;
	virtual void Render() const = 0;

	bool IsGameOver() const { return _gameOver; }
};
