#include "Player.h"

#include <algorithm>

namespace
{
    // Назви спорядження за рівнем (індекс = рівень).
    const wchar_t* const SWORD_NAMES[Config::MAX_SWORD_LEVEL + 1] =
    {
        L"Дерев'яний меч", L"Залізний меч", L"Сталевий меч", L"Меч дракона"
    };

    const wchar_t* const ARMOR_NAMES[Config::MAX_ARMOR_LEVEL + 1] =
    {
        L"Без броні", L"Шкіряна броня", L"Кольчуга", L"Латна броня"
    };

    int clampLevel(int level, int maxLevel)
    {
        return std::max(0, std::min(level, maxLevel));
    }
}

Player::Player()
    : m_x(Config::START_X)
    , m_y(Config::START_Y)
    , m_roomX(Config::START_ROOM_X)
    , m_roomY(Config::START_ROOM_Y)
    , m_facingX(0)
    , m_facingY(1)
    , m_hp(Config::PLAYER_START_HP)
    , m_maxHp(Config::PLAYER_START_HP)
    , m_baseAttack(Config::PLAYER_BASE_ATTACK)
    , m_swordLevel(0)
    , m_armorLevel(0)
    , m_gold(0)
    , m_wood(0)
    , m_ore(0)
{
}

// ----- Позиція ---------------------------------------------------------------

void Player::setPosition(int x, int y)
{
    m_x = x;
    m_y = y;
}

void Player::setRoom(int roomX, int roomY)
{
    m_roomX = roomX;
    m_roomY = roomY;
}

void Player::moveBy(int dx, int dy)
{
    m_x += dx;
    m_y += dy;
}

void Player::setFacing(int dx, int dy)
{
    if (dx == 0 && dy == 0)
    {
        return;   // нульовий напрям не змінює «погляд»
    }
    m_facingX = dx;
    m_facingY = dy;
}

// ----- Характеристики --------------------------------------------------------

int Player::getAttackPower() const
{
    return m_baseAttack + m_swordLevel * Config::SWORD_ATTACK_BONUS;
}

int Player::getDefense() const
{
    return m_armorLevel * Config::ARMOR_DEFENSE_BONUS;
}

std::wstring Player::swordName(int level)
{
    return SWORD_NAMES[clampLevel(level, Config::MAX_SWORD_LEVEL)];
}

std::wstring Player::armorName(int level)
{
    return ARMOR_NAMES[clampLevel(level, Config::MAX_ARMOR_LEVEL)];
}

std::wstring Player::getSwordName() const
{
    return swordName(m_swordLevel);
}

std::wstring Player::getArmorName() const
{
    return armorName(m_armorLevel);
}

// ----- Гаманець та ресурси ---------------------------------------------------

void Player::addGold(int amount)
{
    if (amount > 0)
    {
        m_gold += amount;
    }
}

void Player::addWood(int amount)
{
    if (amount > 0)
    {
        m_wood += amount;
    }
}

void Player::addOre(int amount)
{
    if (amount > 0)
    {
        m_ore += amount;
    }
}

bool Player::spendOre(int amount)
{
    if (amount < 0 || m_ore < amount)
    {
        return false;
    }
    m_ore -= amount;
    return true;
}

// ----- Таверна ---------------------------------------------------------------

int Player::sellWood()
{
    const int earned = m_wood * Config::WOOD_SELL_PRICE;
    m_gold += earned;
    m_wood = 0;
    return earned;
}

int Player::getSwordGoldPrice() const
{
    return isSwordMaxed() ? 0 : Config::SWORD_GOLD_BASE * (m_swordLevel + 1);
}

int Player::getSwordOrePrice() const
{
    return isSwordMaxed() ? 0 : Config::SWORD_ORE_BASE * (m_swordLevel + 1);
}

int Player::getArmorGoldPrice() const
{
    return isArmorMaxed() ? 0 : Config::ARMOR_GOLD_BASE * (m_armorLevel + 1);
}

int Player::getArmorOrePrice() const
{
    return isArmorMaxed() ? 0 : Config::ARMOR_ORE_BASE * (m_armorLevel + 1);
}

PurchaseResult Player::buySword()
{
    if (isSwordMaxed())
    {
        return PurchaseResult::MaxLevel;
    }

    const int goldPrice = getSwordGoldPrice();
    const int orePrice  = getSwordOrePrice();
    if (m_gold < goldPrice)
    {
        return PurchaseResult::NotEnoughGold;
    }
    if (m_ore < orePrice)
    {
        return PurchaseResult::NotEnoughOre;
    }

    m_gold -= goldPrice;
    m_ore  -= orePrice;
    ++m_swordLevel;
    return PurchaseResult::Success;
}

PurchaseResult Player::buyArmor()
{
    if (isArmorMaxed())
    {
        return PurchaseResult::MaxLevel;
    }

    const int goldPrice = getArmorGoldPrice();
    const int orePrice  = getArmorOrePrice();
    if (m_gold < goldPrice)
    {
        return PurchaseResult::NotEnoughGold;
    }
    if (m_ore < orePrice)
    {
        return PurchaseResult::NotEnoughOre;
    }

    m_gold -= goldPrice;
    m_ore  -= orePrice;
    ++m_armorLevel;

    // Броня збільшує і максимальне HP; нове HP одразу додається до поточного.
    m_maxHp += Config::ARMOR_HP_BONUS;
    m_hp    += Config::ARMOR_HP_BONUS;
    return PurchaseResult::Success;
}

bool Player::sleep()
{
    if (m_gold < Config::SLEEP_PRICE)
    {
        return false;
    }
    m_gold -= Config::SLEEP_PRICE;
    m_hp = m_maxHp;
    return true;
}

// ----- Бій -------------------------------------------------------------------

int Player::takeDamage(int rawDamage)
{
    const int actual = std::max(Config::MIN_DAMAGE, rawDamage - getDefense());
    m_hp = std::max(0, m_hp - actual);
    return actual;
}

int Player::heal(int amount)
{
    const int healed = std::max(0, std::min(amount, m_maxHp - m_hp));
    m_hp += healed;
    return healed;
}

int Player::healWithWood()
{
    if (m_wood < Config::HEAL_WOOD_COST || m_hp >= m_maxHp)
    {
        return 0;
    }
    m_wood -= Config::HEAL_WOOD_COST;
    return heal(Config::HEAL_AMOUNT);
}
