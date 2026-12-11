#include "hotel.h"

#include <stdexcept>

hotel::hotel(std::string id, std::string nom, std::string ville,
             std::vector<chambre> chambres)
    : id_(id), nom_(nom), ville_(ville), chambres_(chambres) {
    if (id.empty() || nom.empty() || ville.empty() || chambres.empty()) {
        throw std::invalid_argument("Les parametres de l'hotel sont invalides");
    }
}

std::string hotel::id() const {
    return id_;
}

std::string hotel::nom() const {
    return nom_;
}

std::string hotel::ville() const {
    return ville_;
}

std::vector<chambre> hotel::chambres() const {
    return chambres_;
}

void hotel::ajouterChambre(const chambre& nouvelleChambre) {
    for (const auto& chambreExistante : chambres_) {
        if (chambreExistante.numero() == nouvelleChambre.numero()) {
            throw std::invalid_argument("La chambre existe deja");
        }
    }
    chambres_.push_back(nouvelleChambre);
}

void hotel::supprimerChambre(int numero) {
    for (auto it = chambres_.begin(); it != chambres_.end(); ++it) {
        if (it->numero() == numero) {
            chambres_.erase(it);
            return;
        }
    }
}

void hotel::afficherChambresHotel() const {
    for (const auto& chambre : chambres_) {
        std::cout << chambre << std::endl;
    }
}

std::ostream& operator<<(std::ostream& os, const hotel& h) {
    os << "Hotel id : " << h.id()
       << " | nom : " << h.nom()
       << " | ville : " << h.ville() << std::endl
       << "Liste des chambres :" << std::endl;

    for (const auto& c : h.chambres()) {
        os << c << std::endl;
    }
    return os;
}
