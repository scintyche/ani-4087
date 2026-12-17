#include <iostream>
#include <cmath>
#include <cstdio>
using namespace std;

typedef long double ld;

int main() {
    ld cx, cy, zp, W, H;
    ld PX, PY;
    int R;
    cin >> cx >> cy >> zp >> W >> H;
    cin >> PX >> PY;
    cin >> R;

    int touches = 0;

    for (int i = 1; i <= R; i++) {
        ld ox, oy, oz, dx, dy, dz;
        cin >> ox >> oy >> oz >> dx >> dy >> dz;

        // les trois refus, dans l'ordre, avant tout calcul
        if (oz <= zp) {            // la main est derriere le panneau ou dans son plan
            printf("%d DOS\n", i);
            continue;
        }
        if (dz == 0) {             // rayon parallele au panneau
            printf("%d PARALLELE\n", i);
            continue;
        }
        if (dz > 0) {              // le rayon s'eloigne du panneau
            printf("%d OPPOSE\n", i);
            continue;
        }

        // le rayon touche le plan z = zp (nombres a virgule, pas de division entiere)
        ld t = (zp - oz) / dz;
        ld x = ox + t * dx;
        ld y = oy + t * dy;

        // u : 0 au bord gauche, 1 au bord droit
        // v : 0 en haut, 1 en bas (y grandit vers le haut, donc on inverse)
        ld u = (x - (cx - W / 2)) / W;
        ld v = ((cy + H / 2) - y) / H;

        // bord droit et bord bas exclus
        if (u < 0 || u >= 1 || v < 0 || v >= 1) {
            printf("%d HORS\n", i);
            continue;
        }

        long long col = (long long)floorl(u * PX);
        long long lig = (long long)floorl(v * PY); // lignes comptees depuis le haut
        printf("%d PIXEL %lld %lld\n", i, col, lig);
        touches++;
    }

    printf("TOUCHES %d SUR %d\n", touches, R);
    return 0;
}

