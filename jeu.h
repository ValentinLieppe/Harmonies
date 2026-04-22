#ifndef JEU_H
#define JEU_H
#include <vector>
#include <string>
#include <cstddef>
#include <tuple>
#include <algorithm>

namespace harmonie {

    enum class Couleur {
    Gris,
    Bleu,
    Marron,
    Vert,
    Jaune,
    Rouge
};

std::string toString(Couleur couleur);

bool estUneCase(int q, int r, int s);

class Jeton {
private:
    Couleur couleur_;
    int hauteur_;

public:
    explicit Jeton(Couleur couleur = Couleur::Gris, int hauteur = 1) : couleur_(couleur) {
        if(hauteur!=1) {
            setHauteur(hauteur);
        }
        else {
            hauteur_ = 1;
        }
    };
    Couleur getCouleur() const { return couleur_; };
    int getHauteur() const { return hauteur_; };
    void setHauteur(int hauteur); // à finir !!! Doit vérifier que si hauteur supérieur à 2, ce soit un motif accepté (pas de pierre au dessus des feuilles, ...)
};

class Case {
private:
    int q_;
    int r_;
    int s_;
    std::vector<Jeton> pileJetons_;

public:
    Case(int q = 0, int r = 0, int s = 0) : q_(q), r_(r), s_(s){
        if(estUneCase(q, r, s)) {
            q_ = q;
            r_ = r;
            s_ = s;
        }
        else {
            throw std::invalid_argument("Coordonnées invalides");
        }
    };

    int getQ() const { return q_; };
    int getR() const { return r_; };
    int getS() const { return s_; };
    
    const std::vector<Jeton>& getPileJetons() const {
        return pileJetons_;
    }

    void ajouterJeton(const Jeton& jeton) {
        pileJetons_.push_back(jeton);
    }
    bool estVide() const {
        return pileJetons_.empty();
    }
    size_t hauteurPile() const {
        return pileJetons_.size();
    }
};

class CubeAnimal {
private:
    Case* emplacement_;

public:
    CubeAnimal();
    explicit CubeAnimal(Case* emplacement);

    Case* getEmplacement() const { return emplacement_; }
    void setEmplacement(Case* emplacement);
    bool estPlace() const;
};

class CaseRelative {
private:
    int dq_;
    int dr_;
    Couleur couleur_;
    int hauteur_;

public:
    CaseRelative(int dq = 0, int dr = 0, Couleur couleur = Couleur::Gris, int hauteur = 1);

    int getDq() const;
    int getDr() const;
    Couleur getCouleur() const;
    int getHauteur() const;
};

class Motif {
private:
    std::vector<CaseRelative> cases_;

public:
    Motif() = default;
    explicit Motif(const std::vector<CaseRelative>& cases);

    const std::vector<CaseRelative>& getCases() const;
    void ajouterCaseRelative(const CaseRelative& c);
    bool estVide() const;
};

class GroupeJetons {
private:
    std::vector<Jeton> jetons_;

public:
    GroupeJetons() = default;
    explicit GroupeJetons(const std::vector<Jeton>& jetons);

    const std::vector<Jeton>& getJetons() const;
    void ajouterJeton(const Jeton& jeton);
    bool estVide() const;
};

class PlateauCentral {
private:
    std::vector<GroupeJetons> groupesJetons_;

public:
    PlateauCentral() = default;
    explicit PlateauCentral(const std::vector<GroupeJetons>& groupesJetons);

    const std::vector<GroupeJetons>& getGroupesJetons() const;
    void ajouterGroupe(const GroupeJetons& groupe);
    std::size_t nombreGroupes() const;
};

class PlateauPersonnel {
private:
    int largeur_;
    int hauteur_;
    std::vector<Case> cases_;

public:
    PlateauPersonnel(int largeur = 0, int hauteur = 0);

    int getLargeur() const;
    int getHauteur() const;
    const std::vector<Case>& getCases() const;
    std::vector<Case>& getCases();

    void ajouterCase(const Case& c);
    Case* trouverCase(int q, int r, int s);
    const Case* trouverCase(int q, int r, int s) const;
};

class CarteAnimal {
private:
    int emplacementsCubesAnimal_;
    std::vector<int> points_;
    Motif motif_;
    std::vector<CubeAnimal> cubes_;

public:
    CarteAnimal(int emplacementsCubesAnimal = 0,
                const std::vector<int>& points = {},
                const Motif& motif = Motif());

    int getEmplacementsCubesAnimal() const;
    const std::vector<int>& getPoints() const;
    const Motif& getMotif() const;
    const std::vector<CubeAnimal>& getCubes() const;
    std::vector<CubeAnimal>& getCubes();

    void initialiserCubes();
    bool estCompletee() const;
    int nombreCubesPoses() const;
};

class PiocheAnimal {
private:
    std::vector<CarteAnimal> cartesCachees_;

public:
    PiocheAnimal() = default;
    explicit PiocheAnimal(const std::vector<CarteAnimal>& cartesCachees);

    const std::vector<CarteAnimal>& getCartesCachees() const;
    std::vector<CarteAnimal>& getCartesCachees();

    void ajouterCarte(const CarteAnimal& carte);
    bool estVide() const;
    CarteAnimal piocher();
};

class Sac {
private:
    std::vector<Jeton> jetons_;

public:
    Sac() = default;
    explicit Sac(const std::vector<Jeton>& jetons);

    const std::vector<Jeton>& getJetons() const;
    std::vector<Jeton>& getJetons();

    void ajouterJeton(const Jeton& jeton);
    bool estVide() const;
    Jeton piocher();
};


class Joueur {
private:
    std::string nom_;
    PlateauPersonnel plateau_;
    std::vector<CarteAnimal> cartesAnimauxActives_;
    std::vector<CarteAnimal> cartesAnimauxCompletees_;
    int score_;

public:
    explicit Joueur(const std::string& nom = "", const PlateauPersonnel& plateau = PlateauPersonnel());

    const std::string& getNom() const;
    PlateauPersonnel& getPlateau();
    const PlateauPersonnel& getPlateau() const;
    const std::vector<CarteAnimal>& getCartesAnimauxActives() const;
    const std::vector<CarteAnimal>& getCartesAnimauxCompletees() const;
    int getScore() const;

    void ajouterCarteActive(const CarteAnimal& carte);
    void completerCarte(std::size_t indexCarte);
    void setScore(int score);
};


class Jeu {
private:
    std::vector<Joueur> joueurs_;
    PlateauCentral plateauCentral_;
    Sac sac_;
    PiocheAnimal piocheAnimaux_;
    std::vector<CarteAnimal> cartesAnimauxVisibles_;

public:
    Jeu() = default;
    Jeu(const std::vector<Joueur>& joueurs,
        const PlateauCentral& plateauCentral,
        const Sac& sac,
        const PiocheAnimal& piocheAnimaux,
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

}

#endif
