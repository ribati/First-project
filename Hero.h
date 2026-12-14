#ifndef ARENA_HERO_H
#define ARENA_HERO_H

#include "Character.h"
#include "Attacks.h"

class Hero : public Character {

public:
    explicit Hero(const std::string& heroName);
    std::string getType() const override;
    std::string attackName(int attackId) const override;
    int chooseAttack() const override;
    int attack(int attackId) override;
    int defend(int attackId) const override;
};

#endif
