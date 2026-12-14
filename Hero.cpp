#include "Hero.h"
#include "Random.h"
#include <iostream>
#include <sstream>
#include <stdexcept>

Hero::Hero(const std::string& heroName)
    : Character(heroName, 120, 40, 15, 14, 12, 8) {}

std::string Hero::getType() const {
    return "Hero";
}

std::string Hero::attackName(int attackId) const {
    switch (attackId) {
        case BASIC:    return "Sword";
        case SPECIAL:  return "Arrow";
        case ULTIMATE: return "Hadoken";
        default: throw std::invalid_argument("Attaque inconnue");
    }
}

int Hero::chooseAttack() const {
    std::cout << getName() << " | " << getMp() << " MP disponibles\n";
    for (int id = BASIC; id <= ULTIMATE; ++id) {
        std::cout << id + 1 << ") " << attackName(id)
                  << " (" << mpCost(id) << " MP)\n";
    }

    while (true) {
        std::cout << "Choix (1-3) : ";
        std::string line;
        if (!std::getline(std::cin, line)) {
            throw std::runtime_error("Fin de saisie");
        }

        // Lire toute la ligne permet aussi de rejeter les saisies comme 2abc.
        std::istringstream input(line);
        int choice;
        char extra;
        if (!(input >> choice) || (input >> extra) || choice < 1 || choice > 3) {
            std::cout << "Choix invalide.\n";
            continue;
        }

        // Le joueur compte a partir de 1, les identifiants commencent a 0.
        const int id = choice - 1;
        if (!canAfford(id)) {
            std::cout << "MP insuffisants.\n";
            continue;
        }
        return id;
    }
}

int Hero::attack(int attackId) {
    // Le choix ne consomme rien. Seule l'execution depense les MP.
    if (!spendMp(mpCost(attackId))) {
        return -1;
    }

    switch (attackId) {
        case BASIC:    return getStrength();
        case SPECIAL:  return getStrength() + getAgility();
        case ULTIMATE: return 4 * getMagicPower();
        default: throw std::invalid_argument("Attaque inconnue");
    }
}

int Hero::defend(int attackId) const {
    // Le heros applique la meme defense aux trois attaques connues.
    if (attackId != BASIC && attackId != SPECIAL && attackId != ULTIMATE) {
        throw std::invalid_argument("Attaque inconnue");
    }
    return randomInt(0, getDefenseMax());
}
