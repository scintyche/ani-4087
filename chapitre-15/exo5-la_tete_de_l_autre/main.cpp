#include <cmath>
#include <iostream>
#include <string>

struct Vec {
    double x, y, z;
};

struct Quat {
    double x, y, z, w;
};

// Produit vectoriel p x q
Vec produit(const Vec& p, const Vec& q) {
    return {p.y * q.z - p.z * q.y,
            p.z * q.x - p.x * q.z,
            p.x * q.y - p.y * q.x};
}

// Tourne le vecteur v par le quaternion q
Vec tourner(const Quat& q, const Vec& v) {
    Vec u = {q.x, q.y, q.z};
    Vec c1 = produit(u, v);
    Vec c2 = produit(u, c1);
    return {v.x + 2 * q.w * c1.x + 2 * c2.x,
            v.y + 2 * q.w * c1.y + 2 * c2.y,
            v.z + 2 * q.w * c1.z + 2 * c2.z};
}

// Convertit en milliemes entiers
long long milli(double valeur) {
    return std::llround(valeur * 1000.0);
}

bool memes(const Vec& a, const Vec& b) {
    return milli(a.x) == milli(b.x) && milli(a.y) == milli(b.y)
        && milli(a.z) == milli(b.z);
}

void ecrire(const Vec& v) {
    std::cout << ' ' << milli(v.x) << ' ' << milli(v.y) << ' ' << milli(v.z);
}

int main() {
    std::string ordre;
    int n = 0;
    std::cin >> ordre >> n;

    const double PI = std::acos(-1.0);
    int erreurs = 0;

    for (int i = 1; i <= n; ++i) {
        int a = 0, b = 0;
        std::cin >> a >> b;

        // Moities des angles, en radians
        double ha = a * PI / 180.0 / 2.0;
        double hb = b * PI / 180.0 / 2.0;

        Quat envoye = {std::cos(ha) * std::sin(hb),
                       std::sin(ha) * std::cos(hb),
                       -std::sin(ha) * std::sin(hb),
                       std::cos(ha) * std::cos(hb)};

        // Ordre sur le reseau : x y z w
        double f[4] = {envoye.x, envoye.y, envoye.z, envoye.w};

        Quat relu = envoye;
        if (ordre == "WXYZ") {
            relu = {f[1], f[2], f[3], f[0]};
        }

        const Vec avant = {0, 0, -1};
        const Vec haut = {0, 1, 0};

        Vec avantE = tourner(envoye, avant);
        Vec hautE = tourner(envoye, haut);
        Vec avantR = tourner(relu, avant);
        Vec hautR = tourner(relu, haut);

        std::string verdict = "JUSTE";
        if (!memes(avantE, avantR)) {
            verdict = "FAUX";
        } else if (!memes(hautE, hautR)) {
            verdict = "RENVERSE";
        }
        if (verdict != "JUSTE") ++erreurs;

        std::cout << i << " ENVOYE";
        ecrire(avantE);
        ecrire(hautE);
        std::cout << '\n' << i << " RECU";
        ecrire(avantR);
        ecrire(hautR);
        std::cout << ' ' << verdict << '\n';
    }

    std::cout << "ERREURS " << erreurs << " SUR " << n << '\n';
    return 0;
}

