#include "Room.h"

Room::Room() {
    clearRoom();
}

void Room::clearRoom() {
    for (int y = 0; y < MAP_H; y++) {
        for (int x = 0; x < MAP_W; x++) {
            if (x == 0 || y == 0 || x == MAP_W - 1 || y == MAP_H - 1) {
                tiles[y][x] = TileType::Wall;
            }
            else {
                tiles[y][x] = TileType::Empty;
            }
        }
    }
}

TileType Room::getTile(int x, int y) const {
    if (x < 0 || x >= MAP_W || y < 0 || y >= MAP_H) {
        return TileType::Wall;
    }
    return tiles[y][x];
}

void Room::setTile(int x, int y, TileType tile) {
    if (x >= 0 && x < MAP_W && y >= 0 && y < MAP_H) {
        tiles[y][x] = tile;
    }
}