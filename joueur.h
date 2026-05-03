#ifndef JOUEUR_H
#define JOUEUR_H
#include <string>

class Joueur {
private:
    std::string nom_;

public:
    explicit Joueur(const std::string& nom = "") : nom_(nom) {};

    // Getters relatifs au joueur
    const std::string& getNom() const;
};

#endif // JOUEUR_H