#include <algorithm>
#include <iostream>

// Etat d'un recepteur : dernier paquet applique
struct Recepteur {
    bool actif = false;      // a deja applique un paquet
    long long numero = 0;
    long long position = 0;
    long long bonds = 0;
    long long reculMax = 0;

    void appliquer(long long n, long long x) {
        if (actif) {
            if (n < numero) ++bonds;
            reculMax = std::max(reculMax, position - x);
        }
        actif = true;
        numero = n;
        position = x;
    }
};

int main() {
    long long total = 0;
    std::cin >> total;

    Recepteur sans, avec;
    long long plusGrand = 0, desordre = 0, jetes = 0;

    for (long long i = 1; i <= total; ++i) {
        long long n = 0, x = 0;
        std::cin >> n >> x;

        // Desordre : compare au plus grand numero deja recu
        if (i > 1 && n < plusGrand) ++desordre;
        plusGrand = std::max(plusGrand, n);

        sans.appliquer(n, x);
        std::cout << i << ' ' << n << " SANS " << sans.position << " AVEC ";

        if (avec.actif && n < avec.numero) {
            ++jetes;
            std::cout << "JETE\n";
        } else {
            avec.appliquer(n, x);
            std::cout << avec.position << '\n';
        }
    }

    std::cout << "BONDS SANS " << sans.bonds << " AVEC " << avec.bonds << '\n'
              << "RECUL_MAX SANS " << sans.reculMax
              << " AVEC " << avec.reculMax << '\n'
              << "DESORDRE " << desordre << " SUR " << total << '\n'
              << "JETES " << jetes << '\n';
    return 0;
}

