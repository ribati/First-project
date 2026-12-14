#ifndef ARENA_MONSTER_H
#define ARENA_MONSTER_H

#include "Character.h"
#include "Attacks.h"

class Monster : public Character {
protected:
    // Une classe derivee peut choisir ses propres statistiques.
    Monster(const std::string& name, int hp, int mp, int str,
            int mag, int agi, int def);

public:
    explicit Monster(const std::string& name);

    std::string getType() const override;
    std::string attackName(int attackId) const override;
    int chooseAttack() const override;
    int attack(int attackId) override;
    int defend(int attackId) const override;
};

#endif
