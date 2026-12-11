#ifndef HOTEL_H
#define HOTEL_H

#include <string>
#include <vector>

#include "chambre.h"

class hotel {
private:
    std::string id_;
    std::string nom_;
    std::string ville_;
    std::vector<chambre> chambres_;

public:
    hotel(std::string id, std::string nom, std::string ville,
          std::vector<chambre> chambres);
    std::string id() const;
    std::string nom() const;
    std::string ville() const;
    std::vector<chambre> chambres() const;
    void ajouterChambre(const chambre& chambre);
    void supprimerChambre(int numero);
    void afficherChambresHotel() const;
};

std::ostream& operator<<(std::ostream& os, const hotel& h);

#endif