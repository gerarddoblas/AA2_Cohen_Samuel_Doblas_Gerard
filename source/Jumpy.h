#pragma once

#include "MinigameBase.h"
#include <array>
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
	std::array<Lane, 8> _lanes;

	Lane CreateLane(bool forceSafe = false);

public:
	void Restart() override;
	void Update(float deltaTime, float now) override;
	void Render() const override;
};
