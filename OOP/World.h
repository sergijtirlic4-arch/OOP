#pragma once

#include <array>
#include <string>
#include <vector>

#include "Boss.h"
#include "GameTypes.h"
#include "Player.h"
#include "Room.h"

// Результат спроби кроку героя.
enum class MoveResult
{
    Moved,         // герой став на сусідню клітинку
    ChangedRoom,   // герой перейшов у сусідній квадрат
    Blocked,       // шлях перекрито (стіна, ресурс, таверна, NPC, межа світу)
    BossContact    // попереду бос — треба починати бій
};

// Що саме трапилося при натисканні клавіші взаємодії.
enum class InteractionType
{
    None,
    Harvested,
    Tavern,
    Npc,
    Boss
};

struct InteractionResult
{
    InteractionType type;
    CellType harvested;   // який ресурс зібрано (лише для Harvested)

    explicit InteractionResult(InteractionType t = InteractionType::None,
                               CellType h = CellType::Empty)
        : type(t), harvested(h)
    {
    }
};

// Діалог з NPC: ім'я співрозмовника та сторінки тексту.
struct Dialogue
{
    std::wstring speaker;
    std::vector<std::wstring> pages;
};

// Ролі NPC (від ролі залежить, що саме він розповідає).
enum class NpcRole
{
    Elder,
    Hunter,
    Merchant,
    Miner,
    Wanderer
};

// Розташування NPC у світі: у кожному квадраті не більше одного.
struct NpcSpot
{
    int roomX;
    int roomY;
    int x;
    int y;
    NpcRole role;
};

// -----------------------------------------------------------------------------
//  World — сітка 3x3 квадратів Room та 4 боси. Знає правила карти: прохідність,
//  переходи між квадратами, добування ресурсів, таверну, NPC та босів.
// -----------------------------------------------------------------------------
class World
{
public:
    World();

    // ----- Доступ до квадратів -----
    bool isValidRoom(int roomX, int roomY) const;
    const Room& getRoom(int roomX, int roomY) const;
    const Room& getCurrentRoom(const Player& player) const;

    // ----- Дії героя -----
    MoveResult movePlayer(Player& player, int dx, int dy) const;
    InteractionResult interact(Player& player);
    void respawnResources(const Player& player);

    // ----- NPC та підказки -----
    std::wstring getNearbyHint(const Player& player) const;   // порожній рядок, якщо поруч нічого
    Dialogue getNpcDialogue(const Player& player) const;      // залежить від прогресу гравця

    // ----- Боси -----
    int getBossCount() const;
    const Boss& getBoss(int index) const;
    Boss* findAdjacentBoss(const Player& player);
    void removeBoss(const Boss& boss);                        // прибирає переможеного боса з карти
    int getDefeatedBossCount() const;
    bool areAllBossesDefeated() const;

private:
    // Налаштування світу.
    void setupZones();
    void setupBosses();
    void setupVillage();

    // Переходи між квадратами.
    MoveResult changeRoom(Player& player, int dx, int dy) const;
    bool findEntryCell(const Room& room, int preferredX, int preferredY,
                       bool movedHorizontally, int& outX, int& outY) const;

    // Пошук об'єктів.
    int findBossIndexAt(int roomX, int roomY, int cellX, int cellY) const;
    const NpcSpot* findNpcInRoom(int roomX, int roomY) const;

    // Тексти NPC.
    Dialogue buildDialogue(NpcRole role) const;
    std::vector<std::wstring> describeBossesInRow(int roomY) const;

    std::array<std::array<Room, Config::WORLD_SIZE>, Config::WORLD_SIZE> m_rooms;  // [roomY][roomX]
    std::vector<Boss> m_bosses;
    std::vector<NpcSpot> m_npcs;
};
