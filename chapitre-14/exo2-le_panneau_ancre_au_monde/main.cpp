#include <iostream>
#include <cmath>
#include <cstdio>
using namespace std;

typedef long long ll;
typedef long double ld;

int main() {
    ll L, C;
    cin >> L >> C;

    ll px, pz, nx, nz, h;
    cin >> px >> pz >> nx >> nz >> h;

    int P;
    cin >> P;

    const ld PI = acosl(-1.0L);
    const ld RAD_VERS_DEG = 180.0L / PI;
    const ld DEG_VERS_RAD = PI / 180.0L;

    ld D = (ld)L / (ld)C;     // densite en pixels par degre, sans arrondi
    ld A = 20.0L / D;         // angle qui couvre exactement 20 pixels

    int lisibles = 0;
    bool retenue = false;     // y a-t-il au moins une position ni DOS ni TROP_PRES ?
    ll plusGrandCarre = 0;    // plus grande distance au carre parmi les positions retenues

    for (int i = 1; i <= P; i++) {
        ll x, z;
        cin >> x >> z;

        // vecteur du panneau au visiteur
        ll vx = x - px;
        ll vz = z - pz;

        // derriere le panneau ou dans son plan : produit scalaire negatif ou nul
        if (vx * nx + vz * nz <= 0) {
            printf("%d DOS\n", i);
            continue;
        }

        // distance au carre, comparee en entiers (500 mm pile n'est pas trop pres)
        ll carre = vx * vx + vz * vz;
        if (carre < 250000) {
            ld d = sqrtl((ld)carre);
            printf("%d %lld TROP_PRES\n", i, (ll)llroundl(d));
            continue;
        }

        ld d = sqrtl((ld)carre);

        // angle couvert (en degres) et pixels couverts
        ld a = 2.0L * atanl((ld)h / (2.0L * d)) * RAD_VERS_DEG;
        ld p = a * D;

        // le verdict se juge sur p non arrondi
        const char* verdict;
        if (p < 12.0L) verdict = "ILLISIBLE";
        else if (p < 20.0L) verdict = "PENIBLE";
        else { verdict = "LISIBLE"; lisibles++; }

        // la plus grande distance retenue, lisible ou non
        if (!retenue || carre > plusGrandCarre) plusGrandCarre = carre;
        retenue = true;

        printf("%d %lld %.1Lf %s\n", i, (ll)llroundl(d), p, verdict);
    }

    printf("LISIBLE %d SUR %d\n", lisibles, P);

    if (!retenue) {
        printf("HAUTEUR_MIN AUCUNE\n");
    } else {
        ld dmax = sqrtl((ld)plusGrandCarre);
        ld m = 2.0L * dmax * tanl(A / 2.0L * DEG_VERS_RAD);
        printf("HAUTEUR_MIN %lld\n", (ll)ceill(m));
    }
    return 0;
}

