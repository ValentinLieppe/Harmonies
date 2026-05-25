#ifndef CASE_H
#define CASE_H
#include "jeton.h"
#include "hex.h"
#include <algorithm>

bool estUneCase(int q, int r, int s);

class Case: public Hex{
private:
    std::vector<Jeton> pileJetons_;

public:
    Case(int q = 0, int r = 0, int s = 0) : Hex(q, r, s) {
        if(!estUneCase(q, r, s)) {
            throw std::invalid_argument("Coordonnées invalides");
        }
    }
    
    const std::vector<Jeton>& getPileJetons() const {
        return pileJetons_;
    }

    bool ajouterJeton(const Jeton& jeton);

    bool estVide() const {
        return pileJetons_.empty();
    }

    size_t hauteurPile() const {
        return pileJetons_.size();
    }

    bool placementJetonPossible(const Jeton& jeton) const;
};


#endif // CASE_H
