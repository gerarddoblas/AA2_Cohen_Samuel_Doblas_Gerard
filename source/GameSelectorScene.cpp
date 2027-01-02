#include "GameSelectorScene.h"

#include "InputManager.h"
#include "RenderManager.h"
#include "SceneManager.h"
#include <SDL3_ttf/SDL_ttf.h>

namespace
{
	constexpr const char* FontPath = "resources/fonts/hyperspace.ttf";
	constexpr float WindowWidth = 1360.f;
	constexpr float WindowHeight = 768.f;

	bool Contains(const SDL_FRect& rect, float x, float y)
	{
		return x >= rect.x && x <= rect.x + rect.w &&
			y >= rect.y && y <= rect.y + rect.h;
	}

	void DrawText(const std::string& text, float x, float y, SDL_Color color, bool centered = false)
	{
		TTF_Font* font = RM->GetFont(FontPath);
		if (!font)
		{
			SDL_Log("Could not render menu text: font '%s' is not loaded", FontPath);
			return;
		}

		SDL_Surface* surface = TTF_RenderText_Solid(font, text.c_str(), text.size(), color);
		if (!surface)
		{
			SDL_Log("Could not render menu text '%s': %s", text.c_str(), SDL_GetError());
			return;
		}

		SDL_Texture* texture = SDL_CreateTextureFromSurface(RM->GetRenderer(), surface);
		if (!texture)
		{
			SDL_Log("Could not create menu text texture: %s", SDL_GetError());
			SDL_DestroySurface(surface);
			return;
		}

		float textWidth = 0.f;
		float textHeight = 0.f;
		if (!SDL_GetTextureSize(texture, &textWidth, &textHeight))
		{
			SDL_Log("Could not read menu text texture size: %s", SDL_GetError());
			SDL_DestroySurface(surface);
			SDL_DestroyTexture(texture);
			return;
		}

		if (centered)
			x -= textWidth / 2.f;

		const SDL_FRect destination{ x, y, textWidth, textHeight };
		SDL_DestroySurface(surface);
		SDL_RenderTexture(RM->GetRenderer(), texture, nullptr, &destination);
		SDL_DestroyTexture(texture);
	}

	void FillRect(const SDL_FRect& rect, SDL_Color color)
	{
		SDL_SetRenderDrawColor(RM->GetRenderer(), color.r, color.g, color.b, color.a);
		SDL_RenderFillRect(RM->GetRenderer(), &rect);
	}
}

void GameSelectorScene::BuildButtons()
{
	_buttons.clear();
	const std::vector<MinigameInfo>& games = MGM.GetAllMinigames();
	int buttonIndex = 0;

	for (const MinigameInfo& game : games)
	{
		const int row = buttonIndex / 3;
		const int column = buttonIndex % 3;
		const float x = row == 0 ? 160.f + column * 350.f
			: 335.f + column * 350.f;
		const float y = 170.f + row * 155.f;

		_buttons.push_back({
			{ x, y, 320.f, 120.f },
			game.displayName,
			game.type
		});
		++buttonIndex;
	}

	_buttons.push_back({
		{ 520.f, 495.f, 320.f, 72.f },
		"MINIJOC ALEATORI",
		MinigameType::Count
	});

	_buttons.push_back({
		{ 45.f, 665.f, 190.f, 62.f },
		"Tornar",
		MinigameType::Count,
		true
	});
}

void GameSelectorScene::OpenNamePopupIfNeeded()
{
	_showNamePopup = MGM.ShouldAskPlayerName();
	if (!_showNamePopup)
		return;

	_nameBuffer.clear();
	SDL_Window* window = SDL_GetKeyboardFocus();
	if (window && !SDL_StartTextInput(window))
		SDL_Log("Could not start text input: %s", SDL_GetError());
}

void GameSelectorScene::CloseNamePopup()
{
	MGM.SetPlayerName(_nameBuffer);
	MGM.MarkPlayerNameAsked();
	_showNamePopup = false;

	SDL_Window* window = SDL_GetKeyboardFocus();
	if (window && !SDL_StopTextInput(window))
		SDL_Log("Could not stop text input: %s", SDL_GetError());
}

void GameSelectorScene::HandlePopupEvents()
{
	const std::string& typedText = IM->GetTextInput();
	for (char character : typedText)
	{
		if (_nameBuffer.length() >= 24)
			break;
		if (character >= ' ' && character <= '~')
			_nameBuffer += character;
	}

	if (IM->GetEvent(SDLK_BACKSPACE, DOWN) && !_nameBuffer.empty())
		_nameBuffer.pop_back();

	const float mouseX = IM->GetMouseX();
	const float mouseY = IM->GetMouseY();
	_confirmHovered = Contains(_confirmRect, mouseX, mouseY);
	if (IM->GetEvent(SDLK_RETURN, DOWN) || IM->GetEvent(SDLK_KP_ENTER, DOWN) ||
		(_confirmHovered && IM->GetLeftClick()))
	{
		CloseNamePopup();
	}
}

void GameSelectorScene::RenderNamePopup()
{
	SDL_Renderer* renderer = RM->GetRenderer();
	SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
	FillRect({ 0.f, 0.f, WindowWidth, WindowHeight }, { 0, 0, 0, 190 });
	FillRect(_popupRect, { 28, 38, 58, 255 });

	SDL_SetRenderDrawColor(renderer, 105, 190, 255, 255);
	SDL_RenderRect(renderer, &_popupRect);
	DrawText("COM ET DIUS?", _popupRect.x + _popupRect.w / 2.f, _popupRect.y + 35.f,
		{ 255, 255, 255, 255 }, true);

	SDL_FRect inputBackground = _inputRect;
	FillRect(inputBackground, { 15, 22, 38, 255 });
	SDL_SetRenderDrawColor(renderer, 105, 190, 255, 255);
	SDL_RenderRect(renderer, &_inputRect);
	DrawText(_nameBuffer.empty() ? "Escriu el teu nom..." : _nameBuffer,
		_inputRect.x + 14.f, _inputRect.y + 17.f,
		_nameBuffer.empty() ? SDL_Color{ 145, 155, 175, 255 } : SDL_Color{ 255, 255, 255, 255 });

	FillRect(_confirmRect, _confirmHovered ? SDL_Color{ 70, 145, 220, 255 } : SDL_Color{ 45, 105, 175, 255 });
	DrawText("CONTINUAR", _confirmRect.x + _confirmRect.w / 2.f, _confirmRect.y + 18.f,
		{ 255, 255, 255, 255 }, true);
	SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_NONE);
}

void GameSelectorScene::OnEnter()
{
	BuildButtons();
	OpenNamePopupIfNeeded();
}

void GameSelectorScene::OnExit()
{
	if (_showNamePopup)
	{
		SDL_Window* window = SDL_GetKeyboardFocus();
		if (window)
			SDL_StopTextInput(window);
		_showNamePopup = false;
	}
	Scene::OnExit();
}

void GameSelectorScene::Update()
{
	if (_showNamePopup)
	{
		HandlePopupEvents();
		return;
	}

	const float mouseX = IM->GetMouseX();
	const float mouseY = IM->GetMouseY();
	for (SelectorButton& button : _buttons)
	{
		button.hovered = Contains(button.rect, mouseX, mouseY);
		button.pressed = button.hovered && IM->GetLeftClick();
		if (!button.pressed)
			continue;

		if (button.isBackButton)
			SM.SetNextScene("MainMenu");
		else if (button.type == MinigameType::Count)
			MGM.LaunchRandomGameplay();
		else
			MGM.LaunchGameplay(button.type);
		return;
	}
}

void GameSelectorScene::Render()
{
	SDL_Renderer* renderer = RM->GetRenderer();
	FillRect({ 0.f, 0.f, WindowWidth, WindowHeight }, { 12, 20, 36, 255 });
	DrawText("TRIA UN MINIJOC", WindowWidth / 2.f, 48.f, { 255, 255, 255, 255 }, true);
	DrawText("Selecciona una opcio o deixa que en triem una", WindowWidth / 2.f, 92.f,
		{ 170, 190, 215, 255 }, true);

	for (const SelectorButton& button : _buttons)
	{
		const SDL_Color background = button.isBackButton
			? (button.hovered ? SDL_Color{ 90, 75, 92, 255 } : SDL_Color{ 55, 48, 65, 255 })
			: (button.hovered ? SDL_Color{ 45, 100, 155, 255 } : SDL_Color{ 27, 44, 68, 255 });
		FillRect(button.rect, background);
		SDL_SetRenderDrawColor(renderer, button.hovered ? 125 : 70, button.hovered ? 205 : 100,
			button.hovered ? 255 : 140, 255);
		SDL_RenderRect(renderer, &button.rect);
		DrawText(button.label, button.rect.x + button.rect.w / 2.f,
			button.rect.y + button.rect.h / 2.f - 12.f, { 255, 255, 255, 255 }, true);
	}

	DrawText("Jugador: " + MGM.GetPlayerName(), WindowWidth - 250.f, 704.f,
		{ 180, 195, 215, 255 });

	if (_showNamePopup)
		RenderNamePopup();
}
