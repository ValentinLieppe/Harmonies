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

std::size_t PlateauCentral::nombreGroupes() const {
    return groupesJetons_.size();
}

void PlateauCentral::ajouterGroupe(const GroupeJetons& groupe) {
    if(groupesJetons_.size() < 5)
        groupesJetons_.push_back(groupe);
    else {
        throw std::runtime_error(
            "Maximum de 5 groupes de jetons sur le plateau central atteint"
        );
    }
}


bool PlateauCentral::estVide() const {
    return groupesJetons_.empty();
}
