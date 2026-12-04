#pragma once

const int MAP_W = 20;
const int MAP_H = 15;
const int GRID_SIZE = 3;

enum class TileType {
    Empty,
    Wall,
    Wood,
    Ore,
    Tavern,
    Npc,
    BossTile
};

enum class GameStateType {
    Map,
    Dialog,
    Tavern,
    Combat,
    Victory,
    GameOver
};