#pragma once

#include "MinigameBase.h"

class ColorReflex : public MinigameBase
{
private:
	int _state = 0;
	float _waitSeconds = 0.f;
	float _changedAt = 0.f;
	int _reactionMs = 0;

public:
	void Restart() override;
	void Update(float deltaTime, float now) override;
	void Render() const override;
};
