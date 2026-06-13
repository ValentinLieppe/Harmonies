//
//  plateau_personnel.h
//  Harmonies
//
//  Created by Valentin Lieppe on 06/05/2026.
//
#ifndef PLATEAU_PERSONNEL_H
#define PLATEAU_PERSONNEL_H

#include <map>
#include <vector>
#include <tuple>
#include <stdexcept>
#include "case.h"

class PlateauPersonnel {
private:
    std::map<Hex, Case> cases_;
public:
    PlateauPersonnel() = default;
    PlateauPersonnel(char typePlateau) {
        std::vector<std::tuple<int,int,int>> coords;
        if (typePlateau=='A') {
            coords = {
                {2,-3,1}, {2,-2,0}, {2,-1,-1}, {2,0,-2}, {2,1,-3},
                {1,-2,1}, {1,-1,0}, {1,0,-1}, {1,1,-2},
                {0,-2,2}, {0,-1,1}, {0,0,0}, {0,1,-1}, {0,2,-2},
                {-1,-1,2}, {-1,0,1}, {-1,1,0}, {-1,2,-1},
                {-2,-1,3}, {-2,0,2}, {-2,1,1}, {-2,2,0}, {-2,3,-1}
            };
        } else if (typePlateau=='B') {
            coords = {
                {3,-3,0}, {3,-2,-1}, {3,-1,-2}, {3,0,-3},
                {2,-2,0}, {2,-1,-1}, {2,0,-2},
                {1,-2,1}, {1,-1,0}, {1,0,-1}, {1,1,-2},
                {0,-1,1}, {0,0,0}, {0,1,-1},
                {-1,-1,2}, {-1,0,1}, {-1,1,0}, {-1,2,-1},
                {-2,0,2}, {-2,1,1}, {-2,2,0},
                {-3,0,3}, {-3,1,2}, {-3,2,1}, {-3,3,0}
            };
        } else {
            throw std::invalid_argument("Le type du plateau est invalide.");
        }

        for (const auto& [q, r, s] : coords) {

            Hex hex(q, r, s);

            cases_.insert({
                hex,
                Case(q, r, s)
            });
        }
    }

    void ajouterCase(const Case& c) {
        cases_[c.getPosition()] = c;
    }

    const Case* trouverCase(int q, int r, int s) const {
        auto it = cases_.find(Hex(q,r,s));
        if (it == cases_.end()) return nullptr;
        return &it->second;
    }

    Case* trouverCase(int q, int r, int s) {
    auto it = cases_.find(Hex(q, r, s));

    if (it == cases_.end()) {
        return nullptr;
    }

    return &it->second;
}

    const std::map<Hex, Case>& getCases() const {
        return cases_;
    }
    
    void afficherPlateauPersonnelConsole() const;

    int compterCasesInoccupees() const;

    bool aDeuxCasesLibresOuMoins() const; 
};
#endif
