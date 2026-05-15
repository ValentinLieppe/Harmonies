//
//  case.h
//  Harmonies
//
//  Created by Valentin Lieppe on 06/05/2026.
//
#ifndef CASE_H
#define CASE_H
#include "jeton.h"
#include "hex.h"

bool estUneCase(int q, int r, int s);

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

    bool placementJetonPossible(const Jeton& jeton) const;

    bool ajouterJeton(const Jeton& jeton);
    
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
            return Case(q_ + other.q_, r_ + other.r_, s_ + other.s_);
        }
};


#endif // CASE_H
