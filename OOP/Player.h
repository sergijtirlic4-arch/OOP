#pragma once

#include <string>

#include "GameTypes.h"

// Результат спроби купити меч або броню.
enum class PurchaseResult
{
    Success,
    MaxLevel,
    NotEnoughGold,
    NotEnoughOre
};

// -----------------------------------------------------------------------------
//  Player — стан героя: позиція на карті, характеристики, спорядження, ресурси.
//  Клас нічого не знає про карту: перевірку прохідності виконує World.
// -----------------------------------------------------------------------------
class Player
{
public:
    Player();

    // ----- Позиція -----
    int getX() const { return m_x; }
    int getY() const { return m_y; }
    int getRoomX() const { return m_roomX; }
    int getRoomY() const { return m_roomY; }
    int getFacingX() const { return m_facingX; }   // напрям останнього руху
    int getFacingY() const { return m_facingY; }

    void setPosition(int x, int y);
    void setRoom(int roomX, int roomY);
    void moveBy(int dx, int dy);                   // зсув на клітинку (без перевірок)
    void setFacing(int dx, int dy);

    // ----- Характеристики -----
    int getHp() const { return m_hp; }
    int getMaxHp() const { return m_maxHp; }
    bool isAlive() const { return m_hp > 0; }
    int getBaseAttack() const { return m_baseAttack; }
    int getAttackPower() const;                    // базова атака + бонус меча
    int getDefense() const;                        // захист від броні
    int getSwordLevel() const { return m_swordLevel; }
    int getArmorLevel() const { return m_armorLevel; }
    std::wstring getSwordName() const;
    std::wstring getArmorName() const;
    static std::wstring swordName(int level);
    static std::wstring armorName(int level);

    // ----- Гаманець та ресурси -----
    int getGold() const { return m_gold; }
    int getWood() const { return m_wood; }
    int getOre() const { return m_ore; }
    void addGold(int amount);
    void addWood(int amount = 1);
    void addOre(int amount = 1);
    bool spendOre(int amount);

    // ----- Таверна -----
    int sellWood();                                // продає все дерево, повертає отримане золото

    bool isSwordMaxed() const { return m_swordLevel >= Config::MAX_SWORD_LEVEL; }
    bool isArmorMaxed() const { return m_armorLevel >= Config::MAX_ARMOR_LEVEL; }
    int getSwordGoldPrice() const;                 // ціна наступного рівня (0, якщо максимум)
    int getSwordOrePrice() const;
    int getArmorGoldPrice() const;
    int getArmorOrePrice() const;
    PurchaseResult buySword();
    PurchaseResult buyArmor();
    bool sleep();                                  // платний сон: HP до максимуму

    // ----- Бій -----
    int takeDamage(int rawDamage);                 // зменшує шкоду на захист, повертає фактичну
    int heal(int amount);                          // повертає, скільки HP реально відновлено
    int healWithWood();                            // лікування за дерево; 0, якщо неможливо

private:
    int m_x;
    int m_y;
    int m_roomX;
    int m_roomY;
    int m_facingX;
    int m_facingY;

    int m_hp;
    int m_maxHp;
    int m_baseAttack;
    int m_swordLevel;
    int m_armorLevel;

    int m_gold;
    int m_wood;
    int m_ore;
};
