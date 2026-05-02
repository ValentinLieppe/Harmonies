#ifndef JEU_H
#define JEU_H
#include <vector>
#include <string>
#include <cstddef>
#include <tuple>
#include <algorithm>
#include <map>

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

struct Hex {
    int q, r, s;

    Hex(int q_=0, int r_=0, int s_=0) : q(q_), r(r_), s(s_) {
        if (q + r + s != 0) {
            throw std::invalid_argument("Hex invalide");
        }
    }

    bool operator<(const Hex& other) const {
        if (q != other.q) return q < other.q;
        if (r != other.r) return r < other.r;
        return s < other.s;
    }

    Hex operator+(const Hex& other) const {
        return Hex(q + other.q, r + other.r, s + other.s);
    }
    
    bool operator==(const Hex& other) const {
        return q==other.q && r==other.r && s==other.s;
    }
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
    
    Hex getPosition() const {
            return Hex(q_, r_, s_);
        }
    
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
    Case operator+(const Case& other) const {
            return Case(q_ + other.q_, r_ + other.r_, s_ + other.s_); // ajoute les coordonnées pas le reste
        }
};

class CaseRelative {
private:
    int dq_;
    int dr_;
    Couleur couleur_;
    int hauteur_;
    std::vector<Couleur> pile_;

public:
    CaseRelative(int dq = 0, int dr = 0, Couleur couleur = Couleur::Gris, int hauteur = 1) : dq_(dq), dr_(dr), couleur_(couleur), hauteur_(hauteur) {}

    int getDq() const {
        return dq_;
    }

    int getDr() const {
        return dr_;
    }
    
    int getDs() const {
        return -dq_ - dr_;
    }

    Couleur getCouleur() const {
        return couleur_;
    }

    int getHauteur() const {
        return hauteur_;
    }
    
    const std::vector<Couleur>& getPile() const {
        return pile_;
    }
};

class Motif {
private:
    std::vector<CaseRelative> cases_;

public:
    Motif() = default;
    explicit Motif(const std::vector<CaseRelative>& cases) : cases_(cases) {}

    const std::vector<CaseRelative>& getCases() const {
        return cases_;
    }
    
    void ajouterCaseRelative(const CaseRelative& c) {
        cases_.push_back(c);
    }

    bool estVide() const {
        return cases_.empty();
    }
};

class PlateauPersonnel {
private:
    std::map<Hex, Case> cases_;
public:
    PlateauPersonnel() = default;

    void ajouterCase(const Case& c) {
        cases_[c.getPosition()] = c;
    }

    const Case* trouverCase(int q, int r, int s) const {
        auto it = cases_.find(Hex(q,r,s));
        if (it == cases_.end()) return nullptr;
        return &it->second;
    }

    const std::map<Hex, Case>& getCases() const {
        return cases_;
    }
};

class CubeAnimal {
private:
    Hex emplacement_;
    Motif motif_;
public:
    CubeAnimal();
    explicit CubeAnimal(const Hex& emplacement = Hex(-5,-5,-5)); // -5;-5;-5 est un emplacement qui n'existe pas, c'est juste pour indiquer que le cube n'est pas placé
    
    Motif getMotif() const { return motif_; }
    Hex getEmplacement() const { return emplacement_; }
    void setEmplacement(Hex emplacement, const PlateauPersonnel& plateau,const Hex& origin) {
        if(motifrespecté(plateau, origin)) {
            emplacement_ = emplacement;
        }
    }
    bool estPlace() const;
    bool motifrespecté(const PlateauPersonnel& plateau, const Hex& origin);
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

/*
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
*/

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
    static size_t nb_joueurs_max;
    PlateauCentral plateauCentral_;
    Sac sac_;
    PiocheAnimal piocheAnimaux_;
    std::vector<CarteAnimal> cartesAnimauxVisibles_;
    Jeu(const Jeu& c) = delete;
    Jeu& operator=(const Jeu& c) = delete;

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
