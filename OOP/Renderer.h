#pragma once

// NOMINMAX і WIN32_LEAN_AND_MEAN — до <windows.h>, щоб макроси min/max не ламали <algorithm>.
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>

#include <array>
#include <string>
#include <vector>

#include "GameTypes.h"

class Player;   // Renderer лише читає ці класи, тому повні визначення потрібні тільки в .cpp
class World;

// Кольори консолі. Значення збігаються з атрибутами WinAPI (0..15),
// тому перетворення на атрибут — звичайний static_cast.
enum class TextColor : unsigned char
{
    Black = 0, DarkBlue, DarkGreen, DarkCyan, DarkRed, DarkMagenta, Brown, Gray,
    DarkGray, Blue, Green, Cyan, Red, Magenta, Yellow, White
};

// Один рядок тексту у вікні діалогів. За потреби після тексту малюється смужка
// (наприклад, HP): задається методом withBar().
struct UiLine
{
    std::wstring text;
    TextColor color;
    int barValue;
    int barMax;
    TextColor barColor;

    UiLine(const std::wstring& t = L"", TextColor c = TextColor::Gray)
        : text(t), color(c), barValue(0), barMax(0), barColor(TextColor::Green)
    {
    }

    UiLine& withBar(int value, int maxValue, TextColor fill)
    {
        barValue = value;
        barMax = maxValue;
        barColor = fill;
        return *this;
    }
};

// -----------------------------------------------------------------------------
//  Renderer — увесь вивід у консоль (WinAPI).
//  * Позиціонування: SetConsoleCursorPosition, кольори: SetConsoleTextAttribute.
//  * «Піксельна» карта малюється символом ASCII 219 ('\xDB'); для цього main
//    переводить консоль на кодову сторінку 437.
//  * Карта перемальовується диференційно: пишуться лише клітинки, що змінилися,
//    тому екран не мерехтить і system("cls") на кожен крок не потрібен.
// -----------------------------------------------------------------------------
class Renderer
{
public:
    Renderer();
    ~Renderer();
    Renderer(const Renderer&) = delete;
    Renderer& operator=(const Renderer&) = delete;

    void clearScreen();                       // повне очищення (лише при зміні «екрана»)
    void drawLayout();                        // статичні елементи: легенда карти

    void drawMap(const World& world, const Player& player);
    void drawMinimap(const Player& player);
    void drawStats(const Player& player, const World& world);
    void drawDialog(const std::wstring& title, const std::vector<UiLine>& lines);
    void drawControls(const std::vector<std::wstring>& lines);
    void drawEndScreen(const std::wstring& title, TextColor titleColor,
                       const std::vector<UiLine>& lines);

private:
    // Низькорівневі операції виводу.
    void moveCursor(int x, int y) const;
    void writeText(int x, int y, const std::wstring& text, TextColor color) const;
    void writePadded(int x, int y, const std::wstring& text, int width, TextColor color) const;
    void writeBlocks(int x, int y, int count, TextColor color) const;
    void drawBarRow(int y, const std::wstring& label, int value, int maxValue, TextColor fill) const;

    void invalidateMap();                     // змусити наступний drawMap перемалювати все

    static std::vector<std::wstring> wrapText(const std::wstring& text, int width);
    static TextColor cellColor(CellType type);

    HANDLE m_out;
    WORD m_originalAttributes;
    // Колір, який зараз на екрані для кожної клітинки карти (0xFF — «невідомо»).
    std::array<std::array<unsigned char, Config::ROOM_WIDTH>, Config::ROOM_HEIGHT> m_mapCache;
};
