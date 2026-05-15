//
//  case.cpp
//  Harmonies
//
//  Created by Valentin Lieppe on 06/05/2026.
//

#include "case.h"
#include <iostream>
#include <vector>
#include <tuple>
#include <algorithm>

bool estUneCase(int q, int r, int s) {
    std::vector<std::tuple<int,int,int>> coords = {
        {-2,-1,3}, {-2,0,2}, {-2,1,1}, {-2,2,0}, {-2,3,-1},
        {-1,-1,2}, {-1,0,1}, {-1,1,0}, {-1,2,-1},
        {0,-2,2}, {0,-1,1}, {0,0,0}, {0,1,-1}, {0,2,-2},
        {1,-2,1}, {1,-1,0}, {1,0,-1}, {1,1,-2},
        {2,-3,1}, {2,-2,0}, {2,-1,-1}, {2,0,-2}, {2,1,-3}
    };
    return std::find(coords.begin(), coords.end(),
                     std::make_tuple(q,r,s)) != coords.end();
}

bool Case::placementJetonPossible(const Jeton& jeton) const {
    if (pileJetons_.empty()) {
        return true;
    }

    const std::vector<Jeton>& pile = pileJetons_;

    Couleur premier = pile[0].getCouleur();
    Couleur nouveau = jeton.getCouleur();

    size_t taille = pile.size();

    if (premier == Couleur::Gris) {

        if (taille >= 3) {
            return false;
        }

        if (taille == 1) {
            return (nouveau == Couleur::Gris ||
                    nouveau == Couleur::Rouge);
        }

        if (taille == 2) {
            return (pile[1].getCouleur() == Couleur::Gris &&
                    nouveau == Couleur::Gris);
        }

        return false;
    }

    if (premier == Couleur::Rouge) {

        if (taille >= 2) {
            return false;
        }

        return (nouveau == Couleur::Rouge);
    }

    if (premier == Couleur::Marron) {

        if (taille >= 3) {
            return false;
        }

        if (taille == 1) {

            return (nouveau == Couleur::Marron ||
                    nouveau == Couleur::Vert ||
                    nouveau == Couleur::Rouge);
        }

        if (taille == 2) {

            if (pile[1].getCouleur() == Couleur::Marron &&
                nouveau == Couleur::Vert) {
                return true;
            }

            return false;
        }

        return false;
    }

    if (premier == Couleur::Vert ||
        premier == Couleur::Bleu ||
        premier == Couleur::Jaune) {

        return false;
        }

    return false;
}

bool Case::ajouterJeton(const Jeton& jeton) {
    if (!placementJetonPossible(jeton)) {
        return false;
    }
    pileJetons_.push_back(jeton);
    return true;
}
