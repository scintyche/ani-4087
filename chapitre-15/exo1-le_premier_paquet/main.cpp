#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

// Recompose un entier de 32 bits : le premier octet est le plus significatif
std::uint32_t lire32(const std::vector<std::uint32_t>& octets, int debut) {
    std::uint32_t valeur = 0;
    for (int i = debut; i < debut + 4; ++i) {
        valeur = (valeur << 8) | octets[i];
    }
    return valeur;
}

int main() {
    std::uint32_t moi = 0;
    int nombre = 0;
    std::cin >> moi >> nombre;

    int recus = 0, soi = 0, invalides = 0;

    for (int i = 1; i <= nombre; ++i) {
        int n = 0;
        std::cin >> n;

        // On lit tous les octets, meme si le paquet est invalide
        std::vector<std::uint32_t> octets;
        for (int k = 0; k < n; ++k) {
            std::string hexa;
            std::cin >> hexa;
            octets.push_back(std::stoul(hexa, nullptr, 16));
        }

        if (n != 8) {
            std::cout << i << " INVALIDE\n";
            ++invalides;
            continue;
        }

        std::uint32_t id = lire32(octets, 0);
        std::uint32_t compteur = lire32(octets, 4);

        if (id == moi) {
            std::cout << i << " SOI\n";
            ++soi;
        } else {
            std::cout << i << ' ' << id << ' ' << compteur << '\n';
            ++recus;
        }
    }

    std::cout << "RECUS " << recus << " SOI " << soi
              << " INVALIDES " << invalides << '\n';
    return 0;
}
