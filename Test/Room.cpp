#include "Room.h"

using namespace Config;

Room::Room()
{
    for (auto& row : m_cells)
    {
        row.fill(CellType::Empty);
    }
}

void Room::buildPerimeter(bool gateNorth, bool gateSouth, bool gateWest, bool gateEast)
{
    m_resourceSpawns.clear();
    for (auto& row : m_cells)
    {
        row.fill(CellType::Empty);
    }

    // Суцільні стіни по периметру.
    for (int x = 0; x < ROOM_WIDTH; ++x)
    {
        m_cells[0][x] = CellType::Wall;
        m_cells[ROOM_HEIGHT - 1][x] = CellType::Wall;
    }
    for (int y = 0; y < ROOM_HEIGHT; ++y)
    {
        m_cells[y][0] = CellType::Wall;
        m_cells[y][ROOM_WIDTH - 1] = CellType::Wall;
    }

    // Ворота по центру кожної сторони, де є сусідній квадрат.
    for (int d = -GATE_HALF_SIZE; d <= GATE_HALF_SIZE; ++d)
    {
        const int gateX = GATE_CENTER_X + d;
        const int gateY = GATE_CENTER_Y + d;

        if (gateNorth) { m_cells[0][gateX] = CellType::Empty; }
        if (gateSouth) { m_cells[ROOM_HEIGHT - 1][gateX] = CellType::Empty; }
        if (gateWest)  { m_cells[gateY][0] = CellType::Empty; }
        if (gateEast)  { m_cells[gateY][ROOM_WIDTH - 1] = CellType::Empty; }
    }
}

bool Room::inBounds(int x, int y) const
{
    return x >= 0 && x < ROOM_WIDTH && y >= 0 && y < ROOM_HEIGHT;
}

CellType Room::getCell(int x, int y) const
{
    if (!inBounds(x, y))
    {
        return CellType::Wall;   // за межами квадрата поводимось як зі стіною
    }
    return m_cells[y][x];
}

bool Room::setCell(int x, int y, CellType type)
{
    if (!inBounds(x, y))
    {
        return false;
    }
    m_cells[y][x] = type;
    return true;
}

bool Room::isWalkable(int x, int y) const
{
    return getCell(x, y) == CellType::Empty;
}

void Room::fillArea(int x, int y, int width, int height, CellType type)
{
    for (int cy = y; cy < y + height; ++cy)
    {
        for (int cx = x; cx < x + width; ++cx)
        {
            setCell(cx, cy, type);
        }
    }
}

bool Room::touchesGateLanes(int x, int y, int width, int height)
{
    // Коридори: смуги шириною 2*GATE_HALF_SIZE+1 через центр квадрата.
    const bool overlapsVerticalLane =
        x <= GATE_CENTER_X + GATE_HALF_SIZE && x + width - 1 >= GATE_CENTER_X - GATE_HALF_SIZE;
    const bool overlapsHorizontalLane =
        y <= GATE_CENTER_Y + GATE_HALF_SIZE && y + height - 1 >= GATE_CENTER_Y - GATE_HALF_SIZE;
    return overlapsVerticalLane || overlapsHorizontalLane;
}

bool Room::tryPlace(int x, int y, int width, int height, CellType type)
{
    // Об'єкт і його відступ (1 клітинка) мають лежати всередині периметра.
    if (x < 2 || y < 2 || x + width > ROOM_WIDTH - 2 || y + height > ROOM_HEIGHT - 2)
    {
        return false;
    }
    if (touchesGateLanes(x, y, width, height))
    {
        return false;
    }

    // Об'єкт плюс «кільце» навколо нього мають бути порожніми.
    for (int cy = y - 1; cy <= y + height; ++cy)
    {
        for (int cx = x - 1; cx <= x + width; ++cx)
        {
            if (m_cells[cy][cx] != CellType::Empty)
            {
                return false;
            }
        }
    }

    fillArea(x, y, width, height, type);

    if (isResource(type))
    {
        for (int cy = y; cy < y + height; ++cy)
        {
            for (int cx = x; cx < x + width; ++cx)
            {
                m_resourceSpawns.push_back({ cx, cy, type });
            }
        }
    }
    return true;
}

void Room::regrowResources(int skipX, int skipY)
{
    for (const ResourceSpawn& spawn : m_resourceSpawns)
    {
        if (spawn.x == skipX && spawn.y == skipY)
        {
            continue;
        }
        if (m_cells[spawn.y][spawn.x] == CellType::Empty)
        {
            m_cells[spawn.y][spawn.x] = spawn.type;
        }
    }
}
