// NOMINMAX і WIN32_LEAN_AND_MEAN — до <windows.h>, щоб макроси min/max не ламали стандартну бібліотеку.
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>

#include <exception>
#include <iostream>

#include "Game.h"
#include "GameTypes.h"

// Старі набори заголовків можуть не мати цієї константи.
#ifndef ENABLE_QUICK_EDIT_MODE
#define ENABLE_QUICK_EDIT_MODE 0x0040
#endif
#ifndef ENABLE_EXTENDED_FLAGS
#define ENABLE_EXTENDED_FLAGS 0x0080
#endif

// Підготовка консолі: кодова сторінка, шрифт, розмір вікна, режим введення.
static void initConsole()
{
    HANDLE output = GetStdHandle(STD_OUTPUT_HANDLE);
    HANDLE input  = GetStdHandle(STD_INPUT_HANDLE);

    // Символ '\xDB' (ASCII 219, суцільний блок) коректно виводиться
    // в кодовій сторінці 437. Українські тексти виводяться окремо, через Unicode.
    SetConsoleOutputCP(437);
    SetConsoleTitleW(L"Консольна RPG: чотири боси");

#if defined(_WIN32_WINNT) && (_WIN32_WINNT >= 0x0600)
    // Шрифт TrueType: потрібен для кирилиці та рівних «пікселів».
    CONSOLE_FONT_INFOEX font = {};
    font.cbSize = sizeof(font);
    font.dwFontSize.X = 0;
    font.dwFontSize.Y = 16;
    font.FontFamily = FF_DONTCARE;
    font.FontWeight = FW_NORMAL;
    lstrcpynW(font.FaceName, L"Consolas", LF_FACESIZE);
    SetCurrentConsoleFontEx(output, FALSE, &font);
#endif

    // Розмір буфера й вікна: спочатку зменшуємо вікно, потім буфер, потім розтягуємо вікно.
    SMALL_RECT minimal = { 0, 0, 1, 1 };
    SetConsoleWindowInfo(output, TRUE, &minimal);

    COORD bufferSize;
    bufferSize.X = Config::CONSOLE_WIDTH;
    bufferSize.Y = Config::CONSOLE_HEIGHT;
    SetConsoleScreenBufferSize(output, bufferSize);

    SMALL_RECT window = { 0, 0,
                          static_cast<SHORT>(Config::CONSOLE_WIDTH - 1),
                          static_cast<SHORT>(Config::CONSOLE_HEIGHT - 1) };
    SetConsoleWindowInfo(output, TRUE, &window);

    // Вимикаємо «швидке редагування»: клік мишею не повинен «заморожувати» гру.
    DWORD mode = 0;
    if (GetConsoleMode(input, &mode))
    {
        mode &= ~static_cast<DWORD>(ENABLE_QUICK_EDIT_MODE);
        mode |= ENABLE_EXTENDED_FLAGS;
        SetConsoleMode(input, mode);
    }
}

int main()
{
    const UINT originalCodePage = GetConsoleOutputCP();
    initConsole();

    int exitCode = 0;
    try
    {
        Game game;      // деструктор Renderer відновить курсор і кольори
        game.run();
    }
    catch (const std::exception& error)
    {
        std::cerr << "Fatal error: " << error.what() << std::endl;
        exitCode = 1;
    }

    SetConsoleOutputCP(originalCodePage);
    return exitCode;
}
