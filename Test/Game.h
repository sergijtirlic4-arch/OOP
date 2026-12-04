#pragma once

#include <cstddef>
#include <string>
#include <vector>

#include "GameTypes.h"
#include "Player.h"
#include "Renderer.h"
#include "World.h"

// -----------------------------------------------------------------------------
//  Game — об'єднує світ, героя та рендер. Керує головним циклом, введенням
//  клавіш і станами гри: дослідження карти, меню таверни, діалог з NPC,
//  покроковий бій з босом, екрани перемоги та поразки.
//  Гра покрокова, тому цикл блокується на читанні клавіші (без «гарячого» циклу).
// -----------------------------------------------------------------------------
class Game
{
public:
    Game();

    void run();   // головний цикл: читання клавіші -> обробка -> перемальовування

private:
    // Логічні клавіші (не залежать від розкладки клавіатури: читаємо віртуальні коди).
    enum class Key
    {
        None, Up, Down, Left, Right,
        Interact, Confirm, Cancel, Quit, Restart,
        Num0, Num1, Num2, Num3, Num4
    };

    // ----- Введення -----
    Key readKey() const;
    void handleKey(Key key);

    // ----- Обробники станів -----
    void handleExploringKey(Key key);
    void handleTavernKey(Key key);
    void handleDialogKey(Key key);
    void handleBattleKey(Key key);
    void handleEndKey(Key key);

    // ----- Дослідження -----
    void tryMove(int dx, int dy);
    void interact();
    void showHint(const std::wstring& prefix = L"", TextColor prefixColor = TextColor::White);
    void showWelcomeMessage();

    // ----- Таверна -----
    void enterTavern();
    void leaveTavern();
    void sellWood();
    void buySword();
    void buyArmor();
    void sleepInTavern();
    void setTavernMessage(const std::wstring& text, TextColor color);

    // ----- Діалог з NPC -----
    void startDialogue();

    // ----- Бій -----
    void startBattle(Boss* boss);
    void playerAttack(bool heavy);
    void playerHeal();
    void retreat();
    void bossTurn();
    void onBossDefeated();
    void onPlayerDefeated();
    void addBattleLog(const std::wstring& text, TextColor color);

    // ----- Завершення та перезапуск -----
    void showEndScreen(bool victory);
    void restart();

    // ----- Малювання -----
    void render();
    void renderDialogArea();
    std::vector<UiLine> buildTavernLines() const;
    std::vector<UiLine> buildDialogueLines() const;
    std::vector<UiLine> buildBattleLines() const;
    std::vector<std::wstring> buildControls() const;

    Renderer m_renderer;
    World m_world;
    Player m_player;
    HANDLE m_input;

    GameState m_state;
    Boss* m_currentBoss;                 // бос поточного бою (nullptr поза боєм)
    std::wstring m_lastBossName;         // для екрана поразки

    std::vector<UiLine> m_messages;      // вікно повідомлень у режимі дослідження
    std::vector<UiLine> m_battleLog;     // журнал бою
    UiLine m_tavernMessage;              // результат останньої дії в таверні
    Dialogue m_dialogue;
    std::size_t m_dialogPage;

    bool m_running;
    bool m_layoutDirty;                  // потрібно повністю перемалювати екран
    bool m_exitPending;                  // перше натискання Q — чекаємо підтвердження
};
