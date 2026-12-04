#pragma once
#include <string>
#include <vector>
#include "GameTypes.h"
#include "Room.h"
#include "Boss.h"
#include "Player.h"

class World {
    Room rooms[GRID_SIZE][GRID_SIZE];
    std::vector<Boss> bosses;
public:
    World();
    void initRooms();
    void initBosses();

    Room& getRoom(int rx, int ry);
    const Room& getRoom(int rx, int ry) const;
    const std::vector<Boss>& getBosses() const;

    bool movePlayer(Player& player, int dx, int dy, std::string& message);
    bool collectResource(Player& player, std::string& message);
    bool interactWithTavern(Player& player, std::string& message);
    std::string getNpcDialog() const;

    Boss* findBossAt(int rx, int ry, int x, int y);
    bool areAllBossesDefeated() const;
    void applyBossStates(const std::vector<int>& hps, const std::vector<bool>& defeatedFlags);
};