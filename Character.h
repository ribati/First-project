#ifndef ARENA_CHARACTER_H
#define ARENA_CHARACTER_H

#include <string>

class Character {
private:
    std::string name;
    // Les valeurs initiales servent aussi de plafonds.
    const int maxHp;
    const int maxMp;
    int hp;
    int mp;
    int strength;
    int magicPower;
    int agility;
    int defenseMax;

protected:
    // Seules les classes derivees construisent un personnage.
    Character(const std::string& characterName, int initialHp, int initialMp, int str, int mag, int agi, int def);

    // Une attaque trop chere laisse les MP intacts.
    bool spendMp(int amount);

public:
    virtual ~Character() = default;

    const std::string& getName() const { return name; }
    int getHp() const { return hp; }
    int getMp() const { return mp; }
    int getMaxHp() const { return maxHp; }
    int getMaxMp() const { return maxMp; }
    int getStrength() const { return strength; }
    int getMagicPower() const { return magicPower; }
    int getAgility() const { return agility; }
    int getDefenseMax() const { return defenseMax; }

    void setStrength(int value);
    void setMagicPower(int value);
    void setAgility(int value);
    void setDefenseMax(int value);

    void display() const;
    bool isAlive() const;
    bool canAfford(int attackId) const;
    void takeDamage(int amount);
    void heal(int amount);
    void restoreMp(int amount);

    // Chaque classe concrete doit fournir ces cinq comportements.
    virtual std::string getType() const = 0;
    virtual std::string attackName(int attackId) const = 0;
    virtual int chooseAttack() const = 0;
    virtual int attack(int attackId) = 0; // Degats bruts ou -1 si MP insuffisants.
    virtual int defend(int attackId) const = 0;       // Renvoie la reduction de degats.
};

#endif
