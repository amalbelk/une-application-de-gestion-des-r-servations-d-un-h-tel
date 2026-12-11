#include "chambre.h"

#include <stdexcept>

chambre::chambre(int numero, std::string type, double prix)
    : numero_(numero), type_(type), prix_(prix) {
    bool typeValide =
        type == "Single" || type == "single" ||
        type == "Double" || type == "double" ||
        type == "Suite" || type == "suite";

    if (numero <= 0 || prix < 0 || type.empty() || !typeValide) {
        throw std::invalid_argument("Les parametres de la chambre sont invalides");
    }
}

int chambre::numero() const {
    return numero_;
}

std::string chambre::type() const {
    return type_;
}

double chambre::prix() const {
    return prix_;
}

void chambre::modifierPrixChambre(double prix) {
    if (prix < 0) {
        throw std::invalid_argument("Le prix doit etre positif");
    }
    prix_ = prix;
}

void chambre::ChambreDisponible() const {
    std::cout << "La chambre numero " << numero_
              << " de type " << type_ << " est disponible" << std::endl;
}

void chambre::afficherChambre() const {
    std::cout << *this << std::endl;
}

std::ostream& operator<<(std::ostream& os, const chambre& c) {
    os << "Chambre numero " << c.numero()
       << " | type : " << c.type()
       << " | prix : " << c.prix() << " euros";
    return os;
}