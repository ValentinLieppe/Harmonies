#ifndef CALCULATEUR_SCORE_H
#define CALCULATEUR_SCORE_H

#include "plateau_personnel.h"
#include "carte_animal.h"
#include "hex.h"

#include <vector>
#include <set>

enum class FacePlateau {
    A,
    B
};

struct Score {
    int arbres = 0;
    int montagnes = 0;
    int champs = 0;
    int batiments = 0;
    int rivieres = 0;
    int iles = 0;
    int cartesAnimal = 0;
    int carteEsprit = 0;

    int total() const {
        return arbres + montagnes + champs + batiments
             + rivieres + iles + cartesAnimal + carteEsprit;
    }
};

struct ResultatSolo {
    int score = 0;
    int etoilesScore = 0;
    int etoilesFace = 0;
    int etoilesNature = 0;
    int etoilesTotales = 0;
};

class CalculateurScore {
private:
    const PlateauPersonnel& plateau_;
    std::vector<CarteAnimal> cartesAnimaux_;
    CarteEsprit carteEsprit_;
    FacePlateau face_;

    std::set<Hex> champsVisites_;
    std::set<Hex> rivieresVisitees_;
    std::set<Hex> ilesVisitees_;
    std::set<Hex> groupesVisites_;

    bool avecCarteEsprit_;
    int calculerScoreCartesAnimal() const;

    const Case* getCase(const Hex& pos) const;

    bool estDansPlateau(const Hex& pos) const;
    bool estPile(const Hex& pos, const std::vector<Couleur>& couleurs) const;

    std::vector<Hex> getVoisins(const Hex& pos) const;

    int calculerScoreArbres(const Hex& pos);
    int calculerScoreMontagnes(const Hex& pos);
    int calculerScoreChamps(const Hex& pos);
    int calculerScoreBatiments(const Hex& pos);
    int calculerScoreRivieres(const Hex& pos);
    int calculerScoreEsprit(const Hex& pos);
    int calculerScoreEspritGroupe(const Hex& pos);

    std::vector<Hex> trouverChamp(const Hex& depart);
    std::vector<Hex> trouverRiviere(const Hex& depart);
    std::vector<Hex> trouverIle(const Hex& depart);
    std::vector<Hex> trouverGroupe(const Hex& depart, Couleur couleur);

    int distanceMinimaleDansRiviere(
        const Hex& depart,
        const Hex& arrivee,
        const std::set<Hex>& casesRiviere
    ) const;

    int scoreRiviereSelonLongueur(int longueur) const;

    int calculerEtoilesScoreSolo(int score) const;

public:
   CalculateurScore(
    const PlateauPersonnel& plateau,
    const std::vector<CarteAnimal>& cartesAnimaux,
    const CarteEsprit carteEsprit,
    FacePlateau face,
    bool avecCarteEsprit = true
);

    Score calculerScoreTotal();

    ResultatSolo calculerResultatSolo() const;
};

#endif
