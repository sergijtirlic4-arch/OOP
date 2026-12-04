#pragma once

#include <array>
#include <vector>

#include "GameTypes.h"

// -----------------------------------------------------------------------------
//  Room — один квадрат карти: сітка ROOM_WIDTH x ROOM_HEIGHT клітинок.
//  Відповідає за зберігання клітинок і безпечний доступ до них (з перевіркою
//  меж). Правила переходів між квадратами та взаємодії — у класі World.
// -----------------------------------------------------------------------------
class Room
{
public:
    Room();

    // Скидає квадрат: порожня земля + стіни по периметру. У сторонах, де є
    // сусідній квадрат (gate* == true), у стіні залишаються ворота.
    void buildPerimeter(bool gateNorth, bool gateSouth, bool gateWest, bool gateEast);

    bool inBounds(int x, int y) const;
    CellType getCell(int x, int y) const;            // поза межами повертає Wall
    bool setCell(int x, int y, CellType type);       // false, якщо поза межами
    bool isWalkable(int x, int y) const;             // лише порожня клітинка прохідна

    void fillArea(int x, int y, int width, int height, CellType type);

    // Ставить прямокутний об'єкт, якщо навколо нього (з відступом в 1 клітинку)
    // усе вільне, він не торкається периметра та не перекриває коридори воріт.
    // Завдяки відступам вільна земля завжди залишається зв'язною.
    bool tryPlace(int x, int y, int width, int height, CellType type);

    // Повертає зібрані ресурси на місце (клітинку skipX/skipY пропускає —
    // там може стояти герой).
    void regrowResources(int skipX, int skipY);

private:
    struct ResourceSpawn
    {
        int x;
        int y;
        CellType type;
    };

    static bool touchesGateLanes(int x, int y, int width, int height);

    std::array<std::array<CellType, Config::ROOM_WIDTH>, Config::ROOM_HEIGHT> m_cells;
    std::vector<ResourceSpawn> m_resourceSpawns;
};
