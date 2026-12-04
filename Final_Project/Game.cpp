#include "Game.h"
#include <conio.h>
#include <cctype>
#include <fstream>

Game::Game() {
    state = GameStateType::Map;
    message = "Explore 3x3 rooms, gather resources, defeat 4 bosses!";
    activeBoss = nullptr;
    running = true;

    if (loadGame("savegame.txt")) {
        message = "Save loaded! Continue your adventure.";
    }
}

void Game::run() {
    while (running) {
        renderer.drawScreen(player, world, state, message, activeBoss);
        int key = _getch();
        if (key == 0 || key == 224) {
            key = _getch();
        }
        else {
            key = std::tolower(static_cast<unsigned char>(key));
        }
        handleInput(key);
        checkEndConditions();
    }
}

void Game::handleInput(int key) {
    if (key == 'q') {
        saveGame("savegame.txt");
        running = false;
        return;
    }

    if (state == GameStateType::Victory || state == GameStateType::GameOver) {
        return;
    }

    if (state == GameStateType::Dialog) {
        state = GameStateType::Map;
        message = "Returned to exploration.";
        return;
    }

    if (state == GameStateType::Map) {
        updateMapMode(key);
    }
    else if (state == GameStateType::Tavern) {
        updateTavernMode(key);
    }
    else if (state == GameStateType::Combat) {
        updateCombatMode(key);
    }
}

void Game::updateMapMode(int key) {
    int dx = 0;
    int dy = 0;

    if (key == 'w' || key == 72) {
        dy = -1;
    }
    else if (key == 's' || key == 80) {
        dy = 1;
    }
    else if (key == 'a' || key == 75) {
        dx = -1;
    }
    else if (key == 'd' || key == 77) {
        dx = 1;
    }
    else if (key == 'e') {
        world.collectResource(player, message);
        return;
    }
    else if (key == 't') {
        if (world.interactWithTavern(player, message)) {
            state = GameStateType::Tavern;
        }
        return;
    }
    else if (key == 'f') {
        int rx = player.getRoomX();
        int ry = player.getRoomY();
        int px = player.getX();
        int py = player.getY();
        int dirs[5][2] = { {0, 0}, {1, 0}, {-1, 0}, {0, 1}, {0, -1} };
        for (int i = 0; i < 5; i++) {
            int tx = px + dirs[i][0];
            int ty = py + dirs[i][1];
            if (world.getRoom(rx, ry).getTile(tx, ty) == TileType::Npc) {
                message = world.getNpcDialog();
                state = GameStateType::Dialog;
                return;
            }
        }
        message = "Move closer to the NPC to talk.";
        return;
    }
    else {
        return;
    }

    if (world.movePlayer(player, dx, dy, message)) {
        Boss* boss = world.findBossAt(player.getRoomX(), player.getRoomY(), player.getX(), player.getY());
        if (boss != nullptr) {
            activeBoss = boss;
            state = GameStateType::Combat;
            message = "Battle started against " + activeBoss->getName() + "!";
        }
    }
}

void Game::updateTavernMode(int key) {
    if (key == '0') {
        state = GameStateType::Map;
        message = "Left the tavern.";
    }
    else if (key == '1') {
        if (player.sellWood()) {
            message = "Sold 1 Wood for +5 Gold.";
        }
        else {
            message = "No Wood to sell.";
        }
    }
    else if (key == '2') {
        if (player.buySword()) {
            message = "Sword upgraded! ATK is now " + std::to_string(player.getAttack()) + ".";
        }
        else {
            message = "Need 10 Gold and 2 Ore for Sword.";
        }
    }
    else if (key == '3') {
        if (player.buyArmor()) {
            message = "Armor upgraded! DEF: " + std::to_string(player.getDefence()) + ", Max HP: " + std::to_string(player.getMaxHP()) + ".";
        }
        else {
            message = "Need 10 Gold and 2 Ore for Armor.";
        }
    }
    else if (key == '4') {
        if (player.sleepInTavern()) {
            message = "Rested well! HP fully restored.";
        }
        else {
            message = "Need 5 Gold or HP is already full.";
        }
    }
}

void Game::updateCombatMode(int key) {
    if (activeBoss == nullptr) {
        state = GameStateType::Map;
        return;
    }

    if (key == 'a') {
        int playerDmg = player.getAttack();
        activeBoss->takeDamage(playerDmg);

        if (activeBoss->isDefeated()) {
            world.getRoom(activeBoss->getRoomX(), activeBoss->getRoomY()).setTile(activeBoss->getX(), activeBoss->getY(), TileType::Empty);
            message = "Defeated " + activeBoss->getName() + "!";
            activeBoss = nullptr;
            state = GameStateType::Map;
            return;
        }

        int hpBefore = player.getHP();
        player.takeDamage(activeBoss->getAtk());
        int taken = hpBefore - player.getHP();
        message = "Hit for " + std::to_string(playerDmg) + " DMG, took " + std::to_string(taken) + " DMG.";
    }
}

void Game::checkEndConditions() {
    if (!player.isAlive()) {
        state = GameStateType::GameOver;
        message = "GAME OVER! You fell in battle. Press Q to quit.";
        return;
    }

    if (world.areAllBossesDefeated()) {
        state = GameStateType::Victory;
        message = "VICTORY! All 4 bosses defeated! Press Q to quit.";
    }
}

bool Game::saveGame(const std::string& filename) const {
    std::ofstream out(filename);
    if (!out.is_open()) {
        return false;
    }

    out << player.getX() << " "
        << player.getY() << " "
        << player.getRoomX() << " "
        << player.getRoomY() << " "
        << player.getHP() << " "
        << player.getMaxHP() << " "
        << player.getAttack() << " "
        << player.getDefence() << " "
        << player.getWood() << " "
        << player.getOre() << " "
        << player.getGold() << "\n";

    const std::vector<Boss>& bosses = world.getBosses();
    out << bosses.size() << "\n";
    for (int i = 0; i < static_cast<int>(bosses.size()); i++) {
        out << bosses[i].getHp() << " " << (bosses[i].isDefeated() ? 1 : 0) << "\n";
    }

    return true;
}

bool Game::loadGame(const std::string& filename) {
    std::ifstream in(filename);
    if (!in.is_open()) {
        return false;
    }

    int px, py, prx, pry, hp, maxHp, atk, def, wood, ore, gold;
    if (!(in >> px >> py >> prx >> pry >> hp >> maxHp >> atk >> def >> wood >> ore >> gold)) {
        return false;
    }

    if (hp <= 0) {
        return false;
    }

    int bossCount = 0;
    if (!(in >> bossCount) || bossCount < 0) {
        return false;
    }

    std::vector<int> hps;
    std::vector<bool> defeatedFlags;
    for (int i = 0; i < bossCount; i++) {
        int bHp = 0;
        int bDef = 0;
        if (!(in >> bHp >> bDef)) {
            return false;
        }
        hps.push_back(bHp);
        defeatedFlags.push_back(bDef != 0);
    }

    player.setStats(px, py, prx, pry, hp, maxHp, atk, def, wood, ore, gold);
    world.applyBossStates(hps, defeatedFlags);
    state = GameStateType::Map;
    activeBoss = nullptr;
    return true;
}