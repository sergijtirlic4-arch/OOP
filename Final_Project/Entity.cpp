#include "Entity.h"

Entity::Entity(const std::string& name_, int x_, int y_, int roomX_, int roomY_, int hp_, int maxHp_, int atk_)
    : name(name_), x(x_), y(y_), roomX(roomX_), roomY(roomY_), hp(hp_), maxHp(maxHp_), atk(atk_) {
}

const std::string& Entity::getName() const { return name; }

int Entity::getX() const { return x; }

int Entity::getY() const { return y; }

int Entity::getRoomX() const { return roomX; }

int Entity::getRoomY() const { return roomY; }

int Entity::getHP() const { return hp; }

int Entity::getMaxHP() const { return maxHp; }

int Entity::getAttack() const { return atk; }

bool Entity::isAlive() const { return hp > 0; }

void Entity::setPosition(int x_, int y_) {
    x = x_;
    y = y_;
}

void Entity::setRoom(int rx_, int ry_) {
    roomX = rx_;
    roomY = ry_;
}

void Entity::takeDamage(int damage) {
    hp -= damage;
    if (hp < 0) {
        hp = 0;
    }
}