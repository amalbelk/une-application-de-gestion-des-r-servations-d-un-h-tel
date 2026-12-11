#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <cctype>
#include <iomanip>

#include "chambre.h"
#include "hotel.h"
#include "client.h"
#include "date.h"

struct reservationExistante {
    std::string identifiant;
    std::string idClient;
    int numeroChambre;
    Date dateDebut;
    int nombreNuits;
    double montantTotal;
};

int numeroJour(const Date& date) {
    return date.year() * 372 + date.month() * 31 + date.day();
}

bool periodeLibre(int numeroChambre, const Date& dateDebut,
                  int nombreNuits,
                  const std::vector<reservationExistante>& reservations) {
    int debut = numeroJour(dateDebut);
    int fin = debut + nombreNuits;

    for (const reservationExistante& reservation : reservations) {
        if (reservation.numeroChambre != numeroChambre) {
            continue;
        }

        int reservationDebut = numeroJour(reservation.dateDebut);
        int reservationFin = reservationDebut + reservation.nombreNuits;

        if (debut < reservationFin && reservationDebut < fin) {
            return false;
        }
    }

    return true;
}

const chambre* premiereChambreDisponible(
    const std::vector<chambre>& chambres,
    const std::string& typeRecherche,
    const Date& dateDebut,
    int nombreNuits,
    const std::vector<reservationExistante>& reservations) {

    for (const chambre& c : chambres) {
        if (c.type() == typeRecherche &&
            periodeLibre(c.numero(), dateDebut, nombreNuits, reservations)) {
            return &c;
        }
    }

    return nullptr;
}

int main() {
    auto texteNormalise = [](std::string texte) {
        texte.erase(
            std::remove_if(texte.begin(), texte.end(),
                           [](unsigned char c) { return std::isspace(c); }),
            texte.end());
        std::transform(texte.begin(), texte.end(), texte.begin(),
                       [](unsigned char c) {
                           return static_cast<char>(std::tolower(c));
                       });
        return texte;
    };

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
        std::cout << c << std::endl;
    }

    std::vector<reservationExistante> reservationsExistantes;

    for (int numeroReservation = 1; numeroReservation <= 5; ++numeroReservation) {
    std::cout << "\n======== Reservation " << numeroReservation
              << " / 5 ========" << std::endl;

    std::cout << "\nSaisir le nom du client : ";
    std::string nomRecherche;
    std::getline(std::cin >> std::ws, nomRecherche);
    std::string rechercheNormalisee = texteNormalise(nomRecherche);

    bool clientTrouve = false;
    std::string idClientSelectionne;

    for (const auto& c : clients) {
        std::string nomNormalise = texteNormalise(c.nom());
        std::string prenomNormalise = texteNormalise(c.prenom());
        std::string nomComplet = texteNormalise(c.prenom() + " " + c.nom());
        std::string nomCompletInverse = texteNormalise(c.nom() + " " + c.prenom());

        if (rechercheNormalisee == nomNormalise ||
            rechercheNormalisee == prenomNormalise ||
            rechercheNormalisee == nomComplet ||
            rechercheNormalisee == nomCompletInverse) {
            std::cout << "\nClient selectionne :" << std::endl;
            std::cout << c << std::endl;
            clientTrouve = true;
            idClientSelectionne = c.identifiant();
            break;
        }
    }

    if (!clientTrouve) {
        std::cout << "Client introuvable. Ajouter le client." << std::endl;

        std::cout << "Saisir le prenom : ";
        std::string prenom;
        std::getline(std::cin, prenom);

        std::string identifiant = "C";
        if (clients.size() + 1 < 10) {
            identifiant += "00";
        } else if (clients.size() + 1 < 100) {
            identifiant += "0";
        }
        identifiant += std::to_string(clients.size() + 1);

        clients.emplace_back(identifiant, nomRecherche, prenom);
        idClientSelectionne = identifiant;
        std::cout << "\nClient ajoute :" << std::endl;
        std::cout << clients.back() << std::endl;
    }

    Date dateSejour;
    bool dateValide = false;

    while (!dateValide) {
        int annee = 0;
        int mois = 0;
        int jour = 0;

        std::cout << "\nSaisir la date de sejour (annee mois jour) : ";

        if (!(std::cin >> annee >> mois >> jour)) {
            std::cout << "Saisie invalide. Entrer trois nombres entiers." << std::endl;
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            continue;
        }

        if (!Date::isDate(annee, mois, jour)) {
            std::cout << "Date invalide. Entrer une date valide (annee >= 2026)." << std::endl;
            continue;
        }

        dateSejour = Date(annee, mois, jour);
        dateValide = true;
    }

    int nombreNuits = 0;

    while (nombreNuits <= 0) {
        std::cout << "Saisir le nombre de nuits : ";

        if (!(std::cin >> nombreNuits)) {
            std::cout << "Saisie invalide. Entrer un nombre entier positif." << std::endl;
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            nombreNuits = 0;
            continue;
        }

        if (nombreNuits <= 0) {
            std::cout << "Nombre de nuits invalide. Il doit etre strictement positif." << std::endl;
        }
    }

    std::cout << "\nReservation :" << std::endl;
    std::cout << "Date : " << dateSejour.year() << "/"
              << dateSejour.month() << "/" << dateSejour.day() << std::endl;
    std::cout << "Nombre de nuits : " << nombreNuits << std::endl;

    std::string typeRecherche;
    const chambre* chambreSelectionnee = nullptr;

    while (chambreSelectionnee == nullptr) {
        std::cout << "\nSaisir le type de chambre souhaite "
                  << "(Single, Double ou Suite) : ";
        std::getline(std::cin >> std::ws, typeRecherche);

        std::transform(typeRecherche.begin(), typeRecherche.end(),
                       typeRecherche.begin(),
                       [](unsigned char c) {
                           return static_cast<char>(std::tolower(c));
                       });

        if (typeRecherche != "single" &&
            typeRecherche != "double" &&
            typeRecherche != "suite") {
            std::cout << "Type invalide. Entrer Single, Double ou Suite."
                      << std::endl;
            continue;
        }

        if (typeRecherche == "single") {
            typeRecherche = "Single";
        } else if (typeRecherche == "double") {
            typeRecherche = "Double";
        } else {
            typeRecherche = "Suite";
        }

        chambreSelectionnee = premiereChambreDisponible(
            chambres, typeRecherche, dateSejour, nombreNuits,
            reservationsExistantes);

        if (chambreSelectionnee == nullptr) {
            std::cout << "Aucune chambre " << typeRecherche
                      << " disponible pour cette periode." << std::endl;
        }
    }

    std::cout << "\nChambre selectionnee :" << std::endl;
    std::cout << "Identifiant : " << chambreSelectionnee->numero() << std::endl;
    std::cout << "Prix par nuit : " << chambreSelectionnee->prix()
              << " euros" << std::endl;

    double prixSejour = chambreSelectionnee->prix() *
                        static_cast<double>(nombreNuits);

    std::cout << "\nPrix exact du sejour : "
              << std::fixed << std::setprecision(2)
              << prixSejour << " euros" << std::endl;

    std::string identifiantReservation = "R";
    if (reservationsExistantes.size() + 1 < 10) {
        identifiantReservation += "00";
    } else if (reservationsExistantes.size() + 1 < 100) {
        identifiantReservation += "0";
    }
    identifiantReservation += std::to_string(reservationsExistantes.size() + 1);

    reservationsExistantes.push_back({
        identifiantReservation,
        idClientSelectionne,
        chambreSelectionnee->numero(),
        dateSejour,
        nombreNuits,
        prixSejour
    });

    std::cout << "\nReservation creee :" << std::endl;
    std::cout << "Identifiant reservation : "
              << reservationsExistantes.back().identifiant << std::endl;
    std::cout << "Identifiant client : "
              << reservationsExistantes.back().idClient << std::endl;
    std::cout << "Numero chambre : "
              << reservationsExistantes.back().numeroChambre << std::endl;
    std::cout << "Date : "
              << reservationsExistantes.back().dateDebut.year() << "/"
              << reservationsExistantes.back().dateDebut.month() << "/"
              << reservationsExistantes.back().dateDebut.day() << std::endl;
    std::cout << "Nombre de nuits : "
              << reservationsExistantes.back().nombreNuits << std::endl;
    std::cout << "Prix exact : "
              << std::fixed << std::setprecision(2)
              << reservationsExistantes.back().montantTotal
              << " euros" << std::endl;
    }

    return 0;
}
