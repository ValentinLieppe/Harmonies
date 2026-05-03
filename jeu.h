#ifndef JEU_H
#define JEU_H

#include <vector>

#include "Joueur.h"
#include "PlateauCentral.h"
#include "Sac.h"
#include "PiocheAnimal.h"
#include "CarteAnimal.h"


class Jeu {
private:
    std::vector<Joueur> joueurs_;
    PlateauCentral& plateauCentral_;
    Sac& sac_;
    PiocheAnimal& piocheAnimaux_;
    std::vector<CarteAnimal> cartesAnimauxVisibles_;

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

    const std::vector<Joueur>& getJoueurs() const;
    std::vector<Joueur>& getJoueurs();

    PlateauCentral& getPlateauCentral();
    const PlateauCentral& getPlateauCentral() const;

    Sac& getSac();
    const Sac& getSac() const;

    PiocheAnimal& getPiocheAnimaux();
    const PiocheAnimal& getPiocheAnimaux() const;

    const std::vector<CarteAnimal>& getCartesAnimauxVisibles() const;
    std::vector<CarteAnimal>& getCartesAnimauxVisibles();

    void ajouterJoueur(const Joueur& joueur);
    void ajouterCarteVisible(const CarteAnimal& carte);
};


#endif
