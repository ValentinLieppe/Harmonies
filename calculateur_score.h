#ifndef CALCULATEUR_SCORE_H
#define CALCULATEUR_SCORE_H

#include "plateau_personnel.h"
#include "carte_animal.h"
#include "hex.h"
#include <vector>
#include <set>
#include <map>

struct Score {
    int arbres = 0;
    int montagnes = 0;
    int champs = 0;
    int batiments = 0;
    int rivieres = 0;
    int iles = 0;
    int cartesAnimal = 0;

    int total() const {
        return arbres + montagnes + champs + batiments
             + rivieres + iles + cartesAnimal;
    }
};

class CalculateurScore {
private:
    const PlateauPersonnel& plateau_;
    std::vector<CarteAnimal> cartesAnimaux_;

    std::set<Hex> casesVisitees_;

    bool estDansPlateau(const Hex& position) const;
    std::vector<Hex> getVoisins(const Hex& position) const;

    std::vector<Hex> trouverGroupe(const Hex& depart);
    std::vector<std::vector<Hex>> trouverTousLesGroupes();

    int calculerScoreArbres();
    int calculerScoreMontagnes();
    int calculerScoreChamps();
    int calculerScoreBatiments();
    int calculerScoreRivieres();
    int calculerScoreIles();
    int calculerScoreCartesAnimal();

public:
    CalculateurScore(const PlateauPersonnel& plateau,
                     const std::vector<CarteAnimal>& cartesAnimaux);

    Score calculerScoreTotal();
};

#endif