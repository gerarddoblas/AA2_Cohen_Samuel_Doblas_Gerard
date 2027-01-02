#include "Speedgolf.h"

#include "InputManager.h"
#include "TimeManager.h"
#include <algorithm>
#include <cmath>

void Speedgolf::Restart()
{
	_gameOver = false;
	_result.clear();
	_score = 0;
	_gameStarted = TM.GetElapsedTime();
	_level = 0;
	_levelShots = 0;
	_totalShots = 0;
	_dragging = false;
	_mouseWasDown = IM->GetLeftClick();

	_levels[0] = { { 1220.f, 380.f }, {
		{ 400.f, 90.f, 70.f, 270.f },
		{ 720.f, 410.f, 70.f, 270.f },
		{ 960.f, 150.f, 65.f, 210.f }
	} };
	_levels[1] = { { 1190.f, 130.f }, {
		{ 330.f, 0.f, 70.f, 410.f },
		{ 620.f, 350.f, 70.f, 418.f },
		{ 900.f, 0.f, 70.f, 350.f }
	} };
	_levels[2] = { { 1210.f, 650.f }, {
		{ 330.f, 150.f, 260.f, 65.f },
		{ 700.f, 300.f, 70.f, 360.f },
		{ 950.f, 110.f, 260.f, 65.f }
	} };
	_levels[3] = { { 1210.f, 380.f }, {
		{ 300.f, 0.f, 65.f, 300.f },
		{ 300.f, 470.f, 65.f, 298.f },
		{ 560.f, 210.f, 65.f, 558.f },
		{ 820.f, 0.f, 65.f, 300.f },
		{ 820.f, 470.f, 65.f, 298.f },
		{ 1080.f, 210.f, 65.f, 558.f }
	} };
	LoadLevel();
}

void Speedgolf::LoadLevel()
{
	switch (_level)
	{
	case 0:
		_ball = { 120.f, 380.f };
		break;
	case 1:
		_ball = { 120.f, 650.f };
		break;
	case 2:
		_ball = { 120.f, 120.f };
		break;
	case 3:
		_ball = { 120.f, 380.f };
		break;
	default:
		FinishGame("Error: nivel de Speedgolf no valido.");
		return;
	}
	_velocity = { 0.f, 0.f };
	_levelShots = 0;
	_dragging = false;
}

void Speedgolf::Update(float deltaTime, float now)
{
	const bool mouseDown = IM->GetLeftClick();
	const float mouseX = IM->GetMouseX();
	const float mouseY = IM->GetMouseY();

	if (mouseDown && !_mouseWasDown)
	{
		const float dx = mouseX - _ball.x;
		const float dy = mouseY - _ball.y;
		if (dx * dx + dy * dy <= 30.f * 30.f)
			_dragging = true;
	}
	else if (!mouseDown && _mouseWasDown && _dragging)
	{
		const float dx = _ball.x - mouseX;
		const float dy = _ball.y - mouseY;
		const float length = std::sqrt(dx * dx + dy * dy);
		if (length > 1.f)
		{
			const float speed = std::min(length * 4.5f, 900.f);
			_velocity = { dx / length * speed, dy / length * speed };
			++_levelShots;
			++_totalShots;
		}
		_dragging = false;
	}
	_mouseWasDown = mouseDown;

	if (_velocity.x != 0.f || _velocity.y != 0.f)
	{
		const SDL_FPoint previousPosition = _ball;
		_ball.x += _velocity.x * deltaTime;
		_ball.y += _velocity.y * deltaTime;

		if (_ball.x < 28.f)
		{
			_ball.x = 28.f;
			_velocity.x *= -0.65f;
		}
		else if (_ball.x > MinigameDrawing::ScreenWidth - 28.f)
		{
			_ball.x = MinigameDrawing::ScreenWidth - 28.f;
			_velocity.x *= -0.65f;
		}
		if (_ball.y < 90.f)
		{
			_ball.y = 90.f;
			_velocity.y *= -0.65f;
		}
		else if (_ball.y > MinigameDrawing::ScreenHeight - 35.f)
		{
			_ball.y = MinigameDrawing::ScreenHeight - 35.f;
			_velocity.y *= -0.65f;
		}

		for (const SDL_FRect& obstacle : _levels[_level].obstacles)
		{
			float nearestX = _ball.x;
			if (nearestX < obstacle.x)
				nearestX = obstacle.x;
			else if (nearestX > obstacle.x + obstacle.w)
				nearestX = obstacle.x + obstacle.w;

			float nearestY = _ball.y;
			if (nearestY < obstacle.y)
				nearestY = obstacle.y;
			else if (nearestY > obstacle.y + obstacle.h)
				nearestY = obstacle.y + obstacle.h;
			const float dx = _ball.x - nearestX;
			const float dy = _ball.y - nearestY;
			if (dx * dx + dy * dy < 16.f * 16.f)
			{
				_ball = previousPosition;
				const float horizontalSpeed = _velocity.x < 0.f ? -_velocity.x : _velocity.x;
				const float verticalSpeed = _velocity.y < 0.f ? -_velocity.y : _velocity.y;
				if (horizontalSpeed > verticalSpeed)
					_velocity.x *= -0.65f;
				else
					_velocity.y *= -0.65f;
				break;
			}
		}

		const float friction = std::exp(-0.85f * deltaTime);
		_velocity.x *= friction;
		_velocity.y *= friction;
		const float horizontalSpeed = _velocity.x < 0.f ? -_velocity.x : _velocity.x;
		const float verticalSpeed = _velocity.y < 0.f ? -_velocity.y : _velocity.y;
		if (horizontalSpeed < 5.f && verticalSpeed < 5.f)
			_velocity = { 0.f, 0.f };
	}

	const SDL_FPoint hole = _levels[_level].hole;
	const float holeX = _ball.x - hole.x;
	const float holeY = _ball.y - hole.y;
	if (holeX * holeX + holeY * holeY <= 25.f * 25.f)
	{
		if (_level < 3)
		{
			++_level;
			LoadLevel();
		}
		else
		{
			const float elapsedSeconds = now - _gameStarted;
			_score = elapsedSeconds < 100.f
				? static_cast<int>(100000.f - elapsedSeconds * 1000.f) : 0;
			const int elapsedTenths = static_cast<int>(elapsedSeconds * 10.f + 0.5f);
			const std::string elapsedText = std::to_string(elapsedTenths / 10) + "." +
				std::to_string(elapsedTenths % 10);
			FinishGame("Temps total: " + elapsedText + " s, " +
				std::to_string(_totalShots) + " cops.");
		}
	}
}

void Speedgolf::Render() const
{
	MinigameDrawing::FillRect({ 0.f, 0.f, MinigameDrawing::ScreenWidth,
		MinigameDrawing::ScreenHeight }, { 80, 150, 76, 255 });
	MinigameDrawing::FillRect({ 0.f, 80.f, MinigameDrawing::ScreenWidth,
		MinigameDrawing::ScreenHeight - 115.f }, { 95, 170, 88, 255 });

	const Level& level = _levels[_level];
	for (const SDL_FRect& obstacle : level.obstacles)
		MinigameDrawing::FillRect(obstacle, { 70, 75, 78, 255 });

	MinigameDrawing::FillRect({ level.hole.x - 3.f, level.hole.y - 70.f, 6.f, 70.f },
		{ 240, 240, 235, 255 });
	MinigameDrawing::FillRect({ level.hole.x + 3.f, level.hole.y - 70.f, 38.f, 23.f },
		{ 230, 55, 45, 255 });
	MinigameDrawing::DrawCircle(level.hole.x, level.hole.y, 17.f, { 25, 30, 25, 255 });
	MinigameDrawing::DrawCircle(_ball.x, _ball.y, 12.f, { 245, 245, 235, 255 });

	if (_dragging)
	{
		MinigameDrawing::SetColor({ 255, 245, 130, 255 });
		SDL_RenderLine(RM->GetRenderer(), _ball.x, _ball.y, IM->GetMouseX(), IM->GetMouseY());
	}

	MinigameDrawing::DrawText("SPEEDGOLF  |  Nivell " + std::to_string(_level + 1) + "/4",
		30.f, 20.f, { 255, 255, 255, 255 });
	MinigameDrawing::DrawText("Cops: " + std::to_string(_totalShots), 30.f, 56.f,
		{ 255, 255, 255, 255 });
	MinigameDrawing::DrawText("Cops aquest nivell: " + std::to_string(_levelShots),
		MinigameDrawing::ScreenWidth - 300.f, 20.f, { 255, 255, 255, 255 });
	MinigameDrawing::DrawText("Clica la bola, arrossega per apuntar i deixa anar per colpejar  |  ESC: menu",
		MinigameDrawing::ScreenWidth / 2.f, 730.f, { 255, 255, 255, 255 }, true);
	if (_gameOver)
		RenderGameOver();
}
