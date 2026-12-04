#pragma once
#include <string>
#include "GameTypes.h"
#include "Player.h"
#include "World.h"
#include "Renderer.h"
#include "Boss.h"

class Game {
    Player player;
    World world;
    Renderer renderer;
    GameStateType state;
    std::string message;
    Boss* activeBoss;
    bool running;
public:
    Game();
    void run();
    void handleInput(int key);
    void updateMapMode(int key);
    void updateTavernMode(int key);
    void updateCombatMode(int key);
    void checkEndConditions();
    bool saveGame(const std::string& filename = "savegame.txt") const;
    bool loadGame(const std::string& filename = "savegame.txt");
};