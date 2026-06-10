#include <iostream>
#include "case.h"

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
