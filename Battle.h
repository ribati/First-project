#ifndef ARENA_BATTLE_H
#define ARENA_BATTLE_H

#include "Character.h"

int resolveDamage(int rawDamage, int defensePoints);
void takeTurn(Character& actor, Character& target);

// Le pointeur designe un des deux objets fournis. Le duel ne les possede pas.
Character* duel(Character& a, Character& b);

#endif
