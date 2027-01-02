#include "KnifeThrow.h"

#include "InputManager.h"
#include "TimeManager.h"
#include <algorithm>
#include <cstdlib>

void KnifeThrow::Restart()
{
	_gameOver = false;
	_result.clear();
	_score = 0;
	_gameStarted = TM.GetElapsedTime();
	_treeRotation = 0.f;
	_rotationSpeed = 1.f;
	_rotationChangeTimer = 1.5f;
	_knivesRemaining = 8;
	_knifeInFlight = false;
	_mouseWasDown = IM->GetLeftClick();
	_flightProgress = 0.f;
	_stuckKnives.clear();
}

void KnifeThrow::Update(float deltaTime, float)
{
	_treeRotation = MinigameDrawing::NormalizeAngle(_treeRotation + _rotationSpeed * deltaTime);
	_rotationChangeTimer -= deltaTime;
	if (_rotationChangeTimer <= 0.f)
	{
		_rotationSpeed = (0.7f + (rand() % 111) / 100.f) * (rand() % 2 == 0 ? 1.f : -1.f);
		_rotationChangeTimer = 1.f + (rand() % 201) / 100.f;
	}

	const bool mouseDown = IM->GetLeftClick();
	if (!_knifeInFlight && _knivesRemaining > 0 && mouseDown && !_mouseWasDown)
	{
		_knifeInFlight = true;
		_flightProgress = 0.f;
		--_knivesRemaining;
	}
	_mouseWasDown = mouseDown;

	if (!_knifeInFlight)
		return;

	_flightProgress += deltaTime / 0.28f;
	if (_flightProgress < 1.f)
		return;

	_knifeInFlight = false;
	const float impactAngle = MinigameDrawing::NormalizeAngle(MinigameDrawing::Pi / 2.f - _treeRotation);
	const bool hitsKnife = std::any_of(_stuckKnives.begin(), _stuckKnives.end(),
		[impactAngle](float angle) { return MinigameDrawing::AngleDistance(angle, impactAngle) < 0.23f; });
	if (hitsKnife)
	{
		FinishGame("El ganivet ha colpejat un altre ganivet.");
		return;
	}

	_stuckKnives.push_back(impactAngle);
	++_score;
	const bool hitsApple = std::any_of(_appleAngles.begin(), _appleAngles.end(),
		[impactAngle](float angle) { return MinigameDrawing::AngleDistance(angle, impactAngle) < 0.25f; });
	if (hitsApple)
		_score += 4;

	if (_knivesRemaining == 0)
		FinishGame("Ronda completada!");
}

void KnifeThrow::Render() const
{
	MinigameDrawing::FillRect({ 0.f, 0.f, MinigameDrawing::ScreenWidth,
		MinigameDrawing::ScreenHeight }, { 22, 75, 48, 255 });
	const float centerX = MinigameDrawing::ScreenWidth / 2.f;
	const float centerY = 315.f;
	const float treeRadius = 105.f;
	MinigameDrawing::DrawCircle(centerX, centerY, treeRadius, { 135, 82, 45, 255 });
	MinigameDrawing::DrawRing(centerX, centerY, treeRadius, { 205, 145, 90, 255 });
	MinigameDrawing::DrawCircle(centerX, centerY, 18.f, { 95, 55, 35, 255 });

	for (float appleAngle : _appleAngles)
	{
		const float angle = appleAngle + _treeRotation;
		MinigameDrawing::DrawCircle(centerX + std::cos(angle) * (treeRadius + 2.f),
			centerY + std::sin(angle) * (treeRadius + 2.f), 12.f, { 220, 45, 45, 255 });
	}

	for (float knifeAngle : _stuckKnives)
	{
		const float angle = knifeAngle + _treeRotation;
		MinigameDrawing::SetColor({ 225, 230, 235, 255 });
		SDL_RenderLine(RM->GetRenderer(),
			centerX + std::cos(angle) * (treeRadius - 5.f),
			centerY + std::sin(angle) * (treeRadius - 5.f),
			centerX + std::cos(angle) * (treeRadius + 42.f),
			centerY + std::sin(angle) * (treeRadius + 42.f));
	}

	if (_knifeInFlight)
	{
		const float y = 690.f - _flightProgress * (690.f - centerY - treeRadius);
		MinigameDrawing::SetColor({ 235, 235, 240, 255 });
		SDL_RenderLine(RM->GetRenderer(), centerX, y + 34.f, centerX, y - 10.f);
	}

	MinigameDrawing::DrawText("KNIFE THROW  |  Punts: " + std::to_string(_score),
		30.f, 24.f, { 255, 255, 255, 255 });
	MinigameDrawing::DrawText("Ganivets: " + std::to_string(_knivesRemaining),
		30.f, 60.f, { 255, 230, 160, 255 });
	MinigameDrawing::DrawText("Fes clic per llençar  |  ESC: menu",
		MinigameDrawing::ScreenWidth / 2.f, 720.f,
		{ 240, 245, 240, 255 }, true);
	if (_gameOver)
		RenderGameOver();
}
