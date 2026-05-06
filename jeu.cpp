#include "jeu.h"
#include <unordered_set>

void Jeu::initialiser(const std::vector<Joueur>& joueurs,
                      const std::vector<CarteAnimal>& cartesAnimauxVisibles) {
    joueurs_ = joueurs;
    cartesAnimauxVisibles_ = cartesAnimauxVisibles;
}

const std::vector<Joueur>& Jeu::getJoueurs() const {
    return joueurs_;
}

std::vector<Joueur>& Jeu::getJoueurs() {
    return joueurs_;
}

PlateauCentral& Jeu::getPlateauCentral() {
    return plateauCentral_;
}

const PlateauCentral& Jeu::getPlateauCentral() const {
    return plateauCentral_;
}

Sac& Jeu::getSac() {
    return sac_;
}

const Sac& Jeu::getSac() const {
    return sac_;
}

PiocheAnimal& Jeu::getPiocheAnimaux() {
    return piocheAnimaux_;
}

const PiocheAnimal& Jeu::getPiocheAnimaux() const {
    return piocheAnimaux_;
}

const std::vector<CarteAnimal>& Jeu::getCartesAnimauxVisibles() const {
    return cartesAnimauxVisibles_;
}

std::vector<CarteAnimal>& Jeu::getCartesAnimauxVisibles() {
    return cartesAnimauxVisibles_;
}

void Jeu::ajouterJoueur(const Joueur& joueur) {
    joueurs_.push_back(joueur);
}

void Jeu::ajouterCarteVisible(const CarteAnimal& carte) {
    cartesAnimauxVisibles_.push_back(carte);
}

size_t Jeu::getNombreJoueurs() const {
    return joueurs_.size();
}

void Jeu::initialisationDesJoueurs() {
    std::string nom;
    std::cout << "Je vous prie d'entrer le nom des joueurs de gauche vers la droite. (4 joueurs maximum)" << std::endl;
    joueurs_.clear();
    while (this->getNombreJoueurs() < 4) {
        std::cout << "Entrez le nom du joueur " << this->getNombreJoueurs() + 1 << " : ";
        std::cin >> nom;
        
        // Ajout du joueur à la liste des joueurs
        joueurs_.push_back(Joueur(nom));
    }
    // Vérification que les joueurs n'ont pas le même nom
    std::unordered_set<std::string> seen;
    for (const auto& joueur : joueurs_) {
        if (!seen.insert(joueur.getNom()).second) {
            std::cout << "Deux joueurs ne peuvent pas avoir le même nom. Recommencez l'inscription." << std::endl;
            initialisationDesJoueurs();
            return;
        }
    }
}

void Jeu::ordreJoueurs() {
    // cette fonction va permettre de déterminer l'ordre des joueurs en fonction de la question suivante :
    // "Qui est le dernier d'entre vous à avoir vu un beau paysage ?"
    // et reordonne le vector ordre pour avoir les joueurs dans le bon ordre de jeu
    std::cout << "Qui est le dernier d'entre vous à avoir vu un beau paysage ? (Entrez le nom du joueur) : ";
    std::string nom;
    std::cin >> nom;

    int indice = 0;

    for (int i = 0; i < this->getNombreJoueurs(); i++) {
        if (this->getJoueurs()[i].getNom() == nom) {
            indice = i;
        }
    }
}
