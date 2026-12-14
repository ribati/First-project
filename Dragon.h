#ifndef ARENA_DRAGON_H
#define ARENA_DRAGON_H

#include "Monster.h"

class Dragon : public Monster {
public:
    explicit Dragon(const std::string& name);

    // attackName reste heritee de Monster.
    std::string getType() const override;
    int chooseAttack() const override;
    int attack(int attackId) override;
    int defend(int attackId) const override;
};

#endif
