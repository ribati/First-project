#include "Monster.h"
#include "Random.h"
#include <stdexcept>
#include <vector>

// Le constructeur court reutilise le constructeur complet.
Monster::Monster(const std::string& name)
    : Monster(name, 80, 15, 12, 8, 10, 6) {}

Monster::Monster(const std::string& name, int hp, int mp, int str,
                 int mag, int agi, int def)
    : Character(name, hp, mp, str, mag, agi, def) {}

std::string Monster::getType() const {
    return "Monster";
}

std::string Monster::attackName(int attackId) const {
    switch (attackId) {
        case BASIC:    return "Claw Strike";
        case SPECIAL:  return "Shadow Strike";
        case ULTIMATE: return "Ice Blast";
        default: throw std::invalid_argument("Attaque inconnue");
    }
}

int Monster::chooseAttack() const {
    std::vector<int> choices;
    for (int id : {BASIC, SPECIAL, ULTIMATE}) {
        if (canAfford(id)) {
            choices.push_back(id);
        }
    }

    // BASIC coute 0 MP : le vecteur contient toujours au moins un choix.
    // randomInt inclut ses deux bornes.
    const int last = static_cast<int>(choices.size()) - 1;
    return choices[randomInt(0, last)];
}

int Monster::attack(int attackId) {
    // Seule l'execution consomme les MP. Un refus conserve le solde.
    if (!spendMp(mpCost(attackId))) {
        return -1;
    }

    switch (attackId) {
        case BASIC:    return getStrength();
        case SPECIAL:  return getStrength() + getAgility();
        case ULTIMATE: return 3 * getMagicPower();
        default: throw std::invalid_argument("Attaque inconnue");
    }
}

int Monster::defend(int attackId) const {
    // Un monstre ordinaire se defend de la meme facon contre les trois attaques.
    if (attackId != BASIC && attackId != SPECIAL && attackId != ULTIMATE) {
        throw std::invalid_argument("Attaque inconnue");
    }
    return randomInt(0, getDefenseMax());
}
