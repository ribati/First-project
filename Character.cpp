#include "Character.h"
#include "Attacks.h"
#include <algorithm>
#include <iostream>
#include <stdexcept>

// Fonction locale a ce fichier, partagee par toutes les validations.
namespace {
    int nonNegative(int value) {
        if (value < 0) {
            throw std::invalid_argument("Valeur negative interdite");
        }
        return value;
    }
}

Character::Character(const std::string& characterName, int initialHp, int initialMp, int str, int mag, int agi, int def)
    : name(characterName), maxHp(initialHp), maxMp(nonNegative(initialMp)),
      hp(maxHp), mp(maxMp),
      strength(nonNegative(str)), magicPower(nonNegative(mag)),
      agility(nonNegative(agi)), defenseMax(nonNegative(def)) {
    if (initialHp <= 0) {
        throw std::invalid_argument("Les HP initiaux doivent etre positifs");
    }
}

void Character::setStrength(int value) {
    strength = nonNegative(value);
}

void Character::setMagicPower(int value) {
    magicPower = nonNegative(value);
}

void Character::setAgility(int value) {
    agility = nonNegative(value);
}

void Character::setDefenseMax(int value) {
    defenseMax = nonNegative(value);
}

void Character::display() const {
    std::cout << getType() << " | HP " << hp << "/" << maxHp
              << " | MP " << mp << "/" << maxMp
              << " | STR " << strength << " | MAG " << magicPower
              << " | AGI " << agility << " | DEF " << defenseMax << '\n';
}

bool Character::isAlive() const {
    return hp > 0;
}

void Character::takeDamage(int amount) {
    hp -= std::min(nonNegative(amount), hp);
}

void Character::heal(int amount) {
    // Limiter avant l'addition evite un debordement entier.
    hp += std::min(nonNegative(amount), maxHp - hp);
}

void Character::restoreMp(int amount) {
    mp += std::min(nonNegative(amount), maxMp - mp);
}

bool Character::canAfford(int attackId) const {
    return mp >= mpCost(attackId);
}

bool Character::spendMp(int amount) {
    if (nonNegative(amount) > mp) {
        return false;
    }
    mp -= amount;
    return true;
}
