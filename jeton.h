#ifndef JETON_H
#define JETON_H

#include <vector>
#include <iostream>

enum class Couleur {
    Gris,   // 0
    Bleu,   // 1
    Marron, // 2
    Vert,   // 3
    Jaune,  // 4
    Rouge,   // 5
    MarronRougeGris // 6
};

class Jeton {
private:
    Couleur couleur_;   // Couleur du jeton

public:
    // Constructeur de la classe Jeton
    explicit Jeton(Couleur couleur = Couleur::Gris) : couleur_(couleur){};

    // Destructeur de la classe Jeton
    ~Jeton() = default;

    // Getters de la classe Jeton
    Couleur getCouleur() const {
        return couleur_;
    };
    std::string getInitiale() const;
};

class GroupeJetons {
private:
    std::vector<Jeton> jetons_; // Ensemble de jetons dans le groupe

public:
    // Constructeur de la classe GroupeJetons
    GroupeJetons() = default;
    explicit GroupeJetons(const std::vector<Jeton>& jetons) : jetons_(jetons) {};

    // Destructeur de la classe GroupeJetons
    ~GroupeJetons() = default;

    // Getter de la classe GroupeJetons
    const std::vector<Jeton>& getJetons() const {
        return jetons_;
    }

    void ajouterJeton(const Jeton& jeton);
    bool estVide() const;
    size_t nombreJetons() const;




    

};
std::ostream& operator<<(std::ostream& os, const Couleur& couleur);
std::ostream& operator<<(std::ostream& os, const Jeton& jeton);

#endif  // JETON_H
