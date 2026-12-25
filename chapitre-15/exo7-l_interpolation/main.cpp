#include <algorithm>
#include <cmath>
#include <cstdio>
#include <iostream>
#include <vector>

struct Pose {
    long long t, x, l;
};

int main() {
    int n = 0;
    std::cin >> n;
    std::vector<Pose> poses(n);
    for (Pose& p : poses) std::cin >> p.t >> p.x >> p.l;

    int m = 0;
    std::cin >> m;

    double sautBrut = 0, sautLisse = 0;
    double avantBrut = 0, avantLisse = 0;
    int j = 0; // indice de la derniere pose recue

    for (int i = 0; i < m; ++i) {
        long long u = 0;
        std::cin >> u;

        // Les instants ne decroissent pas : j ne fait qu'avancer
        while (j + 1 < n && poses[j + 1].t <= u) ++j;

        const Pose& a = poses[j];
        double x = static_cast<double>(a.x);
        double l = static_cast<double>(a.l);

        // Interpolation seulement entre deux receptions
        if (u > a.t && j + 1 < n) {
            const Pose& b = poses[j + 1];
            long long duree = b.t - a.t;
            long long ecoule = u - a.t;

            x = static_cast<double>(a.x * duree + ecoule * (b.x - a.x)) / duree;

            // Chemin le plus court, calcule en entiers
            long long e = (b.l - a.l + 540) % 360 - 180;
            long long tour = 360 * duree;
            long long num = ((a.l * duree + ecoule * e) % tour + tour) % tour;
            l = static_cast<double>(num) / duree;
        }

        std::printf("%lld BRUT %lld %lld LISSE %.1f %.1f\n", u, a.x, a.l, x, l);

        if (i > 0) {
            sautBrut = std::max(sautBrut, std::fabs(a.x - avantBrut));
            sautLisse = std::max(sautLisse, std::fabs(x - avantLisse));
        }
        avantBrut = static_cast<double>(a.x);
        avantLisse = x;
    }

    std::printf("SAUT_MAX BRUT %.1f LISSE %.1f\n", sautBrut, sautLisse);
    return 0;
}

