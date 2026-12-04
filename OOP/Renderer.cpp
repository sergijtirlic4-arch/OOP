#include "Renderer.h"

#include <algorithm>
#include <sstream>

#include "Player.h"
#include "World.h"

using namespace Config;

namespace
{
    // ----- Палітра карти ---------------------------------------------------
    constexpr TextColor COLOR_EMPTY  = TextColor::DarkGreen;
    constexpr TextColor COLOR_WALL   = TextColor::Gray;
    constexpr TextColor COLOR_WOOD   = TextColor::Brown;
    constexpr TextColor COLOR_ORE    = TextColor::Blue;
    constexpr TextColor COLOR_TAVERN = TextColor::Yellow;
    constexpr TextColor COLOR_NPC    = TextColor::Cyan;
    constexpr TextColor COLOR_BOSS   = TextColor::Red;
    constexpr TextColor COLOR_HERO   = TextColor::White;

    // ----- Геометрія допоміжних елементів ----------------------------------
    constexpr int BAR_LABEL_WIDTH = 20;      // текст перед смужкою HP
    constexpr int BAR_WIDTH       = 20;      // довжина смужки у символах

    constexpr int LEGEND_Y            = MAP_ORIGIN_Y + ROOM_HEIGHT + 1;   // під картою
    constexpr int LEGEND_COLUMN_WIDTH = 18;
    constexpr int MINIMAP_X           = MAP_ORIGIN_X + 2 * LEGEND_COLUMN_WIDTH + 6;
    constexpr int MINIMAP_CELL_STEP   = 3;   // 2 символи блока + 1 пропуск

    constexpr int END_BANNER_WIDTH = 60;
    constexpr int END_BANNER_TOP   = 6;

    static_assert(LEGEND_Y + 4 <= CONSOLE_HEIGHT, "Legend does not fit the console height");
    static_assert(MINIMAP_X + WORLD_SIZE * MINIMAP_CELL_STEP <= CONSOLE_WIDTH, "Minimap does not fit the console width");

    struct LegendEntry
    {
        TextColor color;
        const wchar_t* label;
    };

    const LegendEntry LEGEND[] =
    {
        { COLOR_EMPTY,  L"Земля"   }, { COLOR_WALL, L"Стіна"  },
        { COLOR_WOOD,   L"Дерево"  }, { COLOR_ORE,  L"Руда"   },
        { COLOR_TAVERN, L"Таверна" }, { COLOR_NPC,  L"NPC"    },
        { COLOR_BOSS,   L"Бос"     }, { COLOR_HERO, L"Герой"  }
    };

    WORD toAttribute(TextColor color)
    {
        return static_cast<WORD>(color);
    }

    int centerOffset(const std::wstring& text, int width)
    {
        return std::max(0, (width - static_cast<int>(text.size())) / 2);
    }

    std::wstring num(int value)
    {
        return std::to_wstring(value);
    }
}

// =============================================================================
//  Ініціалізація та очищення
// =============================================================================

Renderer::Renderer()
    : m_out(GetStdHandle(STD_OUTPUT_HANDLE))
    , m_originalAttributes(toAttribute(TextColor::Gray))
{
    CONSOLE_SCREEN_BUFFER_INFO info;
    if (GetConsoleScreenBufferInfo(m_out, &info))
    {
        m_originalAttributes = info.wAttributes;
    }

    CONSOLE_CURSOR_INFO cursor;
    cursor.dwSize = 1;
    cursor.bVisible = FALSE;              // ховаємо курсор — менше мерехтіння
    SetConsoleCursorInfo(m_out, &cursor);

    invalidateMap();
}

Renderer::~Renderer()
{
    clearScreen();
    SetConsoleTextAttribute(m_out, m_originalAttributes);

    CONSOLE_CURSOR_INFO cursor;
    cursor.dwSize = 25;
    cursor.bVisible = TRUE;
    SetConsoleCursorInfo(m_out, &cursor);
}

void Renderer::invalidateMap()
{
    for (auto& row : m_mapCache)
    {
        row.fill(0xFF);
    }
}

void Renderer::clearScreen()
{
    CONSOLE_SCREEN_BUFFER_INFO info;
    if (!GetConsoleScreenBufferInfo(m_out, &info))
    {
        return;
    }

    const DWORD cells = static_cast<DWORD>(info.dwSize.X) * static_cast<DWORD>(info.dwSize.Y);
    const COORD origin = { 0, 0 };
    DWORD written = 0;

    FillConsoleOutputCharacterW(m_out, L' ', cells, origin, &written);
    FillConsoleOutputAttribute(m_out, toAttribute(TextColor::Gray), cells, origin, &written);
    SetConsoleCursorPosition(m_out, origin);

    invalidateMap();   // екран порожній — карту треба малювати заново
}

// =============================================================================
//  Низькорівневий вивід
// =============================================================================

void Renderer::moveCursor(int x, int y) const
{
    COORD position;
    position.X = static_cast<SHORT>(x);
    position.Y = static_cast<SHORT>(y);
    SetConsoleCursorPosition(m_out, position);
}

void Renderer::writeText(int x, int y, const std::wstring& text, TextColor color) const
{
    if (text.empty())
    {
        return;
    }
    moveCursor(x, y);
    SetConsoleTextAttribute(m_out, toAttribute(color));
    DWORD written = 0;
    WriteConsoleW(m_out, text.c_str(), static_cast<DWORD>(text.size()), &written, nullptr);
}

// Пише рядок рівно у width символів (обрізає або доповнює пробілами): так
// старий текст у цьому місці гарантовано затирається без очищення екрана.
void Renderer::writePadded(int x, int y, const std::wstring& text, int width, TextColor color) const
{
    std::wstring line = text.substr(0, static_cast<std::size_t>(std::max(0, width)));
    if (static_cast<int>(line.size()) < width)
    {
        line.append(static_cast<std::size_t>(width) - line.size(), L' ');
    }
    writeText(x, y, line, color);
}

// «Піксель»: символ ASCII 219 ('\xDB'). Тут навмисно використовується ANSI-версія
// WriteConsoleA, яка інтерпретує байт за кодовою сторінкою консолі (437 → █).
void Renderer::writeBlocks(int x, int y, int count, TextColor color) const
{
    if (count <= 0)
    {
        return;
    }
    moveCursor(x, y);
    SetConsoleTextAttribute(m_out, toAttribute(color));
    const std::string blocks(static_cast<std::size_t>(count), '\xDB');
    DWORD written = 0;
    WriteConsoleA(m_out, blocks.c_str(), static_cast<DWORD>(blocks.size()), &written, nullptr);
}

// Рядок «підпис + кольорова смужка»; решта рядка до краю панелі затирається.
void Renderer::drawBarRow(int y, const std::wstring& label, int value, int maxValue, TextColor fill) const
{
    writePadded(PANEL_X, y, label, BAR_LABEL_WIDTH, TextColor::White);

    int filled = 0;
    if (maxValue > 0 && value > 0)
    {
        // Округлення вгору: поки герой живий, на смужці лишається хоча б один блок.
        filled = std::min(BAR_WIDTH, (value * BAR_WIDTH + maxValue - 1) / maxValue);
    }

    const int barX = PANEL_X + BAR_LABEL_WIDTH;
    writeBlocks(barX, y, filled, fill);
    writeBlocks(barX + filled, y, BAR_WIDTH - filled, TextColor::DarkGray);
    writePadded(barX + BAR_WIDTH, y, L"", PANEL_WIDTH - BAR_LABEL_WIDTH - BAR_WIDTH, TextColor::Gray);
}

// Переносить текст за словами; початкові пробіли (відступ) зберігає на кожному рядку.
std::vector<std::wstring> Renderer::wrapText(const std::wstring& text, int width)
{
    std::vector<std::wstring> lines;

    const std::size_t firstChar = text.find_first_not_of(L' ');
    if (firstChar == std::wstring::npos)
    {
        lines.push_back(L"");    // порожній рядок — порожній рядок на екрані
        return lines;
    }

    const std::size_t indentLength = std::min(firstChar, static_cast<std::size_t>(std::max(0, width - 1)));
    const std::wstring indent(indentLength, L' ');
    const std::size_t available = static_cast<std::size_t>(width) - indentLength;

    std::wistringstream words(text.substr(firstChar));
    std::wstring word;
    std::wstring current;

    while (words >> word)
    {
        // Надто довге слово розбиваємо жорстко.
        while (word.size() > available)
        {
            if (!current.empty())
            {
                lines.push_back(indent + current);
                current.clear();
            }
            lines.push_back(indent + word.substr(0, available));
            word.erase(0, available);
        }

        if (current.empty())
        {
            current = word;
        }
        else if (current.size() + 1 + word.size() <= available)
        {
            current.push_back(L' ');
            current += word;
        }
        else
        {
            lines.push_back(indent + current);
            current = word;
        }
    }

    if (!current.empty())
    {
        lines.push_back(indent + current);
    }
    return lines;
}

TextColor Renderer::cellColor(CellType type)
{
    switch (type)
    {
    case CellType::Wall:   return COLOR_WALL;
    case CellType::Wood:   return COLOR_WOOD;
    case CellType::Ore:    return COLOR_ORE;
    case CellType::Tavern: return COLOR_TAVERN;
    case CellType::Npc:    return COLOR_NPC;
    case CellType::Boss:   return COLOR_BOSS;
    case CellType::Empty:  break;
    }
    return COLOR_EMPTY;
}

// =============================================================================
//  Права панель: карта
// =============================================================================

void Renderer::drawLayout()
{
    writeText(MAP_ORIGIN_X, 0, L"КАРТА", TextColor::Yellow);

    // Легенда: два стовпці по чотири рядки.
    for (int i = 0; i < 8; ++i)
    {
        const int x = MAP_ORIGIN_X + (i % 2) * LEGEND_COLUMN_WIDTH;
        const int y = LEGEND_Y + i / 2;
        writeBlocks(x, y, MAP_CELL_CHARS, LEGEND[i].color);
        writeText(x + MAP_CELL_CHARS + 1, y, LEGEND[i].label, TextColor::Gray);
    }
}

void Renderer::drawMap(const World& world, const Player& player)
{
    const Room& room = world.getCurrentRoom(player);

    writePadded(MAP_ORIGIN_X + 6, 0,
                L"- квадрат [" + num(player.getRoomX()) + L", " + num(player.getRoomY()) + L"]",
                MAP_PIXEL_WIDTH - 6, TextColor::Yellow);

    for (int y = 0; y < ROOM_HEIGHT; ++y)
    {
        // Кольори рядка, який має бути на екрані.
        std::array<unsigned char, ROOM_WIDTH> wanted;
        for (int x = 0; x < ROOM_WIDTH; ++x)
        {
            const bool isHero = (x == player.getX() && y == player.getY());
            wanted[x] = static_cast<unsigned char>(isHero ? COLOR_HERO : cellColor(room.getCell(x, y)));
        }

        // Пишемо лише відрізки, що відрізняються від показаного раніше.
        int x = 0;
        while (x < ROOM_WIDTH)
        {
            if (wanted[x] == m_mapCache[y][x])
            {
                ++x;
                continue;
            }

            const unsigned char color = wanted[x];
            int end = x + 1;
            while (end < ROOM_WIDTH && wanted[end] == color && m_mapCache[y][end] != color)
            {
                ++end;
            }

            writeBlocks(MAP_ORIGIN_X + x * MAP_CELL_CHARS, MAP_ORIGIN_Y + y,
                        (end - x) * MAP_CELL_CHARS, static_cast<TextColor>(color));
            for (int k = x; k < end; ++k)
            {
                m_mapCache[y][k] = color;
            }
            x = end;
        }
    }
}

// Схема світу 3x3: поточний квадрат — білий, село з таверною — жовте.
void Renderer::drawMinimap(const Player& player)
{
    writeText(MINIMAP_X, LEGEND_Y, L"Світ", TextColor::Yellow);

    for (int ry = 0; ry < WORLD_SIZE; ++ry)
    {
        for (int rx = 0; rx < WORLD_SIZE; ++rx)
        {
            TextColor color = TextColor::DarkGray;
            if (rx == player.getRoomX() && ry == player.getRoomY())
            {
                color = TextColor::White;
            }
            else if (rx == START_ROOM_X && ry == START_ROOM_Y)
            {
                color = TextColor::Brown;
            }
            writeBlocks(MINIMAP_X + rx * MINIMAP_CELL_STEP, LEGEND_Y + 1 + ry, MAP_CELL_CHARS, color);
        }
    }
}

// =============================================================================
//  Ліва панель
// =============================================================================

void Renderer::drawStats(const Player& player, const World& world)
{
    const int w = PANEL_WIDTH;

    // Заголовок по центру панелі.
    const std::wstring title = L"КОНСОЛЬНА RPG: ЧОТИРИ БОСИ";
    writePadded(PANEL_X, ROW_TITLE, std::wstring(centerOffset(title, w), L' ') + title, w, TextColor::Yellow);

    writePadded(PANEL_X, ROW_LOCATION,
                L"Квадрат [" + num(player.getRoomX()) + L", " + num(player.getRoomY()) +
                L"]   Позиція (" + num(player.getX()) + L", " + num(player.getY()) + L")",
                w, TextColor::Cyan);
    writePadded(PANEL_X, ROW_SEPARATOR, std::wstring(static_cast<std::size_t>(w), L'-'), w, TextColor::DarkGray);

    // HP зі смужкою: колір залежить від частки здоров'я.
    TextColor hpColor = TextColor::Green;
    if (player.getHp() * 4 <= player.getMaxHp())
    {
        hpColor = TextColor::Red;
    }
    else if (player.getHp() * 2 <= player.getMaxHp())
    {
        hpColor = TextColor::Yellow;
    }
    drawBarRow(ROW_HP, L"HP: " + num(player.getHp()) + L"/" + num(player.getMaxHp()),
               player.getHp(), player.getMaxHp(), hpColor);

    writePadded(PANEL_X, ROW_ATTACK,
                L"Атака: " + num(player.getAttackPower()) + L"  (" + player.getSwordName() + L")",
                w, TextColor::White);
    writePadded(PANEL_X, ROW_DEFENSE,
                L"Захист: " + num(player.getDefense()) + L"  (" + player.getArmorName() + L")",
                w, TextColor::White);
    writePadded(PANEL_X, ROW_GOLD, L"Золото: " + num(player.getGold()), w, TextColor::Yellow);

    // Два ресурси в різних кольорах на одному рядку.
    const int resourceColumn = w / 2;
    writePadded(PANEL_X, ROW_RESOURCES, L"Дерево: " + num(player.getWood()), resourceColumn, COLOR_WOOD);
    writePadded(PANEL_X + resourceColumn, ROW_RESOURCES, L"Руда: " + num(player.getOre()),
                w - resourceColumn, COLOR_ORE);

    writePadded(PANEL_X, ROW_BOSS_HEADER - 1, L"", w, TextColor::Gray);
    writePadded(PANEL_X, ROW_BOSS_HEADER,
                L"Боси (переможено " + num(world.getDefeatedBossCount()) + L"/" + num(world.getBossCount()) + L"):",
                w, TextColor::White);

    const int statusColumn = 28;
    for (int i = 0; i < world.getBossCount() && i < BOSS_COUNT; ++i)
    {
        const Boss& boss = world.getBoss(i);
        const int y = ROW_BOSS_FIRST + i;
        writePadded(PANEL_X, y, (boss.isDefeated() ? L"[X] " : L"[ ] ") + boss.getName(),
                    statusColumn, TextColor::Gray);
        writePadded(PANEL_X + statusColumn, y,
                    boss.isDefeated() ? L"ПЕРЕМОЖЕНИЙ" : L"живий",
                    w - statusColumn, boss.isDefeated() ? TextColor::Green : TextColor::Red);
    }
    writePadded(PANEL_X, ROW_BOSS_FIRST + BOSS_COUNT, L"", w, TextColor::Gray);
}

// Вікно діалогів/повідомлень/меню: рядки переносяться за словами, зайве обрізається.
void Renderer::drawDialog(const std::wstring& title, const std::vector<UiLine>& lines)
{
    std::wstring header = L"-- " + title + L" ";
    if (static_cast<int>(header.size()) < PANEL_WIDTH)
    {
        header.append(static_cast<std::size_t>(PANEL_WIDTH) - header.size(), L'-');
    }
    writePadded(PANEL_X, ROW_DIALOG_HEADER, header, PANEL_WIDTH, TextColor::DarkGray);

    int row = 0;
    for (const UiLine& line : lines)
    {
        if (row >= DIALOG_ROWS)
        {
            break;
        }

        if (line.barMax > 0)
        {
            drawBarRow(ROW_DIALOG_FIRST + row, line.text, line.barValue, line.barMax, line.barColor);
            ++row;
            continue;
        }

        for (const std::wstring& part : wrapText(line.text, PANEL_WIDTH))
        {
            if (row >= DIALOG_ROWS)
            {
                break;
            }
            writePadded(PANEL_X, ROW_DIALOG_FIRST + row, part, PANEL_WIDTH, line.color);
            ++row;
        }
    }

    // Порожні рядки затирають залишки попереднього вмісту.
    for (; row < DIALOG_ROWS; ++row)
    {
        writePadded(PANEL_X, ROW_DIALOG_FIRST + row, L"", PANEL_WIDTH, TextColor::Gray);
    }
}

void Renderer::drawControls(const std::vector<std::wstring>& lines)
{
    for (int i = 0; i < CONTROLS_ROWS; ++i)
    {
        const std::wstring text = (i < static_cast<int>(lines.size())) ? lines[static_cast<std::size_t>(i)] : L"";
        writePadded(PANEL_X, ROW_CONTROLS_FIRST + i, text, PANEL_WIDTH, TextColor::DarkCyan);
    }
}

// =============================================================================
//  Фінальні екрани
// =============================================================================

void Renderer::drawEndScreen(const std::wstring& title, TextColor titleColor,
                             const std::vector<UiLine>& lines)
{
    clearScreen();

    const int left = (CONSOLE_WIDTH - END_BANNER_WIDTH) / 2;
    int y = END_BANNER_TOP;

    writeBlocks(left, y, END_BANNER_WIDTH, titleColor);
    y += 2;
    writeText(left + centerOffset(title, END_BANNER_WIDTH), y, title, titleColor);
    y += 2;

    for (const UiLine& line : lines)
    {
        for (const std::wstring& part : wrapText(line.text, END_BANNER_WIDTH - 4))
        {
            if (y < CONSOLE_HEIGHT - 3)
            {
                writeText(left + centerOffset(part, END_BANNER_WIDTH), y, part, line.color);
                ++y;
            }
        }
    }

    writeBlocks(left, std::min(y + 1, CONSOLE_HEIGHT - 2), END_BANNER_WIDTH, titleColor);
}
