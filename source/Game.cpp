#include "Game.h"
#include "RenderManager.h"
#include "InputManager.h"
#include "SceneManager.h"
#include "PhysicsManager.h"
#include "MainMenu.h"
#include "Gameplay.h"
#include "GameSelectorScene.h"
#include <cassert>

void Game::Init()
{
	RM->Init();
	PM->Init();

	//Aquí la càrrega de tots els recursos del joc
	RM->LoadTexture("resources/xd.png");
	RM->LoadFont("resources/fonts/hyperspace.ttf");

	//Aquí la càrrega de totes les escenes
	assert(SM.AddScene("MainMenu", new MainMenu()));
	assert(SM.AddScene("Gameplay", new Gameplay()));
	assert(SM.AddScene("GameSelector", new GameSelectorScene()));

	assert(SM.InitFirstScene("MainMenu"));

	_isRunning = true;

}

void Game::HandleEvents()
{
	_isRunning = !IM->Listen();
}

void Game::Update()
{
	SM.Update();
	PM->UpdateStep();
}

void Game::Render()
{
	//Renderitzar
	RM->ClearScreen();

	SM.GetCurrentScene()->Render();
	
	RM->RenderScreen();
}

void Game::Release()
{
	//Tancar correctament el joc
	RM->Release();
	PM->Release();
	SDL_Quit();
}
