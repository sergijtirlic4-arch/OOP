#include "Renderer.h"
#include <iostream>

Renderer::Renderer() {
    hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    leftPanelWidth = 42;
    mapOffsetX = 45;
    mapOffsetY = 1;

    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(hConsole, &cursorInfo);
    cursorInfo.bVisible = FALSE;
    SetConsoleCursorInfo(hConsole, &cursorInfo);
}

void Renderer::setCursor(int x, int y) {
    COORD pos;
    pos.X = static_cast<SHORT>(x);
    pos.Y = static_cast<SHORT>(y);
    SetConsoleCursorPosition(hConsole, pos);
}

void Renderer::setColor(int color) {
    SetConsoleTextAttribute(hConsole, static_cast<WORD>(color));
}

void Renderer::printLine(int x, int y, const std::string& text, int color) {
    setCursor(x, y);
    setColor(color);
    std::string padded = text;
    if (static_cast<int>(padded.size()) < leftPanelWidth) {
        padded.append(leftPanelWidth - padded.size(), ' ');
    }
    else if (static_cast<int>(padded.size()) > leftPanelWidth) {
        padded = padded.substr(0, leftPanelWidth);
    }
    std::cout << padded;
}

void Renderer::drawLeftPanel(const Player& player, const World& world, GameStateType state, const std::string& message, const Boss* activeBoss) {
    for (int y = 0; y < 25; y++) {
        printLine(1, y, "", 7);
    }

    int row = 1;
    printLine(1, row++, "============= CONSOLE RPG =============", 11);
    printLine(1, row++, "Room: [" + std::to_string(player.getRoomX()) + "," + std::to_string(player.getRoomY()) + "]  Pos: (" + std::to_string(player.getX()) + "," + std::to_string(player.getY()) + ")", 7);
    printLine(1, row++, "HP: " + std::to_string(player.getHP()) + "/" + std::to_string(player.getMaxHP()) + "  ATK: " + std::to_string(player.getAttack()) + "  DEF: " + std::to_string(player.getDefence()), 10);
    printLine(1, row++, "Gold: " + std::to_string(player.getGold()) + "  Wood: " + std::to_string(player.getWood()) + "  Ore: " + std::to_string(player.getOre()), 14);

    row++;
    printLine(1, row++, "--- Bosses ---", 14);
    const std::vector<Boss>& bosses = world.getBosses();
    for (int i = 0; i < static_cast<int>(bosses.size()); i++) {
        if (bosses[i].isDefeated()) {
            printLine(1, row++, "[X] " + bosses[i].getName() + " (Defeated)", 10);
        }
        else {
            printLine(1, row++, "[ ] " + bosses[i].getName() + " [" + std::to_string(bosses[i].getRoomX()) + "," + std::to_string(bosses[i].getRoomY()) + "] HP:" + std::to_string(bosses[i].getHp()), 12);
        }
    }

    row++;
    if (static_cast<int>(message.size()) <= leftPanelWidth) {
        printLine(1, row++, message, 15);
    }
    else {
        printLine(1, row++, message.substr(0, leftPanelWidth), 15);
        printLine(1, row++, message.substr(leftPanelWidth), 15);
    }

    if (state == GameStateType::Tavern) {
        row++;
        printLine(1, row++, "--- Tavern Menu ---", 14);
        printLine(1, row++, "1: Sell 1 Wood (+5 Gold)", 7);
        printLine(1, row++, "2: Buy Sword (10G, 2 Ore -> +4 ATK)", 7);
        printLine(1, row++, "3: Buy Armor (10G, 2 Ore -> +2 DEF, +15 HP)", 7);
        printLine(1, row++, "4: Sleep (5 Gold -> Full HP)", 7);
        printLine(1, row++, "0: Leave Tavern", 7);
    }
    else if (state == GameStateType::Combat && activeBoss != nullptr) {
        row++;
        printLine(1, row++, "--- COMBAT: " + activeBoss->getName() + " ---", 12);
        printLine(1, row++, "Boss HP: " + std::to_string(activeBoss->getHp()) + "  Boss ATK: " + std::to_string(activeBoss->getAtk()), 7);
        printLine(1, row++, "Press A to Attack!", 14);
    }
    else if (state == GameStateType::Dialog) {
        row++;
        printLine(1, row++, "Press any key to continue...", 8);
    }

    printLine(1, 22, "WASD/Arrows: Move | E: Gather", 8);
    printLine(1, 23, "T: Tavern | F: Talk NPC | Q: Quit", 8);
    setColor(7);
}

void Renderer::drawMap(const Player& player, const World& world) {
    int rx = player.getRoomX();
    int ry = player.getRoomY();
    const Room& room = world.getRoom(rx, ry);

    for (int y = 0; y < MAP_H; y++) {
        for (int x = 0; x < MAP_W; x++) {
            setCursor(mapOffsetX + x * 2, mapOffsetY + y);

            if (x == player.getX() && y == player.getY()) {
                setColor(10);
                std::cout << "\xDB\xDB";
                continue;
            }

            TileType tile = room.getTile(x, y);
            switch (tile) {
            case TileType::Empty:
                setColor(8);
                break;
            case TileType::Wall:
                setColor(7);
                break;
            case TileType::Wood:
                setColor(2);
                break;
            case TileType::Ore:
                setColor(6);
                break;
            case TileType::Tavern:
                setColor(14);
                break;
            case TileType::Npc:
                setColor(11);
                break;
            case TileType::BossTile:
                setColor(12);
                break;
            }
            std::cout << "\xDB\xDB";
        }
    }

    int legendY = mapOffsetY + MAP_H + 1;
    setCursor(mapOffsetX, legendY);
    setColor(10); std::cout << "\xDB\xDB"; setColor(7); std::cout << " Hero  ";
    setColor(2);  std::cout << "\xDB\xDB"; setColor(7); std::cout << " Wood  ";
    setColor(6);  std::cout << "\xDB\xDB"; setColor(7); std::cout << " Ore  ";
    setColor(14); std::cout << "\xDB\xDB"; setColor(7); std::cout << " Tavern";

    setCursor(mapOffsetX, legendY + 1);
    setColor(11); std::cout << "\xDB\xDB"; setColor(7); std::cout << " NPC   ";
    setColor(12); std::cout << "\xDB\xDB"; setColor(7); std::cout << " Boss  ";
    setColor(7);  std::cout << "\xDB\xDB"; setColor(7); std::cout << " Wall  ";
    setColor(8);  std::cout << "\xDB\xDB"; setColor(7); std::cout << " Floor";
}

void Renderer::drawScreen(const Player& player, const World& world, GameStateType state, const std::string& message, const Boss* activeBoss) {
    drawLeftPanel(player, world, state, message, activeBoss);
    drawMap(player, world);
}