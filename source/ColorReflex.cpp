#include "ColorReflex.h"

#include "InputManager.h"
#include "TimeManager.h"
#include <algorithm>
#include <cstdlib>

void ColorReflex::Restart()
{
	_gameOver = false;
	_result.clear();
	_score = 0;
	_gameStarted = TM.GetElapsedTime();
	_changedAt = 0;
	_reactionMs = 0;
	_state = 0;

	_waitSeconds = 1.f + (rand() % 4001) / 1000.f;
}

void ColorReflex::Update(float, float now)
{
	if (_state == 0 && now - _gameStarted >= _waitSeconds)
	{
		_state = 1;
		_changedAt = now;
	}

	if (_state == 0)
	{
		if (IM->GetEvent(SDLK_SPACE, DOWN))
			FinishGame("Has premut massa aviat!");
		return;
	}

	if (_state == 1 && IM->GetEvent(SDLK_SPACE, DOWN))
	{
		_reactionMs = static_cast<int>((now - _changedAt) * 1000.f);
		_score = std::max(0, 1000 - _reactionMs);
		_state = 2;
		FinishGame("Temps de reaccio: " + std::to_string(_reactionMs) + " ms");
	}
}

void ColorReflex::Render() const
{
	const SDL_Color background = _state == 1
		? SDL_Color{ 38, 205, 94, 255 } : SDL_Color{ 53, 105, 190, 255 };
	MinigameDrawing::FillRect({ 0.f, 0.f, MinigameDrawing::ScreenWidth,
		MinigameDrawing::ScreenHeight }, background);

	MinigameDrawing::DrawText("COLOR REFLEX", MinigameDrawing::ScreenWidth / 2.f,
		90.f, { 255, 255, 255, 255 }, true);
	if (_state == 0)
		MinigameDrawing::DrawText("Espera que el color canviï i prem ESPAI",
			MinigameDrawing::ScreenWidth / 2.f, 340.f,
			{ 255, 255, 255, 255 }, true);
	else if (_state == 1)
		MinigameDrawing::DrawText("ARA! ESPAI!", MinigameDrawing::ScreenWidth / 2.f,
			340.f, { 255, 255, 255, 255 }, true);
	else
		MinigameDrawing::DrawText("Reaccio: " + std::to_string(_reactionMs) + " ms",
			MinigameDrawing::ScreenWidth / 2.f, 340.f, { 255, 255, 255, 255 }, true);

	MinigameDrawing::DrawText("ESPAI massa aviat = ronda perduda  |  ESC: menu",
		MinigameDrawing::ScreenWidth / 2.f, 710.f, { 230, 235, 245, 255 }, true);
	if (_gameOver)
		RenderGameOver();
}
