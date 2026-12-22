#include "Language.h"
#include "Battle.h"
#include "Dragon.h"
#include "Hero.h"
#include "Monster.h"
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
#include <memory>

namespace {
// Chaque menu indique son dernier choix valide.
int readChoice(int maximum) {
    while (true) {
        std::cout << ui::message("Votre choix : ", "Choice : ");
        std::string line;
        if (!std::getline(std::cin, line)) {
            throw std::runtime_error(ui::message("Fin de saisie", "End of input"));
        }

        std::istringstream input(line);
        int choice;
        char extra;
        // Refuser aussi les entrees partielles comme 1abc ou 2.5.
        if ((input >> choice) && !(input >> extra) && choice >= 0 && choice <= maximum) {
            return choice;
        }
        std::cout << ui::message("Choix invalide. Entrez un entier de 0 a ", "Invalid choice. Enter an integer from 0 to ") << maximum << ".\n";
    }
}

void playDuel(Character& first, Character& second) {
    // Le gagnant appartient toujours a la fonction qui a cree les combattants.
    const Character* winner = duel(first, second);
    std::cout << ui::message("\nVainqueur : ", "\nWinner : ") << winner->getName()
              << " (" << winner->getType() << ")\n";
}

void playAgainstMonster() {
    std::cout << ui::message("\n=== Adversaire ===\n", "\n=== Opponent ===\n")
              << ui::message("1) Monster ordinaire\n", "1) Standard monster\n")
              << "2) Dragon\n"
              << ui::message("0) Retour au menu\n", "0) Back to menu\n");
    const int choice = readChoice(2);
    if (choice == 0) {
        return;
    }

    // Objets locaux : destruction automatique, meme en cas de fin de saisie.
    Hero hero(ui::message("Joueur 1", "Player 1"));
    if (choice == 1) {
        Monster monster("Golem");
        playDuel(hero, monster);
    } else {
        Dragon dragon("Atlas");
        playDuel(hero, dragon);
    }
}

void playDungeon() {
    Hero hero(ui::message("Joueur 1", "Player 1"));
    std::vector<std::unique_ptr<Character>> dungeon;
    int defeated = 0;

    dungeon.reserve(3);
    dungeon.push_back(std::make_unique<Monster>(ui::message("Gobelin", "Goblin")));
    dungeon.front()->setStrength(9); // Premier adversaire plus faible.
    dungeon.push_back(std::make_unique<Monster>("Golem"));
    dungeon.push_back(std::make_unique<Dragon>("Atlas"));

    while (!dungeon.empty() && hero.isAlive()) {
        std::cout << ui::message("\n=== Donjon : salle ", "\n=== Dungeon : room ") << defeated + 1 << "/3 ===\n";
        if (duel(hero, *dungeon.front()) != &hero) {
            break;
        }

        dungeon.erase(dungeon.begin());
        ++defeated;
        hero.heal(30);
        hero.restoreMp(20);
        std::cout << ui::message("Ennemis vaincus : ", "Enemies defeated : ") << defeated << "/3 | HP "
                  << hero.getHp() << " | MP " << hero.getMp() << '\n';
    }

    if (dungeon.empty()) {
        std::cout << ui::message("VICTOIRE ! Donjon termine, 3 ennemis vaincus.\n", "VICTORY! Dungeon cleared, 3 enemies defeated.\n");
    } else {
        std::cout << ui::message("GAME OVER | Ennemis vaincus : ", "GAME OVER | Enemies defeated : ") << defeated << "/3\n";
    }
}

void playTwoHeroes() {
    Hero first(ui::message("Joueur 1", "Player 1"));
    Hero second(ui::message("Joueur 2", "Player 2"));
    playDuel(first, second);
}
}

int main(int argc = 1, char** argv = nullptr) {
    if (argc > 2 || (argc == 2 && std::string(argv[1]) != "--en")) {
        std::cerr << "Usage: Arena [--en]\n";
        return 2;
    }
    ui::english = argc == 2;
    try {
        while (true) {
            std::cout << ui::message("\n=== PROJET ARENA ===\n", "\n=== ARENA ===\n")
                      << "1) Hero vs Monster\n"
                      << "2) Hero vs Hero\n"
                      << ui::message("3) Mode Donjon\n", "3) Dungeon run\n")
                      << ui::message("0) Quitter\n", "0) Quit\n");
            switch (readChoice(3)) {
                case 1: playAgainstMonster(); break;
                case 2: playTwoHeroes(); break;
                case 3: playDungeon(); break;
                case 0:
                    std::cout << ui::message("Au revoir !\n", "Goodbye!\n");
                    return 0;
            }
        }
    } catch (const std::runtime_error& error) {
        // Hero::chooseAttack signale egalement la fin du flux par exception.
        if (std::cin.eof() && !std::cin.bad()) {
            std::cout << ui::message("\nFin de saisie. Au revoir !\n", "\nEnd of input. Goodbye!\n");
            return 0;
        }
        std::cerr << ui::message("Erreur : ", "Error : ") << error.what() << '\n';
        return 1;
    }
}

