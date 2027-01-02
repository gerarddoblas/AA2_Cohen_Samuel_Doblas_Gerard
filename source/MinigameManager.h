#pragma once

#include <string>
#include <vector>

#define MGM MinigameManager::GetInstance()

enum class MinigameType
{
    ColorReflex,
    Flap,
    KnifeThrow,
    Jumpy,
    Speedgolf,
    Count
};

struct MinigameInfo
{
    MinigameType type;
    std::string id;
    std::string displayName;
    bool lowerIsBetter = false; // true solo en Speedgolf (menor tiempo = mejor)
};

class MinigameManager
{
private:
    std::vector<MinigameInfo> _minigames;
    MinigameType _selectedMinigame = MinigameType::ColorReflex;
    bool _hasSelectedMinigame = false;

    std::string _playerName = "Jugador";
    bool _hasAskedNameThisSession = false;

    MinigameManager();
    MinigameManager(const MinigameManager&) = delete;
    MinigameManager& operator=(const MinigameManager&) = delete;

public:
    static MinigameManager& GetInstance()
    {
        static MinigameManager instance;
        return instance;
    }

    const std::vector<MinigameInfo>& GetAllMinigames() const { return _minigames; }
    const MinigameInfo* GetInfo(MinigameType type) const;

    bool SelectMinigame(MinigameType type);
    MinigameType SelectRandomMinigame();

    MinigameType GetSelectedMinigame() const { return _selectedMinigame; }
    bool HasSelectedMinigame() const { return _hasSelectedMinigame; }

    // Gestión de sesión / nombre del jugador
    bool ShouldAskPlayerName() const { return !_hasAskedNameThisSession; }
    void MarkPlayerNameAsked() { _hasAskedNameThisSession = true; }
    void ResetSessionNamePrompt() { _hasAskedNameThisSession = false; }

    void SetPlayerName(const std::string& name);
    const std::string& GetPlayerName() const { return _playerName; }
    std::string GetPlayerInitials() const;

    // Lanzar escena Gameplay con el juego elegido
    void LaunchGameplay(MinigameType type);
    void LaunchRandomGameplay();
};