#include "jeton.h"

void GroupeJetons::ajouterJeton(const Jeton& jeton) {
    jetons_.push_back(jeton);
}

bool GroupeJetons::estVide() const {
    return jetons_.empty();
}

size_t GroupeJetons::nombreJetons() const {
        return jetons_.size();
}

std::ostream& operator<<(std::ostream& os, const Jeton& jeton) {
    switch (jeton.getCouleur()) {
        case Couleur::Gris:
            os << "Gris";
            break;
        case Couleur::Bleu:
            os << "Bleu";
            break;
        case Couleur::Marron:
            os << "Marron";
            break;
        case Couleur::Vert:
            os << "Vert";
            break;
        case Couleur::Jaune:
            os << "Jaune";
            break;
        case Couleur::Rouge:
            os << "Rouge";
            break;
        case Couleur::MarronRougeGris:
            os << "Marron/Rouge/Gris";
            break;
        default:
            os << "Inconnu";
            break;
    }
    return os;
}

std::ostream& operator<<(std::ostream& os, const Couleur& couleur) {
    switch(couleur) {
        case Couleur::Gris:
            os << "Gris";
            break;
        case Couleur::Bleu:
            os << "Bleu";
            break;
        case Couleur::Marron:
            os << "Marron";
            break;
        case Couleur::Vert:
            os << "Vert";
            break;
        case Couleur::Jaune:
            os << "Jaune";
            break;
        case Couleur::Rouge:
            os << "Rouge";
            break;
        case Couleur::MarronRougeGris:
            os << "Marron/Rouge/Gris";
            break;
        default:
            os << "Inconnu";
            break;
    }
    return os;
}

std::string Jeton::getInitiale() const {
    std::string str = "";
    switch(couleur_) {
        case Couleur::Gris:
            str = "G";
            break;
        case Couleur::Bleu:
            str = "B";
            break;
        case Couleur::Marron:
            str = "M";
            break;
        case Couleur::Vert:
            str = "V";
            break;
        case Couleur::Jaune:
            str = "J";
            break;
        case Couleur::Rouge:
            str = "R";
            break;
        default:
            str = "?";
            break;
    }
    
    return str;
}
