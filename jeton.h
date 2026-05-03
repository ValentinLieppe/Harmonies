#ifndef JETON_H
#define JETON_H

enum class Couleur {
    Gris,   // 0
    Bleu,   // 1
    Marron, // 2
    Vert,   // 3
    Jaune,  // 4
    Rouge   // 5
};

class Jeton {
private:
    Couleur couleur_;

public: 
    // Constructeur de la classe Jeton
    explicit Jeton(Couleur couleur = Couleur::Gris) : couleur_(couleur){};

    // Destructeur de la classe Jeton
    ~Jeton() = default;

    // Getters de la classe Jeton
    Couleur getCouleur() const {
        return couleur_;
    };
};

#endif  // JETON_H