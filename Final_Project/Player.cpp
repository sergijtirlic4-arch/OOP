#include "Player.h"

Player::Player()
    : Entity("Hero", 2, 2, 0, 0, 100, 100, 6), armor(1), wood(3), ore(2), gold(10) {
}

int Player::getDefence() const { return armor; }

int Player::getWood() const { return wood; }

int Player::getOre() const { return ore; }

int Player::getGold() const { return gold; }

void Player::addWood() { wood++; }

void Player::addOre() { ore++; }

bool Player::sellWood() {
    if (wood > 0) {
        wood--;
        gold += 5;
        return true;
    }
    return false;
}

bool Player::buySword() {
    if (gold >= 10 && ore >= 2) {
        gold -= 10;
        ore -= 2;
        atk += 4;
        return true;
    }
    return false;
}

bool Player::buyArmor() {
    if (gold >= 10 && ore >= 2) {
        gold -= 10;
        ore -= 2;
        armor += 2;
        maxHp += 15;
        hp += 15;
        return true;
    }
    return false;
}

bool Player::sleepInTavern() {
    if (gold >= 5 && hp < maxHp) {
        gold -= 5;
        hp = maxHp;
        return true;
    }
    return false;
}

void Player::takeDamage(int rawDamage) {
    int finalDamage = rawDamage - armor;
    if (finalDamage < 1) {
        finalDamage = 1;
    }
    Entity::takeDamage(finalDamage);
}

void Player::setStats(int x_, int y_, int roomX_, int roomY_, int hp_, int maxHp_, int atk_, int def_, int wood_, int ore_, int gold_) {
    x = x_;
    y = y_;
    roomX = roomX_;
    roomY = roomY_;
    maxHp = (maxHp_ > 0) ? maxHp_ : 1;
    hp = hp_;
    if (hp > maxHp) {
        hp = maxHp;
    }
    if (hp < 0) {
        hp = 0;
    }
    atk = atk_;
    armor = def_;
    wood = wood_;
    ore = ore_;
    gold = gold_;
}