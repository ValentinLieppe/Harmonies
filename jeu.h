#ifndef JEU_H
#define JEU_H
#include <algorithm>
#include <stdexcept>
#include <vector>
#include <string>
#include <cstddef>
#include <fstream>
#include <sstream>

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

class Jeton {
private:
    Couleur couleur_;
    int hauteur_;

public:
    explicit Jeton(Couleur couleur = Couleur::Gris, int hauteur = 1);

    Couleur getCouleur() const;
    int getHauteur() const;
    void setHauteur(int hauteur);
};

class Case {
private:
    int q_;
    int r_;
    int s_;
    std::vector<Jeton> pileJetons_;

public:
    Case(int q = 0, int r = 0, int s = 0);

    int getQ() const;
    int getR() const;
    int getS() const;
    const std::vector<Jeton>& getPileJetons() const;

    void ajouterJeton(const Jeton& jeton);
    bool estVide() const;
    int hauteurPile() const;
};

class CubeAnimal {
private:
    Case* emplacement_;

public:
    CubeAnimal();
    explicit CubeAnimal(Case* emplacement);

    Case* getEmplacement() const;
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

    PlateauCentral() = default;
    explicit PlateauCentral(const std::vector<GroupeJetons>& groupesJetons);
public:
    static PlateauCentral& getInstance(){
        static PlateauCentral instancePlateau;
        return instancePlateau;
    }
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
    std::string nomAnimal_;
    std::vector<int> points_;
    Motif motif_;
    std::vector<CubeAnimal> cubes_;
    int emplacementsCubesAnimal_;

public:
    CarteAnimal(    const std::string& nomAnimal,
                    const std::vector<int>& points,
                    const Motif& motif = Motif(),
                    const std::vector<CubeAnimal>& cubes,
                    int emplacementsCubesAnimal = 0,
    ) : nomAnimal_(nomAnimal), points_(points), motif_(motif), 
    cubes_(cubes), emplacementsCubesAnimal_(emplacementsCubesAnimal) {};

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
    std::vector<CarteAnimal> cartes_;
    int taille_max_ = 32;

    // Initialisation de la pioche avec les 32 cartes du jeu
    PiocheAnimal() = default;
        /*
        std::ifstream fichier("cartes.txt");

        if (!fichier) {
            throw std::runtime_error("Impossible d'ouvrir le fichier des cartes !");
        }

        std::string ligne;

        while(getline(fichier, ligne)) {
            // Traitement de la ligne pour créer une CarteAnimal
            // et l'ajouter à la pioche
            
            std::stringstream ss(ligne);

            std::string nom_animal;
            std::string str_points;
            std::string str_motifs;
            std::string str_cubes;
            std::string str_emplacements;

            getline(ss, nom_animal, ';');
            getline(ss, str_points, ';');
            getline(ss, str_motifs, ';');  
            getline(ss, str_cubes, ';');

            // Traitement des points
            std::vector<int> points;
            std::stringstream ss(str_points);
            std::string temp;
            while (getline(ss, temp, ',')) {
                points.push_back(std::stoi(temp));
            }

            // Traitement du motif
            Motif motif;
            std::stringstream ss(str_motifs);
            std::string temp;
            while (getline(ss, temp, ',')) {
                std::stringstream ss_case(temp);
                std::string str_dq, str_dr, str_couleur, str_hauteur;
                getline(ss_case, str_dq, ':');
                getline(ss_case, str_dr, ':');
                getline(ss_case, str_couleur, ':');
                getline(ss_case, str_hauteur, ':');

                int dq = std::stoi(str_dq);
                int dr = std::stoi(str_dr);
                Couleur couleur = static_cast<Couleur>(std::stoi(str_couleur));
                int hauteur = std::stoi(str_hauteur);

                motif.ajouterCaseRelative(CaseRelative(dq, dr, couleur, hauteur));
            }

            // Traitement des cubes
            

            cartes_.push_back(CarteAnimal(nom_animal, points, motif, cubes, 0));
        }
        */


    };
    explicit PiocheAnimal(const std::vector<CarteAnimal>& cartesCachees);
public:
    static PiocheAnimal& getInstance(){
        static PiocheAnimal instancePioche;
        return instancePioche;
    }
    const std::vector<CarteAnimal>& getCartes() const;
    std::vector<CarteAnimal>& getCartes();

    void ajouterCarte(const CarteAnimal& carte);
    bool estVide() const;
    CarteAnimal piocher();
};

class Sac {
private:
    std::vector<Jeton> jetons_;

    Sac() = default;
    explicit Sac(const std::vector<Jeton>& jetons);
public:
    const std::vector<Jeton>& getJetons() const;
    std::vector<Jeton>& getJetons();
    static Sac& getInstance(){
        static Sac instanceSac;
        return instanceSac;
    }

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
    PlateauCentral& plateauCentral_;
    Sac& sac_;
    PiocheAnimal& piocheAnimaux_;
    std::vector<CarteAnimal> cartesAnimauxVisibles_;

    Jeu() : sac_(Sac::getInstance()),
    piocheAnimaux_(PiocheAnimal::getInstance()),
    plateauCentral_(PlateauCentral::getInstance()) {};
    Jeu(const std::vector<Joueur>& joueurs,
        const PlateauCentral& plateauCentral,
        const Sac& sac,
        const PiocheAnimal& piocheAnimaux,
        const std::vector<CarteAnimal>& cartesAnimauxVisibles = {});
public:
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
    static Jeu& getInstance(){
        static Jeu instanceJeu;
        return instanceJeu;
    }

    void ajouterJoueur(const Joueur& joueur);
    void ajouterCarteVisible(const CarteAnimal& carte);
};

}

#endif
