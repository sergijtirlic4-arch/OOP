#pragma once

#include <string>

#include "GameTypes.h"

class Player;   // потрібен лише як тип параметра, тому достатньо попереднього оголошення

// -----------------------------------------------------------------------------
//  Boss — ворог із власною позицією, HP та атакою.
//  Займає квадрат BOSS_SIZE x BOSS_SIZE клітинок; (x, y) — лівий верхній кут.
// -----------------------------------------------------------------------------
class Boss
{
public:
    Boss(const std::wstring& name, int roomX, int roomY, int x, int y,
         int maxHp, int attack, int rewardGold);

    const std::wstring& getName() const { return m_name; }
    int getRoomX() const { return m_roomX; }
    int getRoomY() const { return m_roomY; }
    int getX() const { return m_x; }
    int getY() const { return m_y; }
    int getHp() const { return m_hp; }
    int getMaxHp() const { return m_maxHp; }
    int getAttack() const { return m_attack; }
    int getRewardGold() const { return m_rewardGold; }
    bool isDefeated() const { return m_defeated; }

    bool isInRoom(int roomX, int roomY) const;
    bool occupies(int cellX, int cellY) const;     // чи займає бос цю клітинку квадрата

    int takeDamage(int damage);                    // повертає фактично завдану шкоду
    int attackPlayer(Player& player) const;        // удар у відповідь; повертає шкоду герою
    void restoreHealth();                          // бос відновлюється, якщо герой відступив

private:
    std::wstring m_name;
    int m_roomX;
    int m_roomY;
    int m_x;
    int m_y;
    int m_hp;
    int m_maxHp;
    int m_attack;
    int m_rewardGold;
    bool m_defeated;
};
