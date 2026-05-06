//
//  plateau_personnel.h
//  Harmonies
//
//  Created by Valentin Lieppe on 06/05/2026.
//
#ifndef PLATEAU_PERSONNEL_H
#define PLATEAU_PERSONNEL_H

#include <map>
#include "case.h"

class PlateauPersonnel {
private:
    std::map<Hex, Case> cases_;
public:
    PlateauPersonnel() = default;

    void ajouterCase(const Case& c) {
        cases_[c.getPosition()] = c;
    }

    const Case* trouverCase(int q, int r, int s) const {
        auto it = cases_.find(Hex(q,r,s));
        if (it == cases_.end()) return nullptr;
        return &it->second;
    }

    const std::map<Hex, Case>& getCases() const {
        return cases_;
    }
};
#endif
