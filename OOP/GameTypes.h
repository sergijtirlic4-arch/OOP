#pragma once

// =============================================================================
//  GameTypes.h
//  Спільні константи, типи клітинок і режими гри.
//  Тут немає логіки: файл підключають усі модулі, тому він сам
//  не залежить від жодного іншого файлу проєкту (немає циклічних #include).
// =============================================================================

namespace Config
{
    // ----- Світ ------------------------------------------------------------
    constexpr int WORLD_SIZE    = 3;    // світ — сітка 3x3 квадрати
    constexpr int ROOM_WIDTH    = 30;   // ширина одного квадрата (клітинок)
    constexpr int ROOM_HEIGHT   = 20;   // висота одного квадрата (клітинок)
    constexpr int BOSS_COUNT    = 4;
    constexpr int BOSS_SIZE     = 2;    // бос займає 2x2 клітинки
    constexpr int TAVERN_WIDTH  = 3;    // таверна займає 3x2 клітинки
    constexpr int TAVERN_HEIGHT = 2;

    // Ворота в стіні: по центру кожної сторони, шириною 2*GATE_HALF_SIZE+1.
    // Ті самі «коридори» залишаються вільними всередині квадрата, тому
    // після переходу герой завжди опиняється на прохідній клітинці.
    constexpr int GATE_CENTER_X  = ROOM_WIDTH / 2;
    constexpr int GATE_CENTER_Y  = ROOM_HEIGHT / 2;
    constexpr int GATE_HALF_SIZE = 1;

    // Стартова точка героя — центр центрального квадрата (там таверна).
    constexpr int START_ROOM_X = WORLD_SIZE / 2;
    constexpr int START_ROOM_Y = WORLD_SIZE / 2;
    constexpr int START_X      = GATE_CENTER_X;
    constexpr int START_Y      = GATE_CENTER_Y;

    // Генерація внутрішніх елементів квадрата (скелі, дерева, руда).
    constexpr unsigned int WORLD_SEED         = 20240u;  // фіксований seed: світ однаковий щоразу
    constexpr int          ROCKS_PER_ROOM     = 4;
    constexpr int          WOOD_PER_ROOM      = 10;
    constexpr int          ORE_PER_ROOM       = 4;
    constexpr int          PLACEMENT_ATTEMPTS = 200;

    // ----- Герой та економіка ----------------------------------------------
    constexpr int PLAYER_START_HP    = 100;
    constexpr int PLAYER_BASE_ATTACK = 10;
    constexpr int MIN_DAMAGE         = 1;    // шкода ніколи не опускається нижче цього

    constexpr int MAX_SWORD_LEVEL     = 3;
    constexpr int SWORD_ATTACK_BONUS  = 8;   // +атаки за кожен рівень меча
    constexpr int SWORD_GOLD_BASE     = 40;  // ціна рівня n: BASE * n
    constexpr int SWORD_ORE_BASE      = 2;

    constexpr int MAX_ARMOR_LEVEL     = 3;
    constexpr int ARMOR_DEFENSE_BONUS = 3;   // +захисту за кожен рівень броні
    constexpr int ARMOR_HP_BONUS      = 25;  // +максимального HP за кожен рівень броні
    constexpr int ARMOR_GOLD_BASE     = 30;
    constexpr int ARMOR_ORE_BASE      = 1;

    constexpr int WOOD_SELL_PRICE = 5;       // золота за одиницю дерева
    constexpr int SLEEP_PRICE     = 10;      // ціна сну в таверні

    // Дії в бою
    constexpr int HEAL_WOOD_COST          = 3;   // дерева на одне лікування
    constexpr int HEAL_AMOUNT             = 30;  // скільки HP повертає лікування
    constexpr int HEAVY_STRIKE_ORE_COST   = 1;   // руди на сильний удар
    constexpr int HEAVY_STRIKE_MULTIPLIER = 2;   // у скільки разів сильніший удар

    // ----- Екран -----------------------------------------------------------
    // Ліва панель: колонки [PANEL_X, PANEL_X + PANEL_WIDTH).
    // Права панель (карта): починається з колонки MAP_ORIGIN_X.
    constexpr int CONSOLE_WIDTH  = 110;
    constexpr int CONSOLE_HEIGHT = 30;

    constexpr int PANEL_X     = 0;
    constexpr int PANEL_WIDTH = 44;

    constexpr int MAP_CELL_CHARS   = 2;      // одна клітинка карти = 2 символи (виходить майже квадрат)
    constexpr int MAP_ORIGIN_X     = 46;
    constexpr int MAP_ORIGIN_Y     = 1;
    constexpr int MAP_PIXEL_WIDTH  = ROOM_WIDTH * MAP_CELL_CHARS;

    // Рядки лівої панелі
    constexpr int ROW_TITLE         = 0;
    constexpr int ROW_LOCATION      = 1;
    constexpr int ROW_SEPARATOR     = 2;
    constexpr int ROW_HP            = 3;
    constexpr int ROW_ATTACK        = 4;
    constexpr int ROW_DEFENSE       = 5;
    constexpr int ROW_GOLD          = 6;
    constexpr int ROW_RESOURCES     = 7;
    constexpr int ROW_BOSS_HEADER   = 9;
    constexpr int ROW_BOSS_FIRST    = 10;                       // 4 рядки: 10..13
    constexpr int ROW_DIALOG_HEADER = 15;
    constexpr int ROW_DIALOG_FIRST  = 16;
    constexpr int DIALOG_ROWS       = 11;                       // рядки 16..26
    constexpr int ROW_CONTROLS_FIRST = ROW_DIALOG_FIRST + DIALOG_ROWS;  // 27
    constexpr int CONTROLS_ROWS      = 3;                       // рядки 27..29

    // Перевірки на етапі компіляції: панелі не перекриваються і все вміщується в консоль.
    static_assert(PANEL_X + PANEL_WIDTH <= MAP_ORIGIN_X, "Left panel overlaps the map");
    static_assert(MAP_ORIGIN_X + MAP_PIXEL_WIDTH < CONSOLE_WIDTH, "Map does not fit the console width");
    static_assert(MAP_ORIGIN_Y + ROOM_HEIGHT < CONSOLE_HEIGHT, "Map does not fit the console height");
    static_assert(ROW_BOSS_FIRST + BOSS_COUNT < ROW_DIALOG_HEADER, "Boss list overlaps the dialog window");
    static_assert(ROW_CONTROLS_FIRST + CONTROLS_ROWS <= CONSOLE_HEIGHT, "Controls do not fit the console height");
}

// Тип клітинки карти.
enum class CellType
{
    Empty,   // вільна земля
    Wall,    // стіна / скеля
    Wood,    // ресурс 1 — дерево
    Ore,     // ресурс 2 — руда
    Tavern,
    Npc,
    Boss
};

// Режими (стани) гри.
enum class GameState
{
    Exploring,   // дослідження карти
    TavernMenu,  // меню таверни
    NpcDialog,   // діалог з NPC
    BossBattle,  // покроковий бій
    Victory,     // фінальний екран перемоги
    Defeat       // фінальний екран поразки
};

// Чи є клітинка добувним ресурсом.
inline bool isResource(CellType type)
{
    return type == CellType::Wood || type == CellType::Ore;
}
