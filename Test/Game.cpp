#include "Game.h"

#include <string>
#include <vector>

namespace
{
    // Скільки останніх рядків журналу бою показуємо у вікні діалогів.
    constexpr std::size_t BATTLE_LOG_VISIBLE = 3;

    std::wstring num(int value)
    {
        return std::to_wstring(value);
    }
}

// =============================================================================
//  Створення та головний цикл
// =============================================================================

Game::Game()
    : m_renderer()
    , m_world()
    , m_player()
    , m_input(GetStdHandle(STD_INPUT_HANDLE))
    , m_state(GameState::Exploring)
    , m_currentBoss(nullptr)
    , m_lastBossName()
    , m_messages()
    , m_battleLog()
    , m_tavernMessage()
    , m_dialogue()
    , m_dialogPage(0)
    , m_running(true)
    , m_layoutDirty(true)
    , m_exitPending(false)
{
    showWelcomeMessage();
}

void Game::run()
{
    render();
    while (m_running)
    {
        const Key key = readKey();
        if (key == Key::None)
        {
            continue;   // непотрібна клавіша: нічого не змінилося, перемальовувати не треба
        }

        handleKey(key);
        if (m_running)
        {
            render();
        }
    }
}

// =============================================================================
//  Введення
// =============================================================================

// Читаємо віртуальні коди клавіш (ReadConsoleInput), тому WASD працює і при
// українській розкладці: клавіша «ц» має той самий код, що й латинська W.
Game::Key Game::readKey() const
{
    INPUT_RECORD record;
    DWORD eventsRead = 0;

    for (;;)
    {
        if (!ReadConsoleInputW(m_input, &record, 1, &eventsRead) || eventsRead == 0)
        {
            return Key::Quit;   // консоль недоступна — безпечно завершуємо гру
        }

        if (record.EventType != KEY_EVENT || !record.Event.KeyEvent.bKeyDown)
        {
            continue;           // миша, зміна фокуса, відпускання клавіші тощо
        }

        switch (record.Event.KeyEvent.wVirtualKeyCode)
        {
        case VK_UP:     case 'W': return Key::Up;
        case VK_DOWN:   case 'S': return Key::Down;
        case VK_LEFT:   case 'A': return Key::Left;
        case VK_RIGHT:  case 'D': return Key::Right;
        case 'E':       case VK_SPACE:  return Key::Interact;
        case VK_RETURN: return Key::Confirm;
        case VK_ESCAPE: return Key::Cancel;
        case 'Q':       return Key::Quit;
        case 'R':       return Key::Restart;
        case '0':       case VK_NUMPAD0: return Key::Num0;
        case '1':       case VK_NUMPAD1: return Key::Num1;
        case '2':       case VK_NUMPAD2: return Key::Num2;
        case '3':       case VK_NUMPAD3: return Key::Num3;
        case '4':       case VK_NUMPAD4: return Key::Num4;
        default:        return Key::None;
        }
    }
}

void Game::handleKey(Key key)
{
    switch (m_state)
    {
    case GameState::Exploring:  handleExploringKey(key); break;
    case GameState::TavernMenu: handleTavernKey(key);    break;
    case GameState::NpcDialog:  handleDialogKey(key);    break;
    case GameState::BossBattle: handleBattleKey(key);    break;
    case GameState::Victory:
    case GameState::Defeat:     handleEndKey(key);       break;
    }
}

// =============================================================================
//  Режим дослідження
// =============================================================================

void Game::handleExploringKey(Key key)
{
    const bool exitWasPending = m_exitPending;
    m_exitPending = false;

    switch (key)
    {
    case Key::Up:       tryMove(0, -1); break;
    case Key::Down:     tryMove(0, 1);  break;
    case Key::Left:     tryMove(-1, 0); break;
    case Key::Right:    tryMove(1, 0);  break;
    case Key::Interact: interact();     break;

    case Key::Quit:
    case Key::Cancel:
        if (exitWasPending)
        {
            m_running = false;          // друге натискання — виходимо
        }
        else
        {
            m_exitPending = true;
            m_messages.clear();
            m_messages.push_back(UiLine(L"Натисніть Q ще раз, щоб вийти з гри. Прогрес не зберігається.",
                                        TextColor::Yellow));
        }
        break;

    default:
        break;
    }
}

void Game::tryMove(int dx, int dy)
{
    switch (m_world.movePlayer(m_player, dx, dy))
    {
    case MoveResult::BossContact:
        startBattle(m_world.findAdjacentBoss(m_player));
        return;

    case MoveResult::ChangedRoom:
        showHint(L"Ви перейшли до квадрата [" + num(m_player.getRoomX()) + L", " +
                 num(m_player.getRoomY()) + L"].", TextColor::White);
        return;

    case MoveResult::Moved:
    case MoveResult::Blocked:
        showHint();
        return;
    }
}

void Game::interact()
{
    const InteractionResult result = m_world.interact(m_player);

    switch (result.type)
    {
    case InteractionType::None:
        showHint(L"Поруч немає з чим взаємодіяти.", TextColor::Gray);
        break;

    case InteractionType::Harvested:
        if (result.harvested == CellType::Wood)
        {
            showHint(L"Зібрано дерево. Усього: " + num(m_player.getWood()) + L".", TextColor::Brown);
        }
        else
        {
            showHint(L"Зібрано руду. Усього: " + num(m_player.getOre()) + L".", TextColor::Blue);
        }
        break;

    case InteractionType::Tavern:
        enterTavern();
        break;

    case InteractionType::Npc:
        startDialogue();
        break;

    case InteractionType::Boss:
        startBattle(m_world.findAdjacentBoss(m_player));
        break;
    }
}

// Вікно повідомлень: необов'язковий рядок-подія + підказка про те, що поруч.
void Game::showHint(const std::wstring& prefix, TextColor prefixColor)
{
    m_messages.clear();
    if (!prefix.empty())
    {
        m_messages.push_back(UiLine(prefix, prefixColor));
    }

    const std::wstring hint = m_world.getNearbyHint(m_player);
    if (!hint.empty())
    {
        m_messages.push_back(UiLine(hint, TextColor::Cyan));
    }
    else if (prefix.empty())
    {
        m_messages.push_back(UiLine(
            L"Досліджуйте світ: збирайте ресурси, відвідайте таверну та знайдіть чотирьох босів у кутових квадратах.",
            TextColor::Gray));
    }
}

void Game::showWelcomeMessage()
{
    m_messages.clear();
    m_messages.push_back(UiLine(L"Ласкаво просимо до світу чотирьох босів!", TextColor::Yellow));
    m_messages.push_back(UiLine(L"Мета: перемогти всіх 4 босів. Поруч таверна та староста - підійдіть і натисніть E.",
                                TextColor::White));
}

// =============================================================================
//  Таверна
// =============================================================================

void Game::enterTavern()
{
    m_state = GameState::TavernMenu;
    setTavernMessage(L"Ласкаво просимо! Що бажаєте?", TextColor::Yellow);
}

void Game::leaveTavern()
{
    m_state = GameState::Exploring;
    showHint(L"Ви вийшли з таверни.", TextColor::Gray);
}

void Game::setTavernMessage(const std::wstring& text, TextColor color)
{
    m_tavernMessage = UiLine(text, color);
}

void Game::handleTavernKey(Key key)
{
    switch (key)
    {
    case Key::Num1: sellWood();       break;
    case Key::Num2: buySword();       break;
    case Key::Num3: buyArmor();       break;
    case Key::Num4: sleepInTavern();  break;

    case Key::Num0:
    case Key::Cancel:
    case Key::Quit:
        leaveTavern();
        break;

    default:
        break;
    }
}

void Game::sellWood()
{
    const int amount = m_player.getWood();
    if (amount == 0)
    {
        setTavernMessage(L"У вас немає дерева на продаж.", TextColor::Red);
        return;
    }

    const int earned = m_player.sellWood();
    setTavernMessage(L"Продано дерева: " + num(amount) + L". Отримано золота: " + num(earned) + L".",
                     TextColor::Green);
}

void Game::buySword()
{
    switch (m_player.buySword())
    {
    case PurchaseResult::Success:
        setTavernMessage(L"Ви придбали: " + m_player.getSwordName() + L"! Атака тепер " +
                         num(m_player.getAttackPower()) + L".", TextColor::Green);
        break;
    case PurchaseResult::MaxLevel:
        setTavernMessage(L"Ваш меч уже максимального рівня.", TextColor::Yellow);
        break;
    case PurchaseResult::NotEnoughGold:
        setTavernMessage(L"Недостатньо золота для цього меча.", TextColor::Red);
        break;
    case PurchaseResult::NotEnoughOre:
        setTavernMessage(L"Недостатньо руди для цього меча.", TextColor::Red);
        break;
    }
}

void Game::buyArmor()
{
    switch (m_player.buyArmor())
    {
    case PurchaseResult::Success:
        setTavernMessage(L"Ви придбали: " + m_player.getArmorName() + L"! Захист " +
                         num(m_player.getDefense()) + L", макс. HP " + num(m_player.getMaxHp()) + L".",
                         TextColor::Green);
        break;
    case PurchaseResult::MaxLevel:
        setTavernMessage(L"Ваша броня вже максимального рівня.", TextColor::Yellow);
        break;
    case PurchaseResult::NotEnoughGold:
        setTavernMessage(L"Недостатньо золота для цієї броні.", TextColor::Red);
        break;
    case PurchaseResult::NotEnoughOre:
        setTavernMessage(L"Недостатньо руди для цієї броні.", TextColor::Red);
        break;
    }
}

void Game::sleepInTavern()
{
    if (!m_player.sleep())
    {
        setTavernMessage(L"Недостатньо золота: сон коштує " + num(Config::SLEEP_PRICE) + L".", TextColor::Red);
        return;
    }

    // Поки герой спав, ліс і копальні відросли.
    m_world.respawnResources(m_player);
    setTavernMessage(L"Ви виспалися: HP повністю відновлено, а ресурси на карті знову виросли.",
                     TextColor::Green);
}

// =============================================================================
//  Діалог з NPC
// =============================================================================

void Game::startDialogue()
{
    m_dialogue = m_world.getNpcDialogue(m_player);
    m_dialogPage = 0;

    if (m_dialogue.pages.empty())
    {
        showHint(L"Цей NPC зараз мовчить.", TextColor::Gray);
        return;
    }
    m_state = GameState::NpcDialog;
}

void Game::handleDialogKey(Key key)
{
    switch (key)
    {
    case Key::Interact:
    case Key::Confirm:
        ++m_dialogPage;
        if (m_dialogPage >= m_dialogue.pages.size())
        {
            m_state = GameState::Exploring;
            showHint(L"Розмову завершено.", TextColor::Gray);
        }
        break;

    case Key::Cancel:
    case Key::Quit:
        m_state = GameState::Exploring;
        showHint(L"Розмову завершено.", TextColor::Gray);
        break;

    default:
        break;
    }
}

// =============================================================================
//  Покроковий бій
// =============================================================================

void Game::startBattle(Boss* boss)
{
    if (boss == nullptr || boss->isDefeated())
    {
        return;
    }

    m_currentBoss = boss;
    m_battleLog.clear();
    addBattleLog(L"Бій розпочато! " + boss->getName() + L" атакує!", TextColor::Red);
    m_state = GameState::BossBattle;
}

void Game::addBattleLog(const std::wstring& text, TextColor color)
{
    m_battleLog.push_back(UiLine(text, color));
}

void Game::handleBattleKey(Key key)
{
    if (m_currentBoss == nullptr)
    {
        m_state = GameState::Exploring;   // захист від некоректного стану
        return;
    }

    switch (key)
    {
    case Key::Num1: playerAttack(false); break;
    case Key::Num2: playerHeal();        break;
    case Key::Num3: playerAttack(true);  break;
    case Key::Num4: retreat();           break;
    default:        break;
    }
}

// Хід героя: звичайна або сильна атака. Якщо руди не вистачає, хід не втрачається.
void Game::playerAttack(bool heavy)
{
    int damage = m_player.getAttackPower();

    if (heavy)
    {
        if (!m_player.spendOre(Config::HEAVY_STRIKE_ORE_COST))
        {
            addBattleLog(L"Недостатньо руди для сильного удару!", TextColor::Yellow);
            return;
        }
        damage *= Config::HEAVY_STRIKE_MULTIPLIER;
    }

    const int dealt = m_currentBoss->takeDamage(damage);
    addBattleLog((heavy ? L"Сильний удар! Шкода: " : L"Ви завдали шкоди: ") + num(dealt), TextColor::Green);

    if (m_currentBoss->isDefeated())
    {
        onBossDefeated();
    }
    else
    {
        bossTurn();
    }
}

void Game::playerHeal()
{
    if (m_player.getHp() >= m_player.getMaxHp())
    {
        addBattleLog(L"Ваше HP вже повне!", TextColor::Yellow);
        return;
    }
    if (m_player.getWood() < Config::HEAL_WOOD_COST)
    {
        addBattleLog(L"Для лікування потрібно дерева: " + num(Config::HEAL_WOOD_COST), TextColor::Yellow);
        return;
    }

    const int healed = m_player.healWithWood();
    addBattleLog(L"Ви відновили HP: " + num(healed), TextColor::Cyan);
    bossTurn();
}

void Game::retreat()
{
    const std::wstring name = m_currentBoss->getName();
    m_currentBoss->restoreHealth();   // бос відновлюється, щоб відступ не був способом «розбити» бій на частини
    m_currentBoss = nullptr;
    m_state = GameState::Exploring;
    showHint(L"Ви відступили. " + name + L" відновив сили.", TextColor::Yellow);
}

// Удар боса у відповідь з урахуванням захисту героя.
void Game::bossTurn()
{
    const int damage = m_currentBoss->attackPlayer(m_player);
    addBattleLog(m_currentBoss->getName() + L" завдає вам шкоди: " + num(damage), TextColor::Red);

    if (!m_player.isAlive())
    {
        onPlayerDefeated();
    }
}

void Game::onBossDefeated()
{
    const std::wstring name = m_currentBoss->getName();
    const int reward = m_currentBoss->getRewardGold();

    m_player.addGold(reward);
    m_world.removeBoss(*m_currentBoss);   // бос зникає з карти
    m_currentBoss = nullptr;

    if (m_world.areAllBossesDefeated())
    {
        showEndScreen(true);
        return;
    }

    m_state = GameState::Exploring;
    m_messages.clear();
    m_messages.push_back(UiLine(name + L" переможений!", TextColor::Green));
    m_messages.push_back(UiLine(L"Нагорода: +" + num(reward) + L" золота.", TextColor::Yellow));
    m_messages.push_back(UiLine(L"Лишилось босів: " + num(m_world.getBossCount() - m_world.getDefeatedBossCount()) + L".",
                                TextColor::White));
}

void Game::onPlayerDefeated()
{
    m_lastBossName = m_currentBoss->getName();
    m_currentBoss->restoreHealth();
    m_currentBoss = nullptr;
    showEndScreen(false);
}

// =============================================================================
//  Фінальні екрани та перезапуск
// =============================================================================

void Game::showEndScreen(bool victory)
{
    std::vector<UiLine> lines;

    if (victory)
    {
        m_state = GameState::Victory;
        lines.push_back(UiLine(L"Ви перемогли всіх чотирьох босів і врятували край від темряви!", TextColor::White));
        lines.push_back(UiLine());
        lines.push_back(UiLine(L"Золото: " + num(m_player.getGold()) + L"  |  Атака: " + num(m_player.getAttackPower()) +
                               L"  |  Захист: " + num(m_player.getDefense()), TextColor::Yellow));
        lines.push_back(UiLine(m_player.getSwordName() + L", " + m_player.getArmorName(), TextColor::Gray));
    }
    else
    {
        m_state = GameState::Defeat;
        lines.push_back(UiLine(L"Герой загинув у битві з: " + m_lastBossName + L".", TextColor::White));
        lines.push_back(UiLine());
        lines.push_back(UiLine(L"Збирайте ресурси, куйте кращі меч і броню та повертайтеся - боси чекають.",
                               TextColor::Gray));
    }

    lines.push_back(UiLine());
    lines.push_back(UiLine(L"Enter / R - грати знову,  Q - вийти", TextColor::Cyan));

    m_renderer.drawEndScreen(victory ? L"П Е Р Е М О Г А !" : L"Г Р А   З А В Е Р Ш Е Н А",
                             victory ? TextColor::Yellow : TextColor::Red, lines);
}

void Game::handleEndKey(Key key)
{
    switch (key)
    {
    case Key::Confirm:
    case Key::Interact:
    case Key::Restart:
        restart();
        break;

    case Key::Quit:
    case Key::Cancel:
        m_running = false;
        break;

    default:
        break;
    }
}

void Game::restart()
{
    m_world = World();
    m_player = Player();

    m_state = GameState::Exploring;
    m_currentBoss = nullptr;
    m_lastBossName.clear();
    m_battleLog.clear();
    m_tavernMessage = UiLine();
    m_dialogue = Dialogue();
    m_dialogPage = 0;
    m_exitPending = false;
    m_layoutDirty = true;

    showWelcomeMessage();
}

// =============================================================================
//  Малювання
// =============================================================================

void Game::render()
{
    if (m_state == GameState::Victory || m_state == GameState::Defeat)
    {
        return;   // фінальний екран уже намальовано в showEndScreen
    }

    if (m_layoutDirty)
    {
        m_renderer.clearScreen();
        m_renderer.drawLayout();
        m_layoutDirty = false;
    }

    m_renderer.drawMap(m_world, m_player);
    m_renderer.drawMinimap(m_player);
    m_renderer.drawStats(m_player, m_world);
    renderDialogArea();
    m_renderer.drawControls(buildControls());
}

void Game::renderDialogArea()
{
    switch (m_state)
    {
    case GameState::Exploring:
        m_renderer.drawDialog(L"Повідомлення", m_messages);
        break;
    case GameState::TavernMenu:
        m_renderer.drawDialog(L"Таверна", buildTavernLines());
        break;
    case GameState::NpcDialog:
        m_renderer.drawDialog(L"Розмова", buildDialogueLines());
        break;
    case GameState::BossBattle:
        m_renderer.drawDialog(L"БІЙ", buildBattleLines());
        break;
    case GameState::Victory:
    case GameState::Defeat:
        break;
    }
}

std::vector<UiLine> Game::buildTavernLines() const
{
    using namespace Config;

    std::vector<UiLine> lines;
    lines.push_back(UiLine(L"Таверна «Дубовий келих»", TextColor::Yellow));

    lines.push_back(UiLine(L"1) Продати дерево: " + num(WOOD_SELL_PRICE) + L" зол. за шт. (у вас " +
                           num(m_player.getWood()) + L")", TextColor::White));

    if (m_player.isSwordMaxed())
    {
        lines.push_back(UiLine(L"2) Меч: досягнуто максимальний рівень", TextColor::DarkGray));
    }
    else
    {
        const bool affordable = m_player.getGold() >= m_player.getSwordGoldPrice()
                             && m_player.getOre() >= m_player.getSwordOrePrice();
        const TextColor color = affordable ? TextColor::White : TextColor::DarkGray;
        lines.push_back(UiLine(L"2) Меч: " + Player::swordName(m_player.getSwordLevel() + 1), color));
        lines.push_back(UiLine(L"   " + num(m_player.getSwordGoldPrice()) + L" зол. + руда x" +
                               num(m_player.getSwordOrePrice()) + L", атака +" + num(SWORD_ATTACK_BONUS), color));
    }

    if (m_player.isArmorMaxed())
    {
        lines.push_back(UiLine(L"3) Броня: досягнуто максимальний рівень", TextColor::DarkGray));
    }
    else
    {
        const bool affordable = m_player.getGold() >= m_player.getArmorGoldPrice()
                             && m_player.getOre() >= m_player.getArmorOrePrice();
        const TextColor color = affordable ? TextColor::White : TextColor::DarkGray;
        lines.push_back(UiLine(L"3) Броня: " + Player::armorName(m_player.getArmorLevel() + 1), color));
        lines.push_back(UiLine(L"   " + num(m_player.getArmorGoldPrice()) + L" зол. + руда x" +
                               num(m_player.getArmorOrePrice()) + L", захист +" + num(ARMOR_DEFENSE_BONUS) +
                               L", HP +" + num(ARMOR_HP_BONUS), color));
    }

    lines.push_back(UiLine(L"4) Поспати: " + num(SLEEP_PRICE) + L" зол. (HP до максимуму)",
                           m_player.getGold() >= SLEEP_PRICE ? TextColor::White : TextColor::DarkGray));
    lines.push_back(UiLine(L"0) Вийти з таверни", TextColor::Gray));

    lines.push_back(UiLine());
    lines.push_back(m_tavernMessage);
    return lines;
}

std::vector<UiLine> Game::buildDialogueLines() const
{
    std::vector<UiLine> lines;
    lines.push_back(UiLine(m_dialogue.speaker + L":", TextColor::Cyan));

    if (m_dialogPage < m_dialogue.pages.size())
    {
        lines.push_back(UiLine(m_dialogue.pages[m_dialogPage], TextColor::White));
    }

    lines.push_back(UiLine());
    lines.push_back(UiLine(L"[E / Enter] далі  (" + num(static_cast<int>(m_dialogPage) + 1) + L"/" +
                           num(static_cast<int>(m_dialogue.pages.size())) + L")", TextColor::DarkGray));
    return lines;
}

std::vector<UiLine> Game::buildBattleLines() const
{
    using namespace Config;

    std::vector<UiLine> lines;
    if (m_currentBoss == nullptr)
    {
        return lines;
    }

    const Boss& boss = *m_currentBoss;
    lines.push_back(UiLine(boss.getName() + L"  (атака " + num(boss.getAttack()) + L")", TextColor::Red));
    lines.push_back(UiLine(L"HP боса: " + num(boss.getHp()) + L"/" + num(boss.getMaxHp()), TextColor::White)
                        .withBar(boss.getHp(), boss.getMaxHp(), TextColor::Red));
    lines.push_back(UiLine(L"Ваше HP: " + num(m_player.getHp()) + L"/" + num(m_player.getMaxHp()), TextColor::White)
                        .withBar(m_player.getHp(), m_player.getMaxHp(), TextColor::Green));
    lines.push_back(UiLine());

    lines.push_back(UiLine(L"1) Атакувати (шкода " + num(m_player.getAttackPower()) + L")", TextColor::White));
    lines.push_back(UiLine(L"2) Лікування (дерево x" + num(HEAL_WOOD_COST) + L", +" + num(HEAL_AMOUNT) + L" HP)",
                           TextColor::White));
    lines.push_back(UiLine(L"3) Сильний удар (руда x" + num(HEAVY_STRIKE_ORE_COST) + L", шкода " +
                           num(m_player.getAttackPower() * HEAVY_STRIKE_MULTIPLIER) + L")", TextColor::White));
    lines.push_back(UiLine(L"4) Відступити", TextColor::Gray));

    // Останні рядки журналу бою.
    const std::size_t first = (m_battleLog.size() > BATTLE_LOG_VISIBLE) ? m_battleLog.size() - BATTLE_LOG_VISIBLE : 0;
    for (std::size_t i = first; i < m_battleLog.size(); ++i)
    {
        lines.push_back(m_battleLog[i]);
    }
    return lines;
}

std::vector<std::wstring> Game::buildControls() const
{
    switch (m_state)
    {
    case GameState::Exploring:
        return { L"Рух: WASD / стрілки      Дія: E / Пробіл",
                 L"Збір ресурсів, таверна, NPC, бій з босом",
                 L"Q - вийти (натисніть двічі)" };
    case GameState::TavernMenu:
        return { L"1-4 - вибір пункту меню",
                 L"0 / Esc - вийти з таверни" };
    case GameState::NpcDialog:
        return { L"E / Enter - далі",
                 L"Esc - закрити розмову" };
    case GameState::BossBattle:
        return { L"1-4 - вибір дії у бою",
                 L"Бос б'є у відповідь після кожної дії",
                 L"Відступ: бос відновлює здоров'я" };
    case GameState::Victory:
    case GameState::Defeat:
        break;
    }
    return {};
}
