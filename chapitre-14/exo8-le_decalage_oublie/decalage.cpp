#include <iostream>
#include <cstdlib>
#include <algorithm>
using namespace std;

typedef long long ll;

// racine carree entiere, arrondie vers le bas (sans erreur de flottant)
static ll racineEntiere(ll n) {
    ll r = 0;
    while ((r + 1) * (r + 1) <= n) {
        // on avance par pas qui grossissent pour rester rapide
        ll pas = 1;
        while ((r + 2 * pas) * (r + 2 * pas) <= n) pas *= 2;
        r += pas;
    }
    return r;
}

// distance et cote de la source vue depuis un auditeur
static void mesure(ll ax, ll az, ll sx, ll sz, ll droiteX, ll droiteZ,
                   ll& dist, const char*& cote) {
    ll vx = sx - ax;   // de l'auditeur vers la source
    ll vz = sz - az;
    dist = racineEntiere(vx * vx + vz * vz);

    ll R = vx * droiteX + vz * droiteZ;
    if (R > 0) cote = "DROITE";
    else if (R < 0) cote = "GAUCHE";
    else cote = "AXE";
}

int main() {
    ll sx, sz;
    int N;
    cin >> sx >> sz >> N;

    // la droite de la tete pour k = 0, 1, 2, 3
    const ll DROITE_X[4] = {1, 0, -1, 0};
    const ll DROITE_Z[4] = {0, -1, 0, 1};

    ll decalageX = 0, decalageZ = 0;
    ll ecartMax = 0;

    for (int t = 1; t <= N; t++) {
        ll hx, hz, k, mx, mz;
        cin >> hx >> hz >> k >> mx >> mz;

        // le deplacement s'ajoute au decalage AVANT tout autre calcul
        decalageX += mx;
        decalageZ += mz;

        k = ((k % 4) + 4) % 4; // reste positif

        // AVEC : tete + decalage ; SANS : tete seule (l'oubli)
        ll distAvec, distSans;
        const char *coteAvec, *coteSans;
        mesure(hx + decalageX, hz + decalageZ, sx, sz,
               DROITE_X[k], DROITE_Z[k], distAvec, coteAvec);
        mesure(hx, hz, sx, sz,
               DROITE_X[k], DROITE_Z[k], distSans, coteSans);

        cout << t << " AVEC " << distAvec << " " << coteAvec
             << " SANS " << distSans << " " << coteSans << "\n";

        ecartMax = max(ecartMax, llabs(distAvec - distSans));
    }

    cout << "ECART_MAX " << ecartMax << "\n";
    return 0;
}

