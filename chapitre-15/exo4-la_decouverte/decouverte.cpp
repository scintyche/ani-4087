#include <iostream>
#include <string>
#include <vector>

struct Hote {
    std::string ip;
    std::string code;
    long long derniere; // instant de la derniere balise recue
};

int main() {
    long long delai = 0;
    int n = 0;
    if (!(std::cin >> delai >> n)) return 1;

    std::vector<Hote> liste;
    int arrivees = 0, partis = 0;

    for (int k = 0; k < n; ++k) {
        long long t = 0;
        std::string type;
        std::cin >> t >> type;

        // 1) Retirer les hotes silencieux, dans l'ordre de la liste
        std::vector<Hote> restants;
        for (const Hote& h : liste) {
            if (t - h.derniere > delai) {
                std::cout << t << " PARTI " << h.ip << ' ' << h.code << '\n';
                ++partis;
            } else {
                restants.push_back(h);
            }
        }
        liste = restants;

        // 2) Traiter l'evenement
        if (type == "BALISE") {
            std::string ip, code;
            std::cin >> ip >> code;

            bool connu = false;
            for (Hote& h : liste) {
                if (h.ip == ip && h.code == code) {
                    h.derniere = t;
                    connu = true;
                    break;
                }
            }
            if (!connu) {
                liste.push_back({ip, code, t});
                ++arrivees;
            }
        } else { // LISTE
            if (liste.empty()) {
                std::cout << t << " VIDE\n";
            }
            for (const Hote& h : liste) {
                std::cout << t << " HOTE " << h.ip << ' ' << h.code << ' '
                          << t - h.derniere << '\n';
            }
        }
    }

    std::cout << "ARRIVEES " << arrivees << " PARTIS " << partis << '\n';
    return 0;
}

