#pragma once

#include "MinigameBase.h"
#include <vector>

class Flap : public MinigameBase
{
private:
	struct Pipe
	{
		float x;
		float gapY;
		bool passed = false;
	};

	float _birdY = 384.f;
	float _birdVelocity = 0.f;
	float _spawnTimer = 0.f;
	std::vector<Pipe> _pipes;

public:
	void Restart() override;
	void Update(float deltaTime, float now) override;
	void Render() const override;
};
