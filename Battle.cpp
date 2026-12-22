#include "Language.h"
#include "Battle.h"
#include <algorithm>
#include <iostream>

int resolveDamage(int rawDamage, int defensePoints) {
    return std::max(1, rawDamage - defensePoints);
}

void takeTurn(Character& actor, Character& target) {
    int attackType;
    int raw;
    // Un refus ne consomme pas le tour et ne declenche aucune defense.
    do {
        attackType = actor.chooseAttack();
        raw = actor.attack(attackType);
        if (raw == -1) {
            std::cout << actor.getName()
                      << ui::message(" : MP insuffisants. Choisissez une autre attaque.\n", " : Not enough MP. Choose another attack.\n");
        }
    } while (raw == -1);

    const int defense = target.defend(attackType);
    const int damage = resolveDamage(raw, defense);
    target.takeDamage(damage);

    std::cout << actor.getName() << ui::message(" utilise ", " uses ") << actor.attackName(attackType)
              << ui::message(" contre ", " against ") << target.getName()
              << ui::message(" | Bruts ", " | Raw ") << raw << " | Defense " << defense
              << ui::message(" | Degats ", " | Damage ") << damage << ui::message(" | HP restants ", " | HP left ")
              << target.getHp() << "/" << target.getMaxHp() << '\n';
}

Character* duel(Character& a, Character& b) {
    std::cout << "\n=== Duel : " << a.getName() << " vs " << b.getName() << " ===\n";
    a.display();
    b.display();

    int round = 1;
    while (a.isAlive() && b.isAlive()) {
        std::cout << "\n--- Round " << round << " ---\n";
        // En cas d'egalite, le premier argument a la priorite.
        const bool aStarts = a.getAgility() >= b.getAgility();
        Character& first = aStarts ? a : b;
        Character& second = aStarts ? b : a;

        takeTurn(first, second);
        if (second.isAlive()) {
            takeTurn(second, first);
        }

        // Aucune regeneration apres le coup decisif.
        if (a.isAlive() && b.isAlive()) {
            a.restoreMp(3);
            b.restoreMp(3);
        }
        ++round;
    }
    return a.isAlive() ? &a : &b;
}
