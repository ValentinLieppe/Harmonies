#ifndef JEU_H
#define JEU_H

#include <iostream>
#include <unordered_set>
#include <vector>

#include "joueur.h"
#include "plateau_central.h"
#include "sac.h"
#include "pioche_animal.h"
#include "carte_animal.h"


class Jeu {
private:
    std::vector<Joueur> joueurs_;       // vector va contenir l'ensemble des joueurs
    PlateauCentral& plateauCentral_;    // référence au plateau central
    Sac& sac_;                          // référence au sac de jetons    
    PiocheAnimal& piocheAnimaux_;       // référence à la pioche de cartes animal
    std::vector<CarteAnimal> cartesAnimauxVisibles_;
    std::vector<CarteEsprit> cartesEsprit_;
    bool modeSolo_ = false;
    char typePlateauPersonnel_;
    size_t joueurCourant_ = 0;
    bool avecCartesEsprit_ = true;

    Jeu()
        : plateauCentral_(PlateauCentral::getInstance()),
          sac_(Sac::getInstance()),
          piocheAnimaux_(PiocheAnimal::getInstance()) {}

public:
    Jeu(const Jeu&) = delete;
    Jeu& operator=(const Jeu&) = delete;

    static Jeu& getInstance() {
        static Jeu instanceJeu;
        return instanceJeu;
    }

    void initialiser(const std::vector<Joueur>& joueurs,
                     const std::vector<CarteAnimal>& cartesAnimauxVisibles = {});

    // Getters relatifs a la classe Jeu
    const std::vector<Joueur>& getJoueurs() const;
    std::vector<Joueur>& getJoueurs();

    PlateauCentral& getPlateauCentral();
    const PlateauCentral& getPlateauCentral() const;

    Sac& getSac();
    const Sac& getSac() const;

    PiocheAnimal& getPiocheAnimaux();
    const PiocheAnimal& getPiocheAnimaux() const;
    void piocherCarteAnimal();
    void chargerCartesEsprit(const std::string& chemin);
    void distribuerCartesEsprit();

    const std::vector<CarteAnimal>& getCartesAnimauxVisibles() const;
    std::vector<CarteAnimal>& getCartesAnimauxVisibles();

    void ajouterJoueur(const Joueur& joueur);
    size_t getNombreJoueurs() const;
    void ajouterCarteVisible(const CarteAnimal& carte);

    void initialisationPlateauPersonnel();

    void initialisationDesJoueurs();
    void ordreJoueurs();
    
    void jouerTour(Joueur& joueur);
    
    bool conditionFinPartie() const;

    void sauvegarderPartie() const;

    bool demanderSauvegardeEtQuitter(const Joueur& joueur) const;

    void reprendrePartie();

    bool estModeSolo() const { return modeSolo_; }

    void setModeSolo(bool mode) { modeSolo_ = mode; }

    void gererFinTourSolo(bool carteAnimalPrise);
    size_t getJoueurCourant() const { return joueurCourant_; }
    void setJoueurCourant(size_t i) { joueurCourant_ = i; }
    void demanderUtilisationCartesEsprit();
    bool avecCartesEsprit() const { return avecCartesEsprit_; }
    void afficherScoresFinaux();
};



#endif
