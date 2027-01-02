#pragma once
#include "SDL3/SDL.h"
#include <string>
#include <unordered_map>

#define IM InputManager::GetInstance()

enum KeyState {EMPTY, DOWN, UP, HOLD, RELEASED};

class InputManager
{
public:
	static InputManager* GetInstance()
	{
		static InputManager instance;
		return &instance;
	}

	bool Listen();

	float GetMouseX() const { return _mouseX; }
	float GetMouseY() const { return _mouseY; }
	bool GetLeftClick() const { return _leftClick; }
	const std::string& GetTextInput() const { return _textInput; }
	bool GetEvent(Sint32 input, KeyState inputValue);

private:
	InputManager() = default;
	InputManager(InputManager&) = delete;
	InputManager& operator=(const InputManager&) = delete;
	~InputManager() { }

	//Posició del ratolí
	float _mouseX = 0.f;
	float _mouseY = 0.f;

	bool _leftClick = false;
	std::string _textInput;

	//A cada tecla (key) del teclat li correspondrà un estat
	std::unordered_map<Sint32, KeyState> _keyReference;
};