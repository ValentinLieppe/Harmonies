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
    /* Cette méthode demande le nombre de joueurs, et ensuite demande leur nom.*/

    // Demande du nombre de joueurs
    size_t nombre_joueurs_voulus = 0;
    std::cout << "Combien de joueurs vont participer ? (min:1 | max:4) : ";
    std::cin >> nombre_joueurs_voulus;
    if (nombre_joueurs_voulus < 1 || nombre_joueurs_voulus > 4) {
        std::cout << "Nombre de joueurs invalide. Veuillez entrer un nombre entre 1 et 4." << std::endl;
        initialisationDesJoueurs();
        return;
    }

    // Demande des noms des joueurs
    std::string nom;
    std::cout << "Je vous prie d'entrer le nom des joueurs de gauche vers la droite. (" << nombre_joueurs_voulus << " joueurs)" << std::endl;
    joueurs_.clear();

    while (nombre_joueurs_voulus != 0) {
        std::cout << "Entrez le nom du joueur " << this->getNombreJoueurs() + 1 << " : ";
        std::cin >> nom;
        // Ajout du joueur à la liste des joueurs
        joueurs_.push_back(Joueur(nom, PlateauPersonnel()));
        nombre_joueurs_voulus--;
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

    std::rotate(joueurs_.begin(), joueurs_.begin() + indice, joueurs_.end());
}

void Jeu::jouerTour(Joueur& joueur) {
    
    std::cout << "\n===== Tour de " << joueur.getNom() << " =====\n";
    
    // affichage plateau central
    std::cout << "\nGroupes disponibles :\n";
    
    const auto& groupes = plateauCentral_.getGroupesJetons();
    
    for (size_t i = 0; i < groupes.size(); ++i) {
        std::cout << i << " : ";
        
        for (const auto& jeton : groupes[i].getJetons()) {
            std::cout << jeton << " ";
        }
        
        std::cout << "\n";
    }
    
    // joueur choisit un groupe de jeton à piocher (action obligatoire)
    
    int choixGroupe;
    
    do {
        std::cout << "\nChoisissez un groupe de jetons : ";
        std::cin >> choixGroupe;
    }
    while (choixGroupe < 0 || choixGroupe >= groupes.size());
    
    GroupeJetons groupeChoisi = groupes[choixGroupe];
    
    // joueur place les jetons
    
    for (const auto& jeton : groupeChoisi.getJetons()) {
        
        int q, r, s;
        
        std::cout << "\nPlacement du jeton ";
        
        std::cout << jeton << "\n";
        
        std::cout << "Coord q r s : ";
        std::cin >> q >> r >> s;
        
        Hex position(q, r, s);
        
        const Case* c = joueur.getPlateau().trouverCase(q, r, s);
        
        if (c == nullptr) {
            
            Case nouvelleCase;
            nouvelleCase.ajouterJeton(jeton);
            
            PlateauPersonnel& plateau =
            const_cast<PlateauPersonnel&>(joueur.getPlateau());
            
            plateau.ajouterCase(nouvelleCase);
            
        } else {
            
            PlateauPersonnel& plateau =
            const_cast<PlateauPersonnel&>(joueur.getPlateau());
            
            Case* caseModifiable =
            const_cast<Case*>(plateau.trouverCase(q, r, s));
            
            caseModifiable->ajouterJeton(jeton);
        }
        
        // Faudra ajouter la vérification que les jetons sont placés "correctement" => pas de troncs au dessus d'une feuille etccc
        
        // A finir : action facultative : piocher une carte animale et éventuellement poser des cubes
        
        
        plateauCentral_.getGroupesJetons().erase(plateauCentral_.getGroupesJetons().begin() + choixGroupe);
        
        if (!sac_.estVide()) {
            plateauCentral_.ajouterGroupe(sac_.piocher());
        }
        
        std::cout << "\nFin du tour de "
        << joueur.getNom() << "\n";
    }
}
