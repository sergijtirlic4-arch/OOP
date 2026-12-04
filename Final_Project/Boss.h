#pragma once
#include <string>
#include "Entity.h"

class Boss : public Entity {
    bool defeated;
public:
    Boss(const std::string& name_, int roomX_, int roomY_, int x_, int y_, int hp_, int atk_);

    int getHp() const;
    int getAtk() const;
    bool isDefeated() const;

    void takeDamage(int damage) override;
    void setState(int hp_, bool defeated_);
};