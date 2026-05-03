#include "jeton.h"

void GroupeJetons::ajouterJeton(const Jeton& jeton) {
    jetons_.push_back(jeton);
}

bool GroupeJetons::estVide() const {
    return jetons_.empty();
}

size_t GroupeJetons::nombreJetons() const {
        return jetons_.size();
}