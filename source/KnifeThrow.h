#pragma once

#include "MinigameBase.h"
#include <array>
#include <vector>

class KnifeThrow : public MinigameBase
{
private:
	float _treeRotation = 0.f;
	float _rotationSpeed = 1.f;
	float _rotationChangeTimer = 0.f;
	int _knivesRemaining = 8;
	bool _knifeInFlight = false;
	bool _mouseWasDown = false;
	float _flightProgress = 0.f;
	std::vector<float> _stuckKnives;
	std::array<float, 3> _appleAngles{ -1.0f, 1.1f, 3.2f };

public:
	void Restart() override;
	void Update(float deltaTime, float now) override;
	void Render() const override;
};
