#pragma once

#include "Scene.h"
#include "MinigameManager.h"
#include <SDL3/SDL.h>
#include <string>
#include <vector>

class GameSelectorScene : public Scene
{
private:
    struct SelectorButton
    {
        SDL_FRect rect;
        std::string label;
        MinigameType type;
        bool isBackButton = false;
        bool hovered = false;
        bool pressed = false;
    };

    std::vector<SelectorButton> _buttons;

    // Estado del pop-up de nombre (solo 1ª vez por sesión)
    bool _showNamePopup = false;
    std::string _nameBuffer;
    SDL_FRect _popupRect{ 380.0f, 230.0f, 600.0f, 300.0f };
    SDL_FRect _inputRect{ 430.0f, 345.0f, 500.0f, 56.0f };
    SDL_FRect _confirmRect{ 580.0f, 435.0f, 200.0f, 56.0f };
    bool _confirmHovered = false;

    void BuildButtons();
    void OpenNamePopupIfNeeded();
    void CloseNamePopup();
    void HandlePopupEvents();
    void RenderNamePopup();

public:
    GameSelectorScene() = default;

    void OnEnter() override;
    void OnExit() override;
    void Update() override;
    void Render() override;
};