# Arena | C++17 Combat Engine and Regression Tests

Explore polymorphism, smart pointers and automated failure testing in a bilingual C++17 console game.

**Technology** · C++17   /   GCC   /   Standard library   /   PowerShell tests

An object-oriented programming project built for an INPT course. Play against a monster, share a keyboard with a second player or carry one hero through three dungeon rooms. All game state stays in memory.

## Build and play

From the repository root with GCC and a C++17 standard library, run

~~~sh
g++ -std=c++17 -Wall -Wextra -Wpedantic -Werror main.cpp Character.cpp Hero.cpp Monster.cpp Dragon.cpp Battle.cpp -o Arena
./Arena --en
~~~

On Windows use .\Arena.exe --en from PowerShell. Omit --en for French. No packages, API keys or network are required. The [original course notes](README.fr.md) document the earlier manual ownership implementation.

Select 1 for a monster, 2 for two players, 3 for the dungeon or 0 to exit. Choose Sword (free), Arrow (5 MP) or Hadoken (15 MP). Both surviving characters regain 3 MP per round. Each dungeon victory restores up to 30 HP and 20 MP. Invalid choices prompt again.

## Design and testing

Battle.cpp resolves initiative and damage through Character references. Hero, Monster and Dragon implement combat behavior. The dungeon owns its enemies through unique_ptr. A duel returns a borrowed pointer. No saved games, mobile client or online play.

Run tests/Verifier.ps1 in PowerShell with g++ on PATH. It builds temporary copies, tests both languages and instruments allocation failures and combat outcomes. Random battles can differ across runs. The scripted balance experiment uses a test-only engine and is sensitive to the standard library.

## Portfolio walkthrough

![Wide and narrow console transcripts](portfolio/cover.png)

Useful as a supporting example for C++ maintenance and regression testing. These are excerpts of recorded console output. The narrow view illustrates wrapping. No mobile port or online play.

Run Arena --en and choose 2. Use attack 3 for both players until the winner is shown.

[Review and test evidence](portfolio/audit-report.md) · [Deployment](portfolio/deployment.md) · [Architecture](portfolio/architecture/README.md) · [Video](portfolio/demo/walkthrough.mp4)

## Evidence from local testing

Compiled with GCC 14.2 and warnings as errors. PowerShell regression checks passed including four sets of 1,000 seeded runs, EOF, duels and simulated allocation failures. Three English checks also passed separately. Playwright rendered recorded stdout at 1440 × 900 and 390 × 844 and captured full HD excerpts.

[Watch the 36-second walkthrough](portfolio/demo/walkthrough.mp4) · [Read the captions](portfolio/demo/script.md)

Recover from an invalid menu choice | Check the winner after the final hit
--- | ---
![Recover from an invalid menu choice](portfolio/screenshots/02.png) | ![Check the winner after the final hit](portfolio/screenshots/05.png)

![Architecture and technology](portfolio/screenshots/07-architecture.png)
