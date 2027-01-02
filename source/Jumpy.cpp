#include "Jumpy.h"

#include "InputManager.h"
#include "TimeManager.h"
#include <algorithm>
#include <cstdlib>
#include <utility>

void Jumpy::Restart()
{
	_gameOver = false;
	_result.clear();
	_score = 0;
	_gameStarted = TM.GetElapsedTime();
	_playerX = 680.f;
	_playerLane = 7;
	_distance = 0;
	for (int lane = 0; lane < 8; ++lane)
		_lanes[lane] = CreateLane(lane == 7);
}

Jumpy::Lane Jumpy::CreateLane(bool forceSafe)
{
	Lane lane;
	if (forceSafe)
		return lane;

	if (rand() % 100 >= 72)
		return lane;

	lane.hasCars = true;
	lane.speed = (115.f + rand() % 126) * (rand() % 2 == 0 ? 1.f : -1.f);

	const int carCount = 2 + rand() % 2;
	for (int i = 0; i < carCount; ++i)
	{
		const float slotWidth = MinigameDrawing::ScreenWidth / carCount;
		const float offset = rand() / (RAND_MAX + 1.f) * slotWidth * 0.55f;
		lane.cars.push_back({ slotWidth * i + offset, 65.f + rand() % 51 });
	}
	return lane;
}

void Jumpy::Update(float deltaTime, float)
{
	for (Lane& lane : _lanes)
	{
		if (!lane.hasCars)
			continue;
		for (Car& car : lane.cars)
		{
			car.x += lane.speed * deltaTime;
			if (lane.speed > 0.f && car.x > MinigameDrawing::ScreenWidth + car.width)
				car.x = -car.width;
			else if (lane.speed < 0.f && car.x + car.width < 0.f)
				car.x = MinigameDrawing::ScreenWidth;
		}
	}

	if (IM->GetEvent(SDLK_A, DOWN))
		_playerX = std::max(55.f, _playerX - 82.f);
	if (IM->GetEvent(SDLK_D, DOWN))
		_playerX = std::min(MinigameDrawing::ScreenWidth - 55.f, _playerX + 82.f);
	if (IM->GetEvent(SDLK_S, DOWN))
		_playerLane = std::min(7, _playerLane + 1);
	if (IM->GetEvent(SDLK_W, DOWN))
	{
		if (_playerLane == 0)
		{
			++_distance;
			for (int lane = 7; lane > 0; --lane)
				_lanes[lane] = std::move(_lanes[lane - 1]);
			_lanes[0] = CreateLane();
		}
		else
		{
			--_playerLane;
		}
		_score = _distance;
	}

	const Lane& currentLane = *(_lanes.begin() + _playerLane);
	for (const Car& car : currentLane.cars)
	{
		if (_playerX + 18.f > car.x && _playerX - 18.f < car.x + car.width)
		{
			FinishGame("Un cotxe t'ha atropellat.");
			return;
		}
	}
}

void Jumpy::Render() const
{
	MinigameDrawing::FillRect({ 0.f, 0.f, MinigameDrawing::ScreenWidth,
		MinigameDrawing::ScreenHeight }, { 45, 115, 60, 255 });
	for (int index = 0; index < 8; ++index)
	{
		const float y = 125.f + index * 70.f;
		if (_lanes[index].hasCars)
		{
			MinigameDrawing::FillRect({ 0.f, y, MinigameDrawing::ScreenWidth, 70.f },
				{ 62, 66, 72, 255 });
			MinigameDrawing::SetColor({ 205, 200, 150, 255 });
			SDL_RenderLine(RM->GetRenderer(), 0.f, y + 35.f,
				MinigameDrawing::ScreenWidth, y + 35.f);
			for (const Car& car : _lanes[index].cars)
				MinigameDrawing::FillRect({ car.x, y + 17.f, car.width, 36.f },
					{ 195, 55, 48, 255 });
		}
		else
		{
			MinigameDrawing::FillRect({ 0.f, y, MinigameDrawing::ScreenWidth, 70.f },
				{ 65, 145, 75, 255 });
		}
	}

	const float playerY = 160.f + _playerLane * 70.f;
	MinigameDrawing::FillRect({ _playerX - 18.f, playerY - 20.f, 36.f, 40.f },
		{ 245, 220, 80, 255 });
	MinigameDrawing::DrawText("JUMPY  |  Distancia: " + std::to_string(_distance),
		30.f, 20.f, { 255, 255, 255, 255 });
	MinigameDrawing::DrawText("W: endavant  A: esquerra  S: enrere  D: dreta  |  ESC: menu",
		MinigameDrawing::ScreenWidth / 2.f, 730.f, { 255, 255, 255, 255 }, true);
	if (_gameOver)
		RenderGameOver();
}
