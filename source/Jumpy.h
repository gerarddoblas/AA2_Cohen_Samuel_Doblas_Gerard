#pragma once

#include "MinigameBase.h"
#include <vector>

class Jumpy : public MinigameBase
{
private:
	struct Car
	{
		float x;
		float width;
	};

	struct Lane
	{
		bool hasCars = false;
		float speed = 0.f;
		std::vector<Car> cars;
	};

	float _playerX = 680.f;
	int _playerLane = 7;
	int _distance = 0;
	Lane _lanes[8];

	Lane CreateLane(bool forceSafe = false);

public:
	void Restart() override;
	void Update(float deltaTime, float now) override;
	void Render() const override;
};
