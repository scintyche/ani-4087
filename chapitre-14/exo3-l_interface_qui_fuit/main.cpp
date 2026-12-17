#include <cstdlib>
#include <iostream>

long long calculerPas(long long ecart) {
    long long pas = ecart / 2; // En C++, la division entière tronque vers zéro
    if (pas == 0 && ecart != 0) {
        pas = (ecart > 0) ? 1 : -1;
    }
    return pas;
}

int main() {
    long long A, T, K;
    if (!(std::cin >> A >> T >> K)) {
        return 0;
    }

    long long lacetM = 0;
    long long ecartM = A;

    long long lacetT = 0;
    long long ecartT = A;

    long long luM = -1;
    long long luT = -1;

    for (long long t = 0; t <= K; ++t) {
        if (t > 0) {
            lacetM += calculerPas(ecartM);
            ecartM = A - lacetM;

            lacetT += calculerPas(ecartT);
            ecartT = A;
        }

        if (luM == -1 && std::llabs(ecartM) <= T) {
            luM = t;
        }
        if (luT == -1 && std::llabs(ecartT) <= T) {
            luT = t;
        }

        std::cout << t << ' ' << lacetM << ' ' << ecartM << ' ' << lacetT << ' ' << ecartT << '\n';
    }

    if (luM != -1) {
        std::cout << "MONDE LU " << luM << '\n';
    } else {
        std::cout << "MONDE JAMAIS\n";
    }

    if (luT != -1) {
        std::cout << "TETE LU " << luT << '\n';
    } else {
        std::cout << "TETE JAMAIS\n";
    }

    return 0;
}
