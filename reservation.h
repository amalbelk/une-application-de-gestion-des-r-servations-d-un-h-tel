#include<iostream>
#include<string>
include"date.h"
class reservation{
    private:
        date date_;
        int nombreNuits__;
        std::string identifiant_;
        int idChambre_;
        std::string idClient_;
        double montantTot_;
    public:
        int nombreNuits()const;
        std::string identifiant()const;
        int idchambre()const;
        std::string idClient()const;
        double montant()const;
        void modifierDateDeSejour(date d);
        void modifierLeNombreDeNuit(int nb);
        void MontantTotal(int nbnuits, double prixnuit);
        

}