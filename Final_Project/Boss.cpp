#include "Boss.h"

Boss::Boss(const std::string& name_, int roomX_, int roomY_, int x_, int y_, int hp_, int atk_)
    : Entity(name_, x_, y_, roomX_, roomY_, hp_, hp_, atk_), defeated(false) {
}

int Boss::getHp() const { return hp; }

int Boss::getAtk() const { return atk; }

bool Boss::isDefeated() const { return defeated; }

void Boss::takeDamage(int damage) {
    Entity::takeDamage(damage);
    if (hp <= 0) {
        defeated = true;
    }
}

void Boss::setState(int hp_, bool defeated_) {
    hp = hp_;
    defeated = defeated_;
    if (hp <= 0) {
        hp = 0;
        defeated = true;
    }
}