#include "World.h"

World::World() {
    initRooms();
    initBosses();
}

void World::initRooms() {
    for (int ry = 0; ry < GRID_SIZE; ry++) {
        for (int rx = 0; rx < GRID_SIZE; rx++) {
            rooms[ry][rx].clearRoom();

            if (rx > 0) {
                rooms[ry][rx].setTile(0, MAP_H / 2, TileType::Empty);
                rooms[ry][rx].setTile(0, MAP_H / 2 - 1, TileType::Empty);
            }
            if (rx < GRID_SIZE - 1) {
                rooms[ry][rx].setTile(MAP_W - 1, MAP_H / 2, TileType::Empty);
                rooms[ry][rx].setTile(MAP_W - 1, MAP_H / 2 - 1, TileType::Empty);
            }
            if (ry > 0) {
                rooms[ry][rx].setTile(MAP_W / 2, 0, TileType::Empty);
                rooms[ry][rx].setTile(MAP_W / 2 - 1, 0, TileType::Empty);
            }
            if (ry < GRID_SIZE - 1) {
                rooms[ry][rx].setTile(MAP_W / 2, MAP_H - 1, TileType::Empty);
                rooms[ry][rx].setTile(MAP_W / 2 - 1, MAP_H - 1, TileType::Empty);
            }
        }
    }

    rooms[0][0].setTile(4, 3, TileType::Tavern);
    rooms[0][0].setTile(7, 3, TileType::Npc);
    rooms[0][0].setTile(3, 9, TileType::Wood);
    rooms[0][0].setTile(4, 10, TileType::Wood);
    rooms[0][0].setTile(13, 4, TileType::Ore);
    rooms[0][0].setTile(14, 10, TileType::Wood);

    rooms[0][1].setTile(5, 4, TileType::Wood);
    rooms[0][1].setTile(6, 10, TileType::Ore);
    rooms[0][1].setTile(15, 3, TileType::Wood);

    rooms[0][2].setTile(4, 4, TileType::Ore);
    rooms[0][2].setTile(14, 5, TileType::Wood);
    rooms[0][2].setTile(12, 11, TileType::Ore);

    rooms[1][0].setTile(5, 4, TileType::Ore);
    rooms[1][0].setTile(14, 9, TileType::Wood);
    rooms[1][0].setTile(4, 11, TileType::Wood);

    rooms[1][1].setTile(9, 7, TileType::Tavern);
    rooms[1][1].setTile(6, 4, TileType::Wood);
    rooms[1][1].setTile(13, 4, TileType::Ore);
    rooms[1][1].setTile(6, 10, TileType::Ore);
    rooms[1][1].setTile(13, 10, TileType::Wood);

    rooms[1][2].setTile(5, 4, TileType::Wood);
    rooms[1][2].setTile(14, 10, TileType::Ore);

    rooms[2][0].setTile(4, 5, TileType::Ore);
    rooms[2][0].setTile(12, 9, TileType::Wood);
    rooms[2][0].setTile(7, 11, TileType::Ore);

    rooms[2][1].setTile(6, 4, TileType::Wood);
    rooms[2][1].setTile(13, 5, TileType::Ore);
    rooms[2][1].setTile(10, 11, TileType::Wood);

    rooms[2][2].setTile(5, 4, TileType::Ore);
    rooms[2][2].setTile(6, 10, TileType::Wood);
    rooms[2][2].setTile(14, 4, TileType::Ore);
}

void World::initBosses() {
    bosses.clear();
    bosses.push_back(Boss("Forest Guardian", 0, 1, 10, 6, 35, 7));
    bosses.push_back(Boss("Stone Golem", 1, 0, 10, 7, 55, 11));
    bosses.push_back(Boss("Shadow Knight", 1, 2, 10, 7, 75, 15));
    bosses.push_back(Boss("Abyss Lord", 2, 2, 11, 8, 100, 20));

    for (int i = 0; i < static_cast<int>(bosses.size()); i++) {
        const Boss& b = bosses[i];
        rooms[b.getRoomY()][b.getRoomX()].setTile(b.getX(), b.getY(), TileType::BossTile);
    }
}

Room& World::getRoom(int rx, int ry) {
    if (rx < 0) rx = 0;
    if (rx >= GRID_SIZE) rx = GRID_SIZE - 1;
    if (ry < 0) ry = 0;
    if (ry >= GRID_SIZE) ry = GRID_SIZE - 1;
    return rooms[ry][rx];
}

const Room& World::getRoom(int rx, int ry) const {
    int safeRx = rx;
    int safeRy = ry;
    if (safeRx < 0) safeRx = 0;
    if (safeRx >= GRID_SIZE) safeRx = GRID_SIZE - 1;
    if (safeRy < 0) safeRy = 0;
    if (safeRy >= GRID_SIZE) safeRy = GRID_SIZE - 1;
    return rooms[safeRy][safeRx];
}

const std::vector<Boss>& World::getBosses() const {
    return bosses;
}

bool World::movePlayer(Player& player, int dx, int dy, std::string& message) {
    int rx = player.getRoomX();
    int ry = player.getRoomY();
    int nx = player.getX() + dx;
    int ny = player.getY() + dy;

    if (nx < 0 && rx > 0) {
        int nextRx = rx - 1;
        int targetX = MAP_W - 1;
        if (rooms[ry][nextRx].getTile(targetX, player.getY()) != TileType::Wall) {
            player.setRoom(nextRx, ry);
            player.setPosition(targetX, player.getY());
            message = "Entered room [" + std::to_string(nextRx) + ", " + std::to_string(ry) + "].";
            return true;
        }
    }
    if (nx >= MAP_W && rx < GRID_SIZE - 1) {
        int nextRx = rx + 1;
        int targetX = 0;
        if (rooms[ry][nextRx].getTile(targetX, player.getY()) != TileType::Wall) {
            player.setRoom(nextRx, ry);
            player.setPosition(targetX, player.getY());
            message = "Entered room [" + std::to_string(nextRx) + ", " + std::to_string(ry) + "].";
            return true;
        }
    }
    if (ny < 0 && ry > 0) {
        int nextRy = ry - 1;
        int targetY = MAP_H - 1;
        if (rooms[nextRy][rx].getTile(player.getX(), targetY) != TileType::Wall) {
            player.setRoom(rx, nextRy);
            player.setPosition(player.getX(), targetY);
            message = "Entered room [" + std::to_string(rx) + ", " + std::to_string(nextRy) + "].";
            return true;
        }
    }
    if (ny >= MAP_H && ry < GRID_SIZE - 1) {
        int nextRy = ry + 1;
        int targetY = 0;
        if (rooms[nextRy][rx].getTile(player.getX(), targetY) != TileType::Wall) {
            player.setRoom(rx, nextRy);
            player.setPosition(player.getX(), targetY);
            message = "Entered room [" + std::to_string(rx) + ", " + std::to_string(nextRy) + "].";
            return true;
        }
    }

    TileType targetTile = rooms[ry][rx].getTile(nx, ny);
    if (targetTile == TileType::Wall) {
        message = "A wall blocks the way.";
        return false;
    }

    player.setPosition(nx, ny);
    return true;
}

bool World::collectResource(Player& player, std::string& message) {
    int rx = player.getRoomX();
    int ry = player.getRoomY();
    int px = player.getX();
    int py = player.getY();

    int dirs[5][2] = {
        {0, 0}, {1, 0}, {-1, 0}, {0, 1}, {0, -1}
    };

    for (int i = 0; i < 5; i++) {
        int tx = px + dirs[i][0];
        int ty = py + dirs[i][1];
        TileType tile = rooms[ry][rx].getTile(tx, ty);

        if (tile == TileType::Wood) {
            player.addWood();
            rooms[ry][rx].setTile(tx, ty, TileType::Empty);
            message = "Collected 1 Wood (Total: " + std::to_string(player.getWood()) + ").";
            return true;
        }
        if (tile == TileType::Ore) {
            player.addOre();
            rooms[ry][rx].setTile(tx, ty, TileType::Empty);
            message = "Collected 1 Ore (Total: " + std::to_string(player.getOre()) + ").";
            return true;
        }
    }

    message = "No resources nearby to gather.";
    return false;
}

bool World::interactWithTavern(Player& player, std::string& message) {
    int rx = player.getRoomX();
    int ry = player.getRoomY();
    int px = player.getX();
    int py = player.getY();

    int dirs[5][2] = {
        {0, 0}, {1, 0}, {-1, 0}, {0, 1}, {0, -1}
    };

    for (int i = 0; i < 5; i++) {
        int tx = px + dirs[i][0];
        int ty = py + dirs[i][1];
        if (rooms[ry][rx].getTile(tx, ty) == TileType::Tavern) {
            message = "Welcome to the Tavern!";
            return true;
        }
    }

    message = "Stand next to a Tavern tile first.";
    return false;
}

std::string World::getNpcDialog() const {
    int defeatedCount = 0;
    for (int i = 0; i < static_cast<int>(bosses.size()); i++) {
        if (bosses[i].isDefeated()) {
            defeatedCount++;
        }
    }

    if (defeatedCount == 0) {
        return "NPC: Gather Wood & Ore, upgrade gear in Tavern, then fight bosses!";
    }
    if (defeatedCount < 4) {
        return "NPC: " + std::to_string(defeatedCount) + "/4 bosses defeated. Keep upgrading!";
    }
    return "NPC: All 4 bosses are defeated! You saved the realm!";
}

Boss* World::findBossAt(int rx, int ry, int x, int y) {
    for (int i = 0; i < static_cast<int>(bosses.size()); i++) {
        if (!bosses[i].isDefeated() &&
            bosses[i].getRoomX() == rx &&
            bosses[i].getRoomY() == ry &&
            bosses[i].getX() == x &&
            bosses[i].getY() == y) {
            return &bosses[i];
        }
    }
    return nullptr;
}

bool World::areAllBossesDefeated() const {
    for (int i = 0; i < static_cast<int>(bosses.size()); i++) {
        if (!bosses[i].isDefeated()) {
            return false;
        }
    }
    return !bosses.empty();
}

void World::applyBossStates(const std::vector<int>& hps, const std::vector<bool>& defeatedFlags) {
    for (int i = 0; i < static_cast<int>(bosses.size()); i++) {
        if (i < static_cast<int>(hps.size()) && i < static_cast<int>(defeatedFlags.size())) {
            bosses[i].setState(hps[i], defeatedFlags[i]);
            if (bosses[i].isDefeated()) {
                rooms[bosses[i].getRoomY()][bosses[i].getRoomX()].setTile(bosses[i].getX(), bosses[i].getY(), TileType::Empty);
            }
            else {
                rooms[bosses[i].getRoomY()][bosses[i].getRoomX()].setTile(bosses[i].getX(), bosses[i].getY(), TileType::BossTile);
            }
        }
    }
}