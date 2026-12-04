#include "Boss.h"

#include <algorithm>

#include "Player.h"

Boss::Boss(const std::wstring& name, int roomX, int roomY, int x, int y,
           int maxHp, int attack, int rewardGold)
    : m_name(name)
    , m_roomX(roomX)
    , m_roomY(roomY)
    , m_x(x)
    , m_y(y)
    , m_hp(maxHp)
    , m_maxHp(maxHp)
    , m_attack(attack)
    , m_rewardGold(rewardGold)
    , m_defeated(false)
{
}

bool Boss::isInRoom(int roomX, int roomY) const
{
    return m_roomX == roomX && m_roomY == roomY;
}

bool Boss::occupies(int cellX, int cellY) const
{
    return cellX >= m_x && cellX < m_x + Config::BOSS_SIZE
        && cellY >= m_y && cellY < m_y + Config::BOSS_SIZE;
}

int Boss::takeDamage(int damage)
{
    if (m_defeated || damage <= 0)
    {
        return 0;
    }

    const int dealt = std::min(damage, m_hp);
    m_hp -= dealt;
    if (m_hp == 0)
    {
        m_defeated = true;
    }
    return dealt;
}

int Boss::attackPlayer(Player& player) const
{
    if (m_defeated)
    {
        return 0;
    }
    // Захист героя враховується всередині Player::takeDamage.
    return player.takeDamage(m_attack);
}

void Boss::restoreHealth()
{
    if (!m_defeated)
    {
        m_hp = m_maxHp;
    }
}
