#pragma once

#include <iostream>

#include "Scene.h"
#include "Test.h"
#include "TestPlayer.h"
#include "TestAnimObject.h"
#include "TextObject.h"

class Gameplay : public Scene
{
public:
	Gameplay() = default;

	void OnEnter() override
	{
		
		SPAWNER.SpawnObject(new TestAnimObject());
		_objects.push_back(new TextObject("Hola"));
	}

	void OnExit() override { Scene::OnExit(); }
	
	void Update() override { Scene::Update(); }

	void Render() override { Scene::Render(); }
};