#pragma once
#include <string>

class Entity {
protected:
    std::string name;
    int x;
    int y;
    int roomX;
    int roomY;
    int hp;
    int maxHp;
    int atk;

public:
    Entity(const std::string& name_, int x_, int y_, int roomX_, int roomY_, int hp_, int maxHp_, int atk_);
    virtual ~Entity() = default;

    const std::string& getName() const;
    int getX() const;
    int getY() const;
    int getRoomX() const;
    int getRoomY() const;
    int getHP() const;
    int getMaxHP() const;
    int getAttack() const;
    virtual bool isAlive() const;

    void setPosition(int x_, int y_);
    void setRoom(int rx_, int ry_);
    virtual void takeDamage(int damage);
};