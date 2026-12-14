#include "Dragon.h"

// Le constructeur protege de Monster transmet les statistiques a Character.
Dragon::Dragon(const std::string& name)
    : Monster(name, 150, 45, 20, 12, 8, 12) {}

std::string Dragon::getType() const {
    return "Dragon";
}

int Dragon::chooseAttack() const {
    // Meme si SPECIAL est abordable, le dragon economise ses MP.
    return canAfford(ULTIMATE) ? ULTIMATE : BASIC;
}

int Dragon::attack(int attackId) {
    // Monster gere seul le cout en MP et renvoie -1 en cas de refus.
    const int raw = Monster::attack(attackId);
    if (raw >= 0 && attackId == ULTIMATE) {
        return raw * 3 / 2;
    }
    return raw;
}

int Dragon::defend(int attackId) const {
    // Un seul tirage de defense, puis un bonus contre BASIC uniquement.
    const int defense = Monster::defend(attackId);
    return attackId == BASIC ? defense + 4 : defense;
}
