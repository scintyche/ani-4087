#include <cstdlib>
#include <iostream>
#include <map>
#include <string>
#include <vector>

int main() {
    long long moi = 0;
    std::string mode;
    std::cin >> moi >> mode;

    long long ex = 0, ey = 0, ez = 0;
    std::cin >> ex >> ey >> ez;

    int c = 0;
    std::cin >> c;
    std::vector<std::string> couleurs(c);
    for (std::string& nom : couleurs) std::cin >> nom;

    int n = 0;
    std::cin >> n;

    // Vu de dessus (x, z), pour k = 0, 1, 2, 3
    const int avantX[4] = {0, -1, 0, 1};
    const int avantZ[4] = {-1, 0, 1, 0};
    const int droiteX[4] = {1, 0, -1, 0};
    const int droiteZ[4] = {0, -1, 0, 1};

    std::map<long long, int> rangs; // identifiant -> rang de couleur
    long long dessines = 0;
    bool uni = false;

    for (int i = 0; i < n; ++i) {
        long long id, hx, hy, hz, k;
        std::cin >> id >> hx >> hy >> hz >> k;

        if (mode == "FILTRE" && id == moi) {
            std::cout << id << " SOI IGNORE\n";
            continue;
        }

        // Nouveau rang seulement a la premiere apparition dessinee
        if (rangs.count(id) == 0) {
            int rang = static_cast<int>(rangs.size());
            rangs[id] = rang;
        }

        int q = static_cast<int>((k % 4 + 4) % 4); // reste positif

        std::cout << id << " COULEUR " << couleurs[rangs[id] % c]
                  << " REGARD " << hx + 100 * avantX[q] << ' ' << hy << ' '
                  << hz + 100 * avantZ[q] << '\n';
        ++dessines;

        // Les yeux sont-ils dans le cube de tete ?
        long long vx = ex - hx, vy = ey - hy, vz = ez - hz;
        long long g = vx * droiteX[q] + vz * droiteZ[q];
        long long f = vx * avantX[q] + vz * avantZ[q];
        if (std::llabs(g) < 90 && std::llabs(vy) < 110 && std::llabs(f) < 100) {
            uni = true;
        }
    }

    std::cout << "DESSINES " << dessines << " CUBES " << 3 * dessines << '\n';
    std::cout << "ECRAN " << (uni ? "UNI" : "NORMAL") << '\n';
    return 0;
}

