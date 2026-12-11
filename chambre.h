#ifndef CHAMBRE_H
#define CHAMBRE_H

#include <iostream>
#include <string>

class chambre {
private:
    int numero_;
    std::string type_;
    double prix_;

public:
    chambre(int numero, std::string type, double prix);
    int numero() const;
    std::string type() const;
    double prix() const;
    void modifierPrixChambre(double prix);
    void ChambreDisponible() const;
    void afficherChambre() const;
};

std::ostream& operator<<(std::ostream& os, const chambre& c);

#endif