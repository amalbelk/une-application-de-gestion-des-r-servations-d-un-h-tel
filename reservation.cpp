#include"reservation.h"
#include<iostream>
int reservation::nombreNuits()const{
    return nombreNuits__;
}
std::string reservation:identifiant()const{
    return identifiant_;
}
int reservation:: idchambre()const{
    return idChambre_;
}
std::string reservation:: idClient()const{
    return idCllient_;
}
double reservation::montant()const{
    return montant_;
}
void reservation:: modifierLeNombreDeNuit(int nb){
    if(nb<0){
        throw std::invalid_argument("le nombre de nuits doit etre positive");
    
    }
    else{
        nombreNuits_=nb;
    }
}
 void reservation:: modifierDateDeSejour(date d);
    if(!isdate(d.year(),d.month(),d.day())){
        throw std::invalid_argument("la date est invalide");
    }
    else{
        date_d=d;
    }
}
  void reservation::MontantTotal(int nbnuits, double prixnuit){
    if(nbnuits<0||prixnuit<0){
        throw std ::invalid_argument("invalide");
    }
    else{
        double p=0;
        p=nbnuits*prixnuit;
        std::cout<<"le montant total de la reservation est :"<<p<<std ::endl;
        
    }
  }