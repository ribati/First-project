#ifndef ARENA_RANDOM_H
#define ARENA_RANDOM_H

#include <random>
#include <stdexcept>

// Les deux bornes sont incluses.
inline int randomInt(int minimum, int maximum) {
    if (minimum > maximum) {
        throw std::invalid_argument("Bornes inversees");
    }

    // Le moteur conserve son etat entre deux appels.
    static std::mt19937 moteur(std::random_device{}());
    std::uniform_int_distribution<int> tirage(minimum, maximum);
    return tirage(moteur);
}

#endif
