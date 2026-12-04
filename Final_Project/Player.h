#pragma once
#include "Entity.h"

class Player : public Entity {
    int armor;
    int wood;
    int ore;
    int gold;
public:
    Player();

    int getDefence() const;
    int getWood() const;
    int getOre() const;
    int getGold() const;

    void addWood();
    void addOre();
    bool sellWood();
    bool buySword();
    bool buyArmor();
    bool sleepInTavern();

    void takeDamage(int rawDamage) override;
    void setStats(int x_, int y_, int roomX_, int roomY_, int hp_, int maxHp_, int atk_, int def_, int wood_, int ore_, int gold_);
};