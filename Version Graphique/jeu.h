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
    std::map<int, std::vector<CarteEsprit>> choixEsprits_;
    bool modeSolo_ = false;
    char typePlateauPersonnel_;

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

    void sauvegarderPartie(const std::string& filename = "sauvegarde_partie.json", int currentPlayerIdx = 0) const;

    bool demanderSauvegardeEtQuitter(const Joueur& joueur) const;

    bool reprendrePartie(const std::string& filename, const std::string& dataPath, int& currentPlayerIdx);

    bool estModeSolo() const { return modeSolo_; }

    void setModeSolo(bool mode) { modeSolo_ = mode; }

    void initialiserEsprits(const json& data);
    std::vector<CarteEsprit>& getChoixEsprits(int playerIdx) { return choixEsprits_[playerIdx]; }

    void gererFinTourSolo(bool carteAnimalPrise);
};



#endif
