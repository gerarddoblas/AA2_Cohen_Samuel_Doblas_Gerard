#pragma once

#include "MinigameBase.h"
#include <array>
#include <vector>

class Speedgolf : public MinigameBase
{
private:
	struct Level
	{
		SDL_FPoint hole;
		std::vector<SDL_FRect> obstacles;
	};

	std::array<Level, 4> _levels;
	int _level = 0;
	int _levelShots = 0;
	int _totalShots = 0;
	SDL_FPoint _ball{ 120.f, 380.f };
	SDL_FPoint _velocity{ 0.f, 0.f };
	bool _dragging = false;
	bool _mouseWasDown = false;

	void LoadLevel();
	const char* GetGameOverTitle() const override { return "HAS COMPLETAT ELS 4 NIVELLS!"; }

public:
	void Restart() override;
	void Update(float deltaTime, float now) override;
	void Render() const override;
};
