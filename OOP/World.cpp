#include "World.h"

#include <random>
#include <stdexcept>
#include <utility>

using namespace Config;

namespace
{
    // ----- Дані світу ------------------------------------------------------

    struct BossSpec
    {
        const wchar_t* name;
        int roomX;
        int roomY;
        int x;          // лівий верхній кут боса в квадраті
        int y;
        int maxHp;
        int attack;
        int rewardGold;
    };

    // Чотири боси — по одному в кожному кутовому квадраті. Сила зростає.
    const BossSpec BOSS_SPECS[BOSS_COUNT] =
    {
        { L"Гоблін-ватажок",  0, 0, 20,  4,  60, 10,  40 },
        { L"Кам'яний Голем",  2, 0,  5,  5, 110, 14,  70 },
        { L"Болотна Відьма",  0, 2, 20, 13, 160, 19, 100 },
        { L"Лицар-Некромант", 2, 2,  6, 13, 220, 26, 150 }
    };

    // Таверна стоїть у центральному квадраті.
    const int TAVERN_X = 6;
    const int TAVERN_Y = 4;

    // NPC стоять у «хрестових» (не кутових) квадратах.
    const NpcSpot NPC_SPOTS[] =
    {
        { 1, 1, 11,  5, NpcRole::Elder    },
        { 1, 0,  8,  5, NpcRole::Hunter   },
        { 0, 1,  7,  5, NpcRole::Merchant },
        { 2, 1, 22,  5, NpcRole::Miner    },
        { 1, 2,  8, 14, NpcRole::Wanderer }
    };

    // ----- Допоміжні функції -----------------------------------------------

    std::wstring num(int value)
    {
        return std::to_wstring(value);
    }

    // Чотири напрями; перший — напрям, у який дивиться герой.
    std::vector<std::pair<int, int>> priorityDirections(const Player& player)
    {
        static const int ALL[4][2] = { { 0, -1 }, { 0, 1 }, { -1, 0 }, { 1, 0 } };

        std::vector<std::pair<int, int>> directions;
        directions.emplace_back(player.getFacingX(), player.getFacingY());
        for (const auto& d : ALL)
        {
            if (d[0] != player.getFacingX() || d[1] != player.getFacingY())
            {
                directions.emplace_back(d[0], d[1]);
            }
        }
        return directions;
    }

    // Розміщення фіксованих об'єктів: якщо не вийшло — це помилка в даних світу.
    void placeOrThrow(Room& room, int x, int y, int width, int height, CellType type)
    {
        if (!room.tryPlace(x, y, width, height, type))
        {
            throw std::logic_error("World setup: cannot place a fixed map object");
        }
    }

    // Випадково розставляє скелі, дерева та руду (з фіксованим seed).
    void populateRoom(Room& room, std::mt19937& rng)
    {
        std::uniform_int_distribution<int> distX(2, ROOM_WIDTH - 3);
        std::uniform_int_distribution<int> distY(2, ROOM_HEIGHT - 3);
        std::uniform_int_distribution<int> rockWidth(1, 3);
        std::uniform_int_distribution<int> rockHeight(1, 2);

        auto scatter = [&](int count, CellType type, bool variableSize)
        {
            int placed = 0;
            for (int attempt = 0; attempt < PLACEMENT_ATTEMPTS && placed < count; ++attempt)
            {
                const int w = variableSize ? rockWidth(rng) : 1;
                const int h = variableSize ? rockHeight(rng) : 1;
                if (room.tryPlace(distX(rng), distY(rng), w, h, type))
                {
                    ++placed;
                }
            }
        };

        scatter(ROCKS_PER_ROOM, CellType::Wall, true);
        scatter(WOOD_PER_ROOM, CellType::Wood, false);
        scatter(ORE_PER_ROOM, CellType::Ore, false);
    }
}

// =============================================================================
//  Створення світу
// =============================================================================

World::World()
{
    setupZones();
}

void World::setupZones()
{
    // 1. Стіни по периметру; ворота лише там, де є сусідній квадрат.
    for (int ry = 0; ry < WORLD_SIZE; ++ry)
    {
        for (int rx = 0; rx < WORLD_SIZE; ++rx)
        {
            m_rooms[ry][rx].buildPerimeter(
                ry > 0,                 // північ
                ry < WORLD_SIZE - 1,    // південь
                rx > 0,                 // захід
                rx < WORLD_SIZE - 1);   // схід
        }
    }

    // 2. Фіксовані об'єкти: боси, таверна, NPC.
    setupBosses();
    setupVillage();

    // 3. Випадкові скелі та ресурси у всіх 9 зонах.
    std::mt19937 rng(WORLD_SEED);
    for (int ry = 0; ry < WORLD_SIZE; ++ry)
    {
        for (int rx = 0; rx < WORLD_SIZE; ++rx)
        {
            populateRoom(m_rooms[ry][rx], rng);
        }
    }
}

void World::setupBosses()
{
    m_bosses.reserve(BOSS_COUNT);   // вказівники на босів лишаються дійсними
    for (const BossSpec& spec : BOSS_SPECS)
    {
        m_bosses.emplace_back(spec.name, spec.roomX, spec.roomY, spec.x, spec.y,
                              spec.maxHp, spec.attack, spec.rewardGold);
        placeOrThrow(m_rooms[spec.roomY][spec.roomX], spec.x, spec.y,
                     BOSS_SIZE, BOSS_SIZE, CellType::Boss);
    }
}

void World::setupVillage()
{
    placeOrThrow(m_rooms[START_ROOM_Y][START_ROOM_X], TAVERN_X, TAVERN_Y,
                 TAVERN_WIDTH, TAVERN_HEIGHT, CellType::Tavern);

    for (const NpcSpot& spot : NPC_SPOTS)
    {
        placeOrThrow(m_rooms[spot.roomY][spot.roomX], spot.x, spot.y, 1, 1, CellType::Npc);
        m_npcs.push_back(spot);
    }
}

// =============================================================================
//  Доступ до квадратів
// =============================================================================

bool World::isValidRoom(int roomX, int roomY) const
{
    return roomX >= 0 && roomX < WORLD_SIZE && roomY >= 0 && roomY < WORLD_SIZE;
}

const Room& World::getRoom(int roomX, int roomY) const
{
    return m_rooms.at(roomY).at(roomX);   // at() кидає виняток при виході за межі
}

const Room& World::getCurrentRoom(const Player& player) const
{
    return getRoom(player.getRoomX(), player.getRoomY());
}

// =============================================================================
//  Рух та переходи між квадратами
// =============================================================================

MoveResult World::movePlayer(Player& player, int dx, int dy) const
{
    player.setFacing(dx, dy);

    const Room& room = getCurrentRoom(player);
    const int targetX = player.getX() + dx;
    const int targetY = player.getY() + dy;

    // Крок усередині поточного квадрата.
    if (room.inBounds(targetX, targetY))
    {
        const CellType cell = room.getCell(targetX, targetY);
        if (cell == CellType::Boss)
        {
            return MoveResult::BossContact;
        }
        if (cell != CellType::Empty)
        {
            return MoveResult::Blocked;
        }
        player.moveBy(dx, dy);
        return MoveResult::Moved;
    }

    // Крок за край квадрата — спробуємо перейти в сусідній.
    return changeRoom(player, dx, dy);
}

MoveResult World::changeRoom(Player& player, int dx, int dy) const
{
    const int newRoomX = player.getRoomX() + dx;
    const int newRoomY = player.getRoomY() + dy;
    if (!isValidRoom(newRoomX, newRoomY))
    {
        return MoveResult::Blocked;   // край світу
    }

    // Герой з'являється біля протилежного краю нової зони; координата вздовж
    // краю зберігається, тож вона збігається з воротами сусіда.
    const int preferredX = (dx > 0) ? 0 : (dx < 0) ? ROOM_WIDTH - 1 : player.getX();
    const int preferredY = (dy > 0) ? 0 : (dy < 0) ? ROOM_HEIGHT - 1 : player.getY();

    int entryX = 0;
    int entryY = 0;
    if (!findEntryCell(getRoom(newRoomX, newRoomY), preferredX, preferredY,
                       dx != 0, entryX, entryY))
    {
        return MoveResult::Blocked;
    }

    player.setRoom(newRoomX, newRoomY);
    player.setPosition(entryX, entryY);
    return MoveResult::ChangedRoom;
}

bool World::findEntryCell(const Room& room, int preferredX, int preferredY,
                          bool movedHorizontally, int& outX, int& outY) const
{
    // 1. Звичайний випадок: бажана клітинка вільна.
    if (room.isWalkable(preferredX, preferredY))
    {
        outX = preferredX;
        outY = preferredY;
        return true;
    }

    // 2. Крайовий випадок: шукаємо найближчу вільну клітинку вздовж того ж краю.
    const int span = movedHorizontally ? ROOM_HEIGHT : ROOM_WIDTH;
    for (int offset = 1; offset < span; ++offset)
    {
        for (int sign = -1; sign <= 1; sign += 2)
        {
            const int x = movedHorizontally ? preferredX : preferredX + sign * offset;
            const int y = movedHorizontally ? preferredY + sign * offset : preferredY;
            if (room.isWalkable(x, y))
            {
                outX = x;
                outY = y;
                return true;
            }
        }
    }

    // 3. Запасний варіант: будь-яка вільна клітинка квадрата.
    for (int y = 0; y < ROOM_HEIGHT; ++y)
    {
        for (int x = 0; x < ROOM_WIDTH; ++x)
        {
            if (room.isWalkable(x, y))
            {
                outX = x;
                outY = y;
                return true;
            }
        }
    }
    return false;
}

// =============================================================================
//  Взаємодія: ресурси, таверна, NPC, боси
// =============================================================================

InteractionResult World::interact(Player& player)
{
    Room& room = m_rooms.at(player.getRoomY()).at(player.getRoomX());

    for (const auto& dir : priorityDirections(player))
    {
        const int cellX = player.getX() + dir.first;
        const int cellY = player.getY() + dir.second;
        const CellType cell = room.getCell(cellX, cellY);

        switch (cell)
        {
        case CellType::Wood:
            room.setCell(cellX, cellY, CellType::Empty);
            player.addWood(1);
            return InteractionResult(InteractionType::Harvested, cell);

        case CellType::Ore:
            room.setCell(cellX, cellY, CellType::Empty);
            player.addOre(1);
            return InteractionResult(InteractionType::Harvested, cell);

        case CellType::Tavern:
            return InteractionResult(InteractionType::Tavern);

        case CellType::Npc:
            return InteractionResult(InteractionType::Npc);

        case CellType::Boss:
            return InteractionResult(InteractionType::Boss);

        default:
            break;   // порожньо або стіна — дивимося в інший бік
        }
    }
    return InteractionResult(InteractionType::None);
}

void World::respawnResources(const Player& player)
{
    for (int ry = 0; ry < WORLD_SIZE; ++ry)
    {
        for (int rx = 0; rx < WORLD_SIZE; ++rx)
        {
            const bool playerHere = (rx == player.getRoomX() && ry == player.getRoomY());
            m_rooms[ry][rx].regrowResources(playerHere ? player.getX() : -1,
                                            playerHere ? player.getY() : -1);
        }
    }
}

std::wstring World::getNearbyHint(const Player& player) const
{
    const Room& room = getCurrentRoom(player);

    for (const auto& dir : priorityDirections(player))
    {
        const int cellX = player.getX() + dir.first;
        const int cellY = player.getY() + dir.second;

        switch (room.getCell(cellX, cellY))
        {
        case CellType::Wood:
            return L"Дерево поруч. Натисніть E, щоб зібрати.";

        case CellType::Ore:
            return L"Руда поруч. Натисніть E, щоб зібрати.";

        case CellType::Tavern:
            return L"Таверна поруч. Натисніть E, щоб зайти.";

        case CellType::Npc:
            return L"Поруч NPC. Натисніть E, щоб поговорити.";

        case CellType::Boss:
        {
            const int index = findBossIndexAt(player.getRoomX(), player.getRoomY(), cellX, cellY);
            if (index >= 0)
            {
                return L"Перед вами " + m_bosses[index].getName() +
                       L"! Натисніть E або ступіть уперед, щоб битися.";
            }
            break;
        }

        default:
            break;
        }
    }
    return L"";
}

// =============================================================================
//  Боси
// =============================================================================

int World::getBossCount() const
{
    return static_cast<int>(m_bosses.size());
}

const Boss& World::getBoss(int index) const
{
    return m_bosses.at(static_cast<std::size_t>(index));
}

int World::findBossIndexAt(int roomX, int roomY, int cellX, int cellY) const
{
    for (std::size_t i = 0; i < m_bosses.size(); ++i)
    {
        const Boss& boss = m_bosses[i];
        if (!boss.isDefeated() && boss.isInRoom(roomX, roomY) && boss.occupies(cellX, cellY))
        {
            return static_cast<int>(i);
        }
    }
    return -1;
}

Boss* World::findAdjacentBoss(const Player& player)
{
    const Room& room = getCurrentRoom(player);

    for (const auto& dir : priorityDirections(player))
    {
        const int cellX = player.getX() + dir.first;
        const int cellY = player.getY() + dir.second;
        if (room.getCell(cellX, cellY) != CellType::Boss)
        {
            continue;
        }

        const int index = findBossIndexAt(player.getRoomX(), player.getRoomY(), cellX, cellY);
        if (index >= 0)
        {
            return &m_bosses[static_cast<std::size_t>(index)];
        }
    }
    return nullptr;
}

void World::removeBoss(const Boss& boss)
{
    // Бос зникає з карти: його клітинки стають порожньою землею.
    m_rooms.at(boss.getRoomY()).at(boss.getRoomX())
        .fillArea(boss.getX(), boss.getY(), BOSS_SIZE, BOSS_SIZE, CellType::Empty);
}

int World::getDefeatedBossCount() const
{
    int count = 0;
    for (const Boss& boss : m_bosses)
    {
        if (boss.isDefeated())
        {
            ++count;
        }
    }
    return count;
}

bool World::areAllBossesDefeated() const
{
    return getDefeatedBossCount() == getBossCount();
}

// =============================================================================
//  NPC та діалоги
// =============================================================================

const NpcSpot* World::findNpcInRoom(int roomX, int roomY) const
{
    for (const NpcSpot& npc : m_npcs)
    {
        if (npc.roomX == roomX && npc.roomY == roomY)
        {
            return &npc;
        }
    }
    return nullptr;
}

Dialogue World::getNpcDialogue(const Player& player) const
{
    const NpcSpot* npc = findNpcInRoom(player.getRoomX(), player.getRoomY());
    if (npc == nullptr)
    {
        return Dialogue();
    }
    return buildDialogue(npc->role);
}

// Розповідь про живих босів у вказаному ряду квадратів (0 — північ, 2 — південь).
std::vector<std::wstring> World::describeBossesInRow(int roomY) const
{
    std::vector<std::wstring> lines;
    for (const Boss& boss : m_bosses)
    {
        if (boss.getRoomY() == roomY && !boss.isDefeated())
        {
            lines.push_back(boss.getName() + L" чатує у квадраті [" +
                            num(boss.getRoomX()) + L", " + num(boss.getRoomY()) + L"].");
        }
    }
    return lines;
}

// Репліки залежать від кількості переможених босів.
Dialogue World::buildDialogue(NpcRole role) const
{
    const int defeated = getDefeatedBossCount();
    Dialogue dialogue;

    switch (role)
    {
    case NpcRole::Elder:
        dialogue.speaker = L"Староста Орест";
        if (defeated == 0)
        {
            dialogue.pages =
            {
                L"Вітаю, мандрівнику! Чотири чудовиська тероризують наші землі, і лише ти здатен їх здолати.",
                L"Рубай дерево й продавай його в таверні. Руда потрібна, щоб кувати кращі мечі та броню.",
                L"Чудовиська ховаються в кутових квадратах карти. Розпитай мисливця, торговку, гірника й мандрівника."
            };
        }
        else if (defeated < BOSS_COUNT - 1)
        {
            dialogue.pages =
            {
                L"Переможено босів: " + num(defeated) + L" із " + num(BOSS_COUNT) + L". Край дякує тобі, герою!",
                L"Попереду сильніші вороги. Не соромся відступити, купити броню й повернутися."
            };
        }
        else
        {
            dialogue.pages = { L"Лишився останній бос! Уся надія на тебе." };
        }
        break;

    case NpcRole::Hunter:
    case NpcRole::Wanderer:
    {
        const bool north = (role == NpcRole::Hunter);
        dialogue.speaker = north ? L"Мисливець Тарас" : L"Мандрівник Іван";
        dialogue.pages = describeBossesInRow(north ? 0 : WORLD_SIZE - 1);
        if (dialogue.pages.empty())
        {
            dialogue.pages.push_back(north
                ? L"На півночі тепер тихо. Дякую, що розчистив ці землі!"
                : L"На півдні тепер тихо. Дякую, що розчистив ці землі!");
        }
        else
        {
            dialogue.pages.insert(dialogue.pages.begin(),
                north ? L"Я багато бачив у лісах півночі. Слухай уважно."
                      : L"Я обійшов увесь південь. Ось що мені відомо.");
        }
        break;
    }

    case NpcRole::Merchant:
        dialogue.speaker = L"Торговка Мар'яна";
        dialogue.pages =
        {
            L"Таверна купує дерево по " + num(WOOD_SELL_PRICE) + L" золота за штуку. Не лишай запаси без діла!",
            L"У бою " + num(HEAL_WOOD_COST) + L" дерева загоять " + num(HEAL_AMOUNT) +
                L" HP, а " + num(HEAVY_STRIKE_ORE_COST) + L" руда дасть подвійний удар.",
            L"Бій іде кепсько? Відступи: бос відновить здоров'я, зате ти житимеш."
        };
        break;

    case NpcRole::Miner:
        dialogue.speaker = L"Гірник Данило";
        dialogue.pages =
        {
            L"Синє каміння - це руда. Без неї меча не викуєш.",
            L"Броня дає і захист, і додаткове здоров'я. Не економ на ній!"
        };
        if (defeated >= 2)
        {
            dialogue.pages.push_back(L"Бачу, ти вже загартований у боях!");
        }
        break;
    }

    return dialogue;
}
