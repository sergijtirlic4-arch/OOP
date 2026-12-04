#pragma once
#include "GameTypes.h"

class Room {
    TileType tiles[MAP_H][MAP_W];
public:
    Room();
    void clearRoom();
    TileType getTile(int x, int y) const;
    void setTile(int x, int y, TileType tile);
};
