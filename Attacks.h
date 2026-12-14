#ifndef ARENA_ATTACKS_H
#define ARENA_ATTACKS_H

#include <stdexcept>

// Identifiants internes : le menu affiche id + 1.
constexpr int BASIC = 0;
constexpr int SPECIAL = 1;
constexpr int ULTIMATE = 2;

constexpr int BASIC_MP = 0;
constexpr int SPECIAL_MP = 5;
constexpr int ULTIMATE_MP = 15;

inline int mpCost(int attackId) {
    switch (attackId) {
        case BASIC:    return BASIC_MP;
        case SPECIAL:  return SPECIAL_MP;
        case ULTIMATE: return ULTIMATE_MP;
        default: throw std::invalid_argument("Attaque inconnue");
    }
}

#endif
