#include "plateau_central.h"

PlateauCentral& PlateauCentral::getInstance() {
    static PlateauCentral instance;
    return instance;
}

const std::vector<GroupeJetons>& PlateauCentral::getGroupesJetons() const {
    return groupesJetons_;
}

std::vector<GroupeJetons>& PlateauCentral::getGroupesJetons() {
    return groupesJetons_;
}

void PlateauCentral::ajouterGroupe(const GroupeJetons& groupe) {
    groupesJetons_.push_back(groupe);
}

std::size_t PlateauCentral::nombreGroupes() const {
    return groupesJetons_.size();
}

bool PlateauCentral::estVide() const {
    return groupesJetons_.empty();
}