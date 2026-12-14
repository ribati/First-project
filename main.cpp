#include "Battle.h"
#include "Dragon.h"
#include "Hero.h"
#include "Monster.h"
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {
// Chaque menu indique son dernier choix valide.
int readChoice(int maximum) {
    while (true) {
        std::cout << "Votre choix : ";
        std::string line;
        if (!std::getline(std::cin, line)) {
            throw std::runtime_error("Fin de saisie");
        }

        std::istringstream input(line);
        int choice;
        char extra;
        // Refuser aussi les entrees partielles comme 1abc ou 2.5.
        if ((input >> choice) && !(input >> extra) && choice >= 0 && choice <= maximum) {
            return choice;
        }
        std::cout << "Choix invalide. Entrez un entier de 0 a " << maximum << ".\n";
    }
}

void playDuel(Character& first, Character& second) {
    // Le gagnant appartient toujours a la fonction qui a cree les combattants.
    const Character* winner = duel(first, second);
    std::cout << "\nVainqueur : " << winner->getName()
              << " (" << winner->getType() << ")\n";
}

void playAgainstMonster() {
    std::cout << "\n=== Adversaire ===\n"
              << "1) Monster ordinaire\n"
              << "2) Dragon\n"
              << "0) Retour au menu\n";
    const int choice = readChoice(2);
    if (choice == 0) {
        return;
    }

    // Objets locaux : destruction automatique, meme en cas de fin de saisie.
    Hero hero("Joueur 1");
    if (choice == 1) {
        Monster monster("Golem");
        playDuel(hero, monster);
    } else {
        Dragon dragon("Atlas");
        playDuel(hero, dragon);
    }
}

// Le vecteur possede les ennemis encore en jeu.
void clearDungeon(std::vector<Character*>& dungeon) {
    for (Character* enemy : dungeon) {
        delete enemy;
    }
    dungeon.clear();
}

void playDungeon() {
    Hero hero("Joueur 1");
    std::vector<Character*> dungeon;
    int defeated = 0;

    // Reserver avant les new evite une reallocation lors des trois insertions.
    dungeon.reserve(3);
    try {
        dungeon.push_back(new Monster("Gobelin"));
        dungeon.front()->setStrength(9); // Premier adversaire plus faible.
        dungeon.push_back(new Monster("Golem"));
        dungeon.push_back(new Dragon("Atlas"));

        while (!dungeon.empty() && hero.isAlive()) {
            std::cout << "\n=== Donjon : salle " << defeated + 1 << "/3 ===\n";
            if (duel(hero, *dungeon.front()) != &hero) {
                break;
            }

            // erase retire le pointeur, seul delete detruit l'objet.
            delete dungeon.front();
            dungeon.erase(dungeon.begin());
            ++defeated;
            hero.heal(30);
            hero.restoreMp(20);
            std::cout << "Ennemis vaincus : " << defeated << "/3 | HP "
                      << hero.getHp() << " | MP " << hero.getMp() << '\n';
        }

        if (dungeon.empty()) {
            std::cout << "VICTOIRE ! Donjon termine, 3 ennemis vaincus.\n";
        } else {
            std::cout << "GAME OVER | Ennemis vaincus : " << defeated << "/3\n";
        }
    } catch (...) {
        // Couvre aussi une construction interrompue ou la fin de saisie.
        clearDungeon(dungeon);
        throw;
    }
    clearDungeon(dungeon);
}

void playTwoHeroes() {
    Hero first("Joueur 1");
    Hero second("Joueur 2");
    playDuel(first, second);
}
}

int main() {
    try {
        while (true) {
            std::cout << "\n=== PROJET ARENA ===\n"
                      << "1) Hero vs Monster\n"
                      << "2) Hero vs Hero\n"
                      << "3) Mode Donjon\n"
                      << "0) Quitter\n";
            switch (readChoice(3)) {
                case 1: playAgainstMonster(); break;
                case 2: playTwoHeroes(); break;
                case 3: playDungeon(); break;
                case 0:
                    std::cout << "Au revoir !\n";
                    return 0;
            }
        }
    } catch (const std::runtime_error& error) {
        // Hero::chooseAttack signale egalement la fin du flux par exception.
        if (std::cin.eof() && !std::cin.bad()) {
            std::cout << "\nFin de saisie. Au revoir !\n";
            return 0;
        }
        std::cerr << "Erreur : " << error.what() << '\n';
        return 1;
    }
}

