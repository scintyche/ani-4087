#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    long long intervalle = 0, borne = 0, n = 0;
    std::cin >> intervalle >> borne >> n;

    std::vector<long long> numeros(n);
    for (long long& x : numeros) std::cin >> x;

    // Trier puis retirer les doublons : l'ordre d'arrivee ne compte plus
    std::sort(numeros.begin(), numeros.end());
    numeros.erase(std::unique(numeros.begin(), numeros.end()), numeros.end());

    long long recus = numeros.size();
    long long doublons = n - recus;
    long long attendus = 0, perdus = 0, centiemes = 0;
    long long rafale = 0, silence = 0;

    if (recus > 0) {
        attendus = numeros.back() - numeros.front() + 1;
        perdus = attendus - recus;

        // Taux en centiemes de pour cent, moitie arrondie vers le haut
        centiemes = (perdus * 20000 + attendus) / (2 * attendus);

        // Plus longue suite de numeros absents
        for (long long i = 1; i < recus; ++i) {
            rafale = std::max(rafale, numeros[i] - numeros[i - 1] - 1);
        }
        silence = (rafale + 1) * intervalle;
    }

    std::cout << "RECUS " << recus << '\n'
              << "DOUBLONS " << doublons << '\n'
              << "ATTENDUS " << attendus << '\n'
              << "PERDUS " << perdus << '\n'
              << "TAUX " << centiemes / 100 << '.'
              << (centiemes % 100 < 10 ? "0" : "") << centiemes % 100 << '\n'
              << "RAFALE " << rafale << '\n'
              << "SILENCE " << silence << '\n'
              << "VERDICT " << (silence > borne ? "FIGE" : "FLUIDE") << '\n';
    return 0;
}

