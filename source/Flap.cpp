#include "Flap.h"

#include "InputManager.h"
#include "TimeManager.h"
#include <cstdlib>

void Flap::Restart()
{
	_gameOver = false;
	_result.clear();
	_score = 0;
	_gameStarted = TM.GetElapsedTime();
	_birdY = 384.f;
	_birdVelocity = 0.f;
	_spawnTimer = 1.1f;
	_pipes.clear();

	_pipes.push_back({ 920.f, 245.f + rand() % 256, false });
}

void Flap::Update(float deltaTime, float)
{
	if (IM->GetEvent(SDLK_SPACE, DOWN))
		_birdVelocity = -390.f;

	_birdVelocity += 1050.f * deltaTime;
	_birdY += _birdVelocity * deltaTime;
	_spawnTimer += deltaTime;

	if (_spawnTimer >= 1.65f)
	{
		_pipes.push_back({ 1450.f, 230.f + rand() % 271, false });
		_spawnTimer = 0.f;
	}

	const float birdX = 230.f;
	const float birdRadius = 21.f;
	for (Pipe& pipe : _pipes)
	{
		pipe.x -= 250.f * deltaTime;
		if (!pipe.passed && pipe.x + 82.f < birdX)
		{
			pipe.passed = true;
			++_score;
		}

		const bool overlapsBird = pipe.x < birdX + birdRadius && pipe.x + 82.f > birdX - birdRadius;
		const bool hitsPipe = _birdY - birdRadius < pipe.gapY - 105.f ||
			_birdY + birdRadius > pipe.gapY + 105.f;
		if (overlapsBird && hitsPipe)
		{
			FinishGame("Has xocat un obstacle.");
			return;
		}
	}

	for (auto pipe = _pipes.begin(); pipe != _pipes.end();)
	{
		if (pipe->x < -90.f)
			pipe = _pipes.erase(pipe);
		else
			++pipe;
	}

	if (_birdY - birdRadius <= 72.f || _birdY + birdRadius >= 700.f)
		FinishGame("Has xocat el sostre o el terra.");
}

void Flap::Render() const
{
	MinigameDrawing::FillRect({ 0.f, 0.f, MinigameDrawing::ScreenWidth,
		MinigameDrawing::ScreenHeight }, { 105, 195, 230, 255 });
	MinigameDrawing::FillRect({ 0.f, 70.f, MinigameDrawing::ScreenWidth, 4.f },
		{ 245, 245, 245, 255 });
	MinigameDrawing::FillRect({ 0.f, 700.f, MinigameDrawing::ScreenWidth, 68.f },
		{ 75, 160, 70, 255 });

	for (const Pipe& pipe : _pipes)
	{
		MinigameDrawing::FillRect({ pipe.x, 70.f, 82.f, pipe.gapY - 175.f },
			{ 45, 155, 70, 255 });
		MinigameDrawing::FillRect({ pipe.x, pipe.gapY + 105.f, 82.f,
			700.f - (pipe.gapY + 105.f) }, { 45, 155, 70, 255 });
	}

	MinigameDrawing::DrawCircle(230.f, _birdY, 21.f, { 255, 215, 55, 255 });
	MinigameDrawing::DrawText("FLAP  |  Punts: " + std::to_string(_score),
		30.f, 24.f, { 20, 45, 60, 255 });
	MinigameDrawing::DrawText("ESPAI: saltar  |  ESC: menu",
		30.f, 738.f, { 255, 255, 255, 255 });
	if (_gameOver)
		RenderGameOver();
}
