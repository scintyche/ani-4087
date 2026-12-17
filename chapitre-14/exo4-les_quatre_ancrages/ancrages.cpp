#include <iostream>
#include <cstdlib>
using namespace std;

typedef long long ll;

struct Pt { ll x, z; };

// ramene un lacet entre 0 et 3 (reste positif de la division par 4)
static int lacet(ll k) {
    return (int)(((k % 4) + 4) % 4);
}

// tourne un decalage local (a, b) de k quarts de tour
static Pt tourne(ll a, ll b, int k) {
    switch (k) {
        case 0:  return { a, b };
        case 1:  return { b, -a };
        case 2:  return { -a, -b };
        default: return { -b, a };
    }
}

int main() {
    ll mx, mz, bx, bz, tx, tz, ax, az;
    cin >> mx >> mz >> bx >> bz >> tx >> tz >> ax >> az;

    int N;
    cin >> N;

    // l'avant et la droite de la tete pour un lacet de 0, 1, 2, 3
    const ll AVANT_X[4]  = {0, -1, 0, 1};
    const ll AVANT_Z[4]  = {-1, 0, 1, 0};
    const ll DROITE_X[4] = {1, 0, -1, 0};
    const ll DROITE_Z[4] = {0, -1, 0, 1};

    const char* NOMS[4] = {"MONDE", "CORPS", "MAIN", "TETE"};
    int vus[4] = {0, 0, 0, 0};

    for (int t = 1; t <= N; t++) {
        ll hx, hz, hk, px, pz, pk;
        cin >> hx >> hz >> hk >> px >> pz >> pk;

        int kt = lacet(hk); // lacet de la tete
        int km = lacet(pk); // lacet de la main

        Pt pos[4];
        // MONDE : reste en place
        pos[0] = { mx, mz };
        // CORPS : suit la position de la tete, jamais son lacet
        pos[1] = { hx + bx, hz + bz };
        // MAIN : position de la main + decalage tourne du lacet de la MAIN
        Pt dm = tourne(ax, az, km);
        pos[2] = { px + dm.x, pz + dm.z };
        // TETE : position de la tete + decalage tourne du lacet de la TETE
        Pt dt = tourne(tx, tz, kt);
        pos[3] = { hx + dt.x, hz + dt.z };

        for (int a = 0; a < 4; a++) {
            // vecteur de la tete au panneau
            ll vx = pos[a].x - hx;
            ll vz = pos[a].z - hz;
            ll F = vx * AVANT_X[kt] + vz * AVANT_Z[kt];
            ll G = vx * DROITE_X[kt] + vz * DROITE_Z[kt];

            bool vu = (F > 0) && (llabs(G) <= F);
            if (vu) vus[a]++;

            cout << t << " " << NOMS[a] << " " << pos[a].x << " " << pos[a].z
                 << " " << (vu ? "VU" : "HORS") << "\n";
        }
    }

    cout << "VU MONDE " << vus[0] << " CORPS " << vus[1]
         << " MAIN " << vus[2] << " TETE " << vus[3] << "\n";
    return 0;
}

