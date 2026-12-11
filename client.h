#ifndef CLIENT_H
#define CLIENT_H

#include <string>
#include <iostream>

class client {
private:
    std::string identifiant_;
    std::string nom_;
    std::string prenom_;

public:
    client(std::string identifiant, std::string nom, std::string prenom);
    std::string identifiant() const;
    std::string nom() const;
    std::string prenom() const;
    void afficherClient() const;
};

std::ostream& operator<<(std::ostream& os, const client& c);

#endif
