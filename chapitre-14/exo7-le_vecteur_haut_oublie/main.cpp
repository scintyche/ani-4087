#include <iostream>
using namespace std;

typedef long long ll;

struct Vec { ll x, y, z; };

// produit scalaire, tout en entiers
static ll scalaire(const Vec& a, const Vec& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

// produit vectoriel a x b (l'ordre compte)
static Vec vectoriel(const Vec& a, const Vec& b) {
    return { a.y * b.z - a.z * b.y,
             a.z * b.x - a.x * b.z,
             a.x * b.y - a.y * b.x };
}

static bool estNul(const Vec& v) {
    return v.x == 0 && v.y == 0 && v.z == 0;
}

int main() {
    int N;
    cin >> N;

    int incomplets = 0;

    for (int i = 1; i <= N; i++) {
        Vec f, u, s;
        cin >> f.x >> f.y >> f.z
            >> u.x >> u.y >> u.z
            >> s.x >> s.y >> s.z;

        // la droite se deduit de l'avant puis du haut : r = f x u
        Vec r = vectoriel(f, u);

        const char* cote;
        if (estNul(r)) {
            // pas de droite : on ne peut pas distinguer gauche et droite
            cote = "SANS_DROITE";
            incomplets++;  // compte une seule fois par auditeur
        } else {
            ll R = scalaire(r, s);
            if (R > 0) cote = "DROITE";
            else if (R < 0) cote = "GAUCHE";
            else cote = "MILIEU";
        }

        const char* haut;
        if (estNul(u)) {
            haut = "INCONNU";
        } else {
            ll U = scalaire(u, s);
            if (U > 0) haut = "DESSUS";
            else if (U < 0) haut = "DESSOUS";
            else haut = "NIVEAU";
        }

        const char* avant;
        ll F = scalaire(f, s);
        if (F > 0) avant = "DEVANT";
        else if (F < 0) avant = "DERRIERE";
        else avant = "TRAVERS";

        cout << i << " " << cote << " " << haut << " " << avant << "\n";
    }

    cout << "INCOMPLETS " << incomplets << " SUR " << N << "\n";
    return 0;
}

