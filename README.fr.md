# Projet Arena

Jeu de duel en console développé en **C++17** pour le module de programmation orientée objet de l’INPT. Choisissez vos attaques, gérez vos points de magie et affrontez un autre joueur ou les trois adversaires du Donjon.

[Dépôt GitHub](https://github.com/ribati/First-project) · [Moteur de combat](Battle.cpp) · [Tests automatisés](tests/Verifier.ps1)

## Compiler et lancer

Prérequis : Git et un compilateur g++ compatible C++17. Sous Windows, ajouter le dossier bin de MinGW au PATH.

~~~sh
git clone https://github.com/ribati/First-project.git
cd First-project
g++ -std=c++17 -Wall -Wextra -Wpedantic -Werror main.cpp Character.cpp Hero.cpp Monster.cpp Dragon.cpp Battle.cpp -o Arena
~~~

Sous Windows, exécuter `.\Arena.exe` dans PowerShell. Sous Linux ou macOS, exécuter `./Arena`. La compilation a été vérifiée sous Windows avec MinGW GCC 14.2.0.

## Jouer

| Menu | Mode | Objectif |
|---|---|---|
| 1 | Hero vs Monster | Choisir Golem ou le dragon Atlas |
| 2 | Hero vs Hero | Jouer à deux au même clavier |
| 3 | Donjon | Vaincre Gobelin, Golem puis Atlas avec le même héros |
| 0 | Quitter | Fermer le jeu |

En combat, saisir **1** pour Sword (0 MP), **2** pour Arrow (5 MP) ou **3** pour Hadoken (15 MP). Le plus agile agit en premier. Si les deux combattants survivent au round, chacun récupère 3 MP. Dans le Donjon, chaque victoire rend 30 HP et 20 MP dans la limite des valeurs initiales.

## Architecture et mémoire

- [Character](Character.h) définit les statistiques et l’interface abstraite commune.
- [Hero](Hero.cpp) lit les choix au clavier. [Monster](Monster.cpp) tire une attaque abordable. [Dragon](Dragon.cpp) dérive de Monster et privilégie Ice Blast.
- [Battle](Battle.cpp) orchestre les duels via des références à Character. [main.cpp](main.cpp) gère le menu et possède les ennemis du Donjon.
- [Attacks.h](Attacks.h) centralise les coûts et [Random.h](Random.h) fournit les tirages.

Le Donjon stocke des pointeurs dans un `std::vector<Character*>`. Après une victoire, `delete` détruit l’ennemi via le destructeur virtuel, puis `erase` retire son adresse. En cas de défaite ou d’exception, `clearDungeon` libère les ennemis restants. Le pointeur renvoyé par `duel` est emprunté.

## Lancer les tests

Depuis la racine du dépôt, avec PowerShell et g++ dans le PATH :

~~~powershell
.\tests\Verifier.ps1
~~~

Le script compile le jeu, puis travaille sur des copies temporaires. Il appelle le véritable menu et le moteur de duel avec des entrées redirigées. Les graines fixes concernent uniquement les tests. Référence Windows x64, MinGW GCC 14.2.0. Une autre bibliothèque standard peut produire des tirages différents pour une même graine.

## Cas 1 • Donjon
Menu 3, puis 3 2 2 deux fois, 3 3 3 2 2 puis 1 autant que nécessaire. Le script intercale 0 après chaque choix pour quitter dès le retour au menu. En combat ce choix invalide entraîne une nouvelle saisie sans consommer de tour. Une tentative trop chère est refusée. La séquence est fixe, même si un combat dure plus longtemps.

Graine 1 → victoire 3/3. Graine 0 → défaite devant Atlas, 2/3. Dans les deux cas les trois ennemis sont détruits. Le jeu normal tire une nouvelle graine.

## Cas 2 • Non-régression et nettoyage
Graine 42, modes 1 puis 1, 1 puis 2, et 2. Répéter Sword, vérifier le vainqueur puis quitter. Le script vérifie également le refus des saisies invalides, le minimum de dégâts, le retour -1 sans débit, la fin du flux dans chaque salle et un échec simulé de chacune des trois allocations.

Audit.h suit les adresses allouées des combattants et compte destructions et libérations. Après chaque exécution, les compteurs doivent coïncider et le registre être vide. Les objets locaux ne sont pas propriétaires des ennemis. Le vecteur du Donjon en est seul responsable. Contrôle ciblé sur les allocations explicites du projet, sans analyse générale du tas.

## Équilibrage
Statistiques initiales, coûts, défense, régénération et bonus du Dragon inchangés. Seul Hadoken passe de 3 à 4 fois MAG dans Hero.cpp, soit 56 au lieu de 42 dégâts bruts dans tous les modes. Avec 40 MP et deux récupérations de 3, trois ultimes sont possibles. Trois coups suffisent contre 150 HP si la défense cumulée ne dépasse pas 18 et si le héros survit aux deux ripostes.

Victoires sur 1 000 donjons par variante, graines 0 à 999, même séquence. Coefficients de Hadoken et Ice Blast avant bonus du Dragon.

| Héros | Monstre | Victoires |
|---|---|---|
| 3 | 3 | 0 |
| 3 | 2 | 0 |
| 4 | 2 | 877 |
| 4 | 3 | 354 |

Ces résultats mesurent une stratégie précise. Pour retrouver la version initiale, remettre le coefficient 3 dans Hero.cpp et adapter le script de comparaison.

## Repères pour l’oral
- Character est abstraite par ses méthodes virtuelles pures. Elle centralise les invariants HP et MP.
- Monster filtre les attaques abordables. Dragon hérite des noms et spécialise choix, attaque et défense. override fait vérifier la signature à la compilation.
- Les références de takeTurn et duel évitent la copie et permettent la liaison dynamique. Le gagnant est un pointeur emprunté.
- Une base abstraite ne peut pas être instanciée. Même avec une base concrète, copier par valeur tronquerait la partie dérivée. Le vecteur de pointeurs préserve le type réel.
- Le destructeur virtuel permet la destruction complète via Character*. delete détruit et libère, erase retire ensuite le pointeur. clear seul ne détruit pas les objets pointés.
- Le retour -1 entraîne une nouvelle sélection avant toute défense. Une attaque valide inflige au moins un dégât.
