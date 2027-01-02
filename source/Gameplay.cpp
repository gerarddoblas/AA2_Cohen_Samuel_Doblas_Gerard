#include "Gameplay.h"

#include "ColorReflex.h"
#include "Flap.h"
#include "InputManager.h"
#include "Jumpy.h"
#include "KnifeThrow.h"
#include "MinigameManager.h"
#include "SceneManager.h"
#include "TimeManager.h"
#include "Speedgolf.h"

void Gameplay::OnEnter()
{
	delete _activeMinigame;
	_activeMinigame = nullptr;

	switch (MGM.GetSelectedMinigame())
	{
	case MinigameType::ColorReflex:
		_activeMinigame = new ColorReflex();
		break;
	case MinigameType::Flap:
		_activeMinigame = new Flap();
		break;
	case MinigameType::KnifeThrow:
		_activeMinigame = new KnifeThrow();
		break;
	case MinigameType::Jumpy:
		_activeMinigame = new Jumpy();
		break;
	case MinigameType::Speedgolf:
		_activeMinigame = new Speedgolf();
		break;
	case MinigameType::Count:
		_activeMinigame = new ColorReflex();
		break;
	}

	_activeMinigame->Restart();
	_lastUpdate = TM.GetElapsedTime();
}

void Gameplay::OnExit()
{
	delete _activeMinigame;
	_activeMinigame = nullptr;
	Scene::OnExit();
}

void Gameplay::Update()
{
	if (IM->GetEvent(SDLK_ESCAPE, DOWN))
	{
		SM.SetNextScene("GameSelector");
		return;
	}

	if (!_activeMinigame)
		return;

	if (_activeMinigame->IsGameOver())
	{
		if (IM->GetEvent(SDLK_R, DOWN))
		{
			_activeMinigame->Restart();
			_lastUpdate = TM.GetElapsedTime();
		}
		return;
	}

	const float now = TM.GetElapsedTime();
	const float elapsed = now - _lastUpdate;
	float deltaTime = elapsed;
	if (deltaTime < 0.f)
		deltaTime = 0.f;
	else if (deltaTime > 0.05f)
		deltaTime = 0.05f;
	_lastUpdate = now;
	_activeMinigame->Update(deltaTime, now);
}

void Gameplay::Render()
{
	if (_activeMinigame)
		_activeMinigame->Render();
}
