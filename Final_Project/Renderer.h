#pragma once
#include <string>
#include <vector>
#include <windows.h>
#include "GameTypes.h"
#include "Player.h"
#include "World.h"
#include "Boss.h"

class Renderer {
    HANDLE hConsole;
    int leftPanelWidth;
    int mapOffsetX;
    int mapOffsetY;

    void printLine(int x, int y, const std::string& text, int color);
public:
    Renderer();
    void setCursor(int x, int y);
    void setColor(int color);
    void drawLeftPanel(const Player& player, const World& world, GameStateType state, const std::string& message, const Boss* activeBoss);
    void drawMap(const Player& player, const World& world);
    void drawScreen(const Player& player, const World& world, GameStateType state, const std::string& message, const Boss* activeBoss);
};