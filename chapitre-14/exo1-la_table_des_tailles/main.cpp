#include <iostream>
#include <cmath>
#include <cstdio>
using namespace std;

typedef long double ld;

int main() {
    ld L, C;
    int N;
    cin >> L >> C >> N;

    const ld PI = acosl(-1.0L);
    const ld RAD_VERS_DEG = 180.0L / PI;
    const ld DEG_VERS_RAD = PI / 180.0L;

    // densite du casque en pixels par degre, sans arrondi
    ld D = L / C;

    // angle (en degres) qui couvre exactement 20 pixels
    ld A = 20.0L / D;

    int lisibles = 0;

    for (int i = 0; i < N; i++) {
        ld h, d;
        cin >> h >> d;

        // angle couvert par la lettre : atan rend des radians, on convertit en degres
        ld a = 2.0L * atanl(h / (2.0L * d)) * RAD_VERS_DEG;

        // pixels couverts
        ld p = a * D;

        // le verdict se juge sur p non arrondi
        const char* verdict;
        if (p < 12.0L) verdict = "ILLISIBLE";
        else if (p < 20.0L) verdict = "PENIBLE";
        else { verdict = "LISIBLE"; lisibles++; }

        // hauteur minimale lisible : tan attend des radians, arrondie vers le haut
        ld m = 2.0L * d * tanl(A / 2.0L * DEG_VERS_RAD);
        long long mEntier = (long long)ceill(m);

        printf("%lld %lld %.1Lf %s %lld\n", (long long)h, (long long)d, p, verdict, mEntier);
    }

    printf("LISIBLES %d SUR %d\n", lisibles, N);
    return 0;
}

