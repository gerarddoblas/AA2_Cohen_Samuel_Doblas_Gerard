#pragma once

#include "Scene.h"
#include "MinigameBase.h"

class Gameplay : public Scene
{
private:
	float _lastUpdate = 0.f;
	MinigameBase* _activeMinigame = nullptr;

public:
	Gameplay() = default;

	void OnEnter() override;
	void OnExit() override;
	void Update() override;
	void Render() override;
};