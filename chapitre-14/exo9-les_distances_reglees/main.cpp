#include <iostream>
#include <vector>
#include <string>
#include <cmath>
#include <algorithm>
#include <cstdio>
using namespace std;

// ramene une valeur entre 0 et 1
static double borner(double g) {
    if (g < 0.0) return 0.0;
    if (g > 1.0) return 1.0;
    return g;
}

// gain d'une source a la distance dist, selon le modele
static double gain(const string& modele, double mn, double mx, double c, double dist) {
    if (modele == "INVERSE") {
        if (dist < mn) return 1.0;
        if (dist > mx) return 0.0;
        return mn / (mn + c * (dist - mn));
    }
    if (modele == "LINEAIRE") {
        return borner(1.0 - c * (dist - mn) / (mx - mn));
    }
    if (modele == "EXPONENTIEL") {
        if (dist < mn) return 1.0;
        return borner(pow(dist / mn, -c));
    }
    return 1.0; // AUCUN
}

int main() {
    int K;
    cin >> K;

    vector<string> modele(K);
    vector<double> mn(K), mx(K), c(K);
    for (int i = 0; i < K; i++) {
        double r;
        cin >> modele[i] >> mn[i] >> mx[i] >> r;
        c[i] = r / 100.0; // pas de division entiere
    }

    int N;
    cin >> N;
    vector<double> dist(N);
    for (int j = 0; j < N; j++) cin >> dist[j];

    for (int i = 0; i < K; i++) {
        long long plusPetit = 0, plusGrand = 0;
        for (int j = 0; j < N; j++) {
            double g = gain(modele[i], mn[i], mx[i], c[i], dist[j]);
            // arrondi au millieme le plus proche, garde en entier (en milliemes)
            long long milli = llround(g * 1000.0);
            if (j == 0) { plusPetit = plusGrand = milli; }
            plusPetit = min(plusPetit, milli);
            plusGrand = max(plusGrand, milli);

            printf("%d %lld %lld.%03lld\n", i + 1, (long long)llround(dist[j]),
                   milli / 1000, milli % 1000);
        }
        long long ecart = (N == 0) ? 0 : plusGrand - plusPetit;
        printf("%d ECART %lld.%03lld\n", i + 1, ecart / 1000, ecart % 1000);
    }
    return 0;
}

