#include "client.h"

#include <stdexcept>

client::client(std::string identifiant, std::string nom, std::string prenom)
    : identifiant_(identifiant), nom_(nom), prenom_(prenom) {
    if (identifiant.empty() || nom.empty() || prenom.empty()) {
        throw std::invalid_argument("Les informations du client sont invalides");
    }
}

std::string client::identifiant() const {
    return identifiant_;
}

std::string client::nom() const {
    return nom_;
}

std::string client::prenom() const {
    return prenom_;
}

void client::afficherClient() const {
    std::cout << *this << std::endl;
}

std::ostream& operator<<(std::ostream& os, const client& c) {
    os << "Client " << c.identifiant()
       << " | nom : " << c.nom()
       << " | prenom : " << c.prenom();
    return os;
}
