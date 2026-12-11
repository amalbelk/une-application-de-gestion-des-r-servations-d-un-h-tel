#include <iostream>
#include <vector>

#include "chambre.h"
#include "hotel.h"
#include "client.h"

int main() {
    std::vector<chambre> chambres;

    for (int numero = 1; numero <= 3; ++numero) {
        chambres.emplace_back(numero, "Single", 100.0);
    }

    for (int numero = 4; numero <= 8; ++numero) {
        chambres.emplace_back(numero, "Double", 125.0);
    }

    for (int numero = 9; numero <= 10; ++numero) {
        chambres.emplace_back(numero, "Suite", 210.0);
    }

    hotel hotelCentral("H001", "Hotel Central", "dijon", chambres);

    std::cout << hotelCentral;

    std::vector<client> clients;
    clients.emplace_back("C001", "Martin", "Jean");
    clients.emplace_back("C002", "Durand", "Marie");
    clients.emplace_back("C003", "belkacem", "amal");

    std::cout << "\nListe des clients :" << std::endl;
    for (const auto& c : clients) {
        c.afficherClient();
    }

    return 0;
}
