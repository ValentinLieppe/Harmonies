#ifndef PLATEAU_CENTRAL_H
#define PLATEAU_CENTRAL_H

#include <vector>
#include <cstddef>
#include "groupe_jetons.h"

class PlateauCentral {
private:
    std::vector<GroupeJetons> groupesJetons_;

    PlateauCentral() = default;

public:
    PlateauCentral(const PlateauCentral&) = delete;
    PlateauCentral& operator=(const PlateauCentral&) = delete;

    static PlateauCentral& getInstance();

    const std::vector<GroupeJetons>& getGroupesJetons() const;
    std::vector<GroupeJetons>& getGroupesJetons();

    void ajouterGroupe(const GroupeJetons& groupe);
    std::size_t nombreGroupes() const;
    bool estVide() const;
};

#endif