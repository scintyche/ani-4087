#include <iostream>
#include <vector>
#include <string>
#include <set>
#include <cmath>
#include <cstdio>
using namespace std;

int main() {
    double hx, hy, hz, sx, sy, sz;
    string mode;
    int N;
    cin >> hx >> hy >> hz >> sx >> sy >> sz >> mode >> N;

    vector<long long> lacets(N);
    for (int i = 0; i < N; i++) cin >> lacets[i];

    // vecteur de la tete vers la source, en metres (les positions sont en cm)
    double vx = (sx - hx) / 100.0;
    double vy = (sy - hy) / 100.0;
    double vz = (sz - hz) / 100.0;
    double dist = sqrt(vx * vx + vy * vy + vz * vz); // la hauteur compte dans dist

    // plancher d'un metre : protege l'oreille
    double att = (dist > 1.0) ? 1.0 / dist : 1.0;

    const double PI = acos(-1.0);
    set<pair<long long, long long>> couples; // couples (g, d) arrondis

    for (int i = 0; i < N; i++) {
        // SUIVIE : lacet de la ligne ; FIGEE : toujours le premier lacet
        long long L = (mode == "SUIVIE") ? lacets[i] : lacets[0];

        double rad = L * PI / 180.0;

        double g, d;
        if (dist == 0.0) {
            g = d = 1.0; // source et tete au meme point
        } else {
            // c va de -1 (tout a gauche) a 1 (tout a droite)
            double c = (vx * cos(rad) - vz * sin(rad)) / dist;
            g = att * (1.0 - c) / 2.0;
            d = att * (1.0 + c) / 2.0;
        }

        const char* cote;
        if (d > 1.3 * g) cote = "DROITE";
        else if (g > 1.3 * d) cote = "GAUCHE";
        else cote = "INCERTAIN";

        // arrondi au millieme le plus proche, garde en entier
        long long gm = llround(g * 1000.0);
        long long dm = llround(d * 1000.0);
        couples.insert({gm, dm});

        // la ligne affiche toujours le lacet lu
        printf("%lld %lld.%03lld %lld.%03lld %s\n", lacets[i],
               gm / 1000, gm % 1000, dm / 1000, dm % 1000, cote);
    }

    printf("DIFFERENTES %d\n", (int)couples.size());
    return 0;
}

