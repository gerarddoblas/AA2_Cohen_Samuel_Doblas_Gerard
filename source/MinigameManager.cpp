#include "MinigameManager.h"

#include "SceneManager.h"
#include <SDL3/SDL.h>
#include <algorithm>
#include <stdexcept>
#include <cstdlib>

MinigameManager::MinigameManager()
{
	_minigames = {
		{ MinigameType::ColorReflex, "color_reflex", "Color Reflex", false },
		{ MinigameType::Flap, "flap", "Flappy", false },
		{ MinigameType::KnifeThrow, "knife_throw", "Llançament de ganivets", false },
		{ MinigameType::Jumpy, "jumpy", "Jumpy", false },
		{ MinigameType::Speedgolf, "speedgolf", "Speedgolf", true }
	};
}

const MinigameInfo* MinigameManager::GetInfo(MinigameType type) const
{
	const auto game = std::find_if(_minigames.begin(), _minigames.end(),
		[type](const MinigameInfo& info) { return info.type == type; });
	if (game == _minigames.end())
		return nullptr;
	return &*game;
}

bool MinigameManager::SelectMinigame(MinigameType type)
{
	if (!GetInfo(type))
	{
		SDL_Log("Unknown minigame type; selection was not changed.");
		return false;
	}

	_selectedMinigame = type;
	_hasSelectedMinigame = true;
	return true;
}

MinigameType MinigameManager::SelectRandomMinigame()
{
	if (_minigames.empty())
		throw std::logic_error("No minigames are registered");

	int gameCount = 0;
	for (auto game = _minigames.begin(); game != _minigames.end(); ++game)
		++gameCount;

	int selectedIndex = rand() % gameCount;
	auto selectedGame = _minigames.begin();
	while (selectedIndex > 0)
	{
		++selectedGame;
		--selectedIndex;
	}
	SelectMinigame(selectedGame->type);
	return _selectedMinigame;
}

void MinigameManager::SetPlayerName(const std::string& name)
{
	std::string plainName;
	for (char character : name)
	{
		if (character >= ' ' && character <= '~')
			plainName += character;
	}

	const auto last = std::find_if_not(plainName.rbegin(), plainName.rend(),
		[](char character) { return character == ' ' || character == '\t'; }).base();
	const auto plainFirst = std::find_if_not(plainName.begin(), plainName.end(),
		[](char character) { return character == ' ' || character == '\t'; });
	_playerName = plainFirst < last ? std::string(plainFirst, last) : "Jugador";
}

std::string MinigameManager::GetPlayerInitials() const
{
	std::string initials;
	bool startOfWord = true;
	for (char character : _playerName)
	{
		if (character == ' ' || character == '\t')
		{
			startOfWord = true;
			continue;
		}

		if (startOfWord)
		{
			if (character >= 'a' && character <= 'z')
				character -= 'a' - 'A';
			initials += character;
			if (initials.size() == 2)
				break;
			startOfWord = false;
		}
	}

	return initials;
}

void MinigameManager::LaunchGameplay(MinigameType type)
{
	if (!SelectMinigame(type))
		return;
	SM.SetNextScene("Gameplay");
}

void MinigameManager::LaunchRandomGameplay()
{
	SelectRandomMinigame();
	SM.SetNextScene("Gameplay");
}
