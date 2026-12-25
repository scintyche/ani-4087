#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

struct Message {
    int arrivee;        // instant d'arrivee chez l'hote (t + lat)
    int id;             // numero de l'emetteur
    std::string action; // PRENDRE ou LACHER
};

int main() {
    int n;
    if (!(std::cin >> n)) return 1;

    std::vector<Message> messages;
    for (int k = 0; k < n; ++k) {
        int t, id, lat;
        std::string action;
        std::cin >> t >> id >> action >> lat;
        messages.push_back({t + lat, id, action});
    }

    // Tri stable : a arrivee egale, l'ordre de l'entree est conserve
    std::stable_sort(messages.begin(), messages.end(),
                     [](const Message& a, const Message& b) {
                         return a.arrivee < b.arrivee;
                     });

    int proprietaire = 0; // 0 : objet libre (il est a l'hote)
    int accordes = 0, refuses = 0, ignores = 0;

    for (const Message& m : messages) {
        std::string resultat;
        if (m.action == "PRENDRE") {
            if (proprietaire == 0) {
                proprietaire = m.id;
                resultat = "ACCORDE";
                ++accordes;
            } else {
                resultat = "REFUSE";
                ++refuses;
            }
        } else { // LACHER
            if (proprietaire == m.id) {
                proprietaire = 0;
                resultat = "RENDU";
            } else {
                resultat = "IGNORE";
                ++ignores;
            }
        }
        std::cout << m.arrivee << ' ' << m.id << ' ' << m.action << ' '
                  << resultat << '\n';
    }

    std::cout << "ACCORDES " << accordes << " REFUSES " << refuses
              << " IGNORES " << ignores << '\n';
    std::cout << "PROPRIETAIRE " << proprietaire << '\n';
    return 0;
}

