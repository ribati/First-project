#define main arenaMain
#include "main.cpp"
#undef main
static_assert(std::has_virtual_destructor_v<Character>);

// Le 0 qui suit chaque attaque est refuse en combat, puis quitte au menu.
std::string repeat(int n, const std::string& text) {
    std::string result;
    while (n-- > 0) result += text;
    return result;
}

std::string run(int seed, const std::string& keys, int expected, int failure = 0) {
    engine.seed(seed);
    allocated = released = destroyed = 0;
    failAt = failure;
    std::istringstream input(keys);
    std::ostringstream output;
    auto* in = std::cin.rdbuf(input.rdbuf());
    auto* out = std::cout.rdbuf(output.rdbuf());
    bool failed = false;
    try {
        const int code = arenaMain();
        assert(code == 0);
    } catch (const std::bad_alloc&) {
        failed = true;
    }
    std::cin.rdbuf(in);
    std::cout.rdbuf(out);
    assert(failed == (failure != 0));
    assert(live.empty() && allocated == expected);
    assert(released == allocated && destroyed == allocated);
    return output.str();
}

bool has(const std::string& log, const std::string& text) {
    return log.find(text) != std::string::npos;
}

int main() {
    const auto swords = repeat(50, "1\n0\n");
    const auto route = "3\n" + repeat(2, "3\n0\n2\n0\n2\n0\n") + repeat(3, "3\n0\n") + repeat(2, "2\n0\n") + swords;
    for (int k : {0, 1, 2, 3}) {
        coefficient = (k == 0 || k == 3) ? 3 : 2;
        heroFactor = k >= 2 ? 4 : 3;
        int wins = 0, firstWin = -1, firstLoss = -1;
        for (int seed = 0; seed < 1000; ++seed) {
            const auto log = run(seed, route, 3);
            assert(has(log, "Au revoir") && !has(log, "Fin de saisie"));
            if (has(log, "VICTOIRE")) {
                assert(has(log, "Ennemis vaincus : 3/3"));
                if (firstWin < 0) firstWin = seed;
                ++wins;
            } else {
                assert(has(log, "GAME OVER"));
                if (firstLoss < 0) firstLoss = seed;
            }
        }
        std::cerr << heroFactor << " vs " << coefficient << " x MAG : " << wins << "/1000, graines victoire / defaite : "
                  << firstWin << " / " << firstLoss << '\n';
        if (k == 0) assert(wins == 0);
        if (k == 3) assert(wins > 0 && wins < 1000);
    }

    // Rejouer les deux issues avec les coefficients retenus.
    for (int seed : {1, 0}) {
        const auto log = run(seed, route, 3);
        assert(has(log, seed == 1 ? "VICTOIRE" : "GAME OVER"));
        std::cout << "Graine " << seed << " : " << log.substr(log.find(seed == 1 ? "VICTOIRE" : "GAME OVER"), 39) << std::endl;
    }
    Hero hero("Essai");
    assert(hero.attack(ULTIMATE) == 56);
    assert(hero.attack(ULTIMATE) == 56);
    assert(hero.attack(ULTIMATE) == -1 && hero.getMp() == 10);
    assert(resolveDamage(2, 8) == 1);
    for (const auto& menu : {"1\n1\n", "1\n2\n", "2\n"}) {
        const auto log = run(42, std::string(menu) + swords, 0);
        assert(has(log, "Vainqueur") && has(log, "Au revoir") && !has(log, "Fin de saisie"));
    }
    assert(has(run(0, "abc\n1\n3\n0\n0\n", 0), "Choix invalide"));
    for (int room : {1, 2, 3}) {
        const auto log = run(0, "3\n" + repeat((room-1)*4, "2\n"), 3);
        assert(has(log, "salle " + std::to_string(room)) && has(log, "Fin de saisie"));
    }
    for (int i : {1, 2, 3}) run(0, "3\n", i-1, i);
    std::cout << "Duels, menus, interruptions et echecs d'allocation OK. Memoire OK.\n";
}
