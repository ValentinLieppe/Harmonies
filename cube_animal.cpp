//
//  cube_animal.cpp
//  Harmonies
//
//  Created by Valentin Lieppe on 06/05/2026.
//

#include "hex.h"
#include "cube_animal.h"
#include "plateau_personnel.h"
#include "case.h"

bool CubeAnimal::motifRespecte(const PlateauPersonnel& plateau, const Motif& motif, const Hex& origin) {
    
    for (const auto& c : motif.getCases()) {
        int q = origin.getQ() + c.getDq();
        int r = origin.getR() + c.getDr();
        int s = -q - r;
        
        const Case* cp = plateau.trouverCase(q, r, s);
        
        if (!cp) return false;
        
        const auto& pilePlateau = cp->getPileJetons();
        const auto& pileMotif = c.getPile();
        
        if (pilePlateau.size() != pileMotif.size()) {
            return false;
        }
        
        for (size_t i = 0; i < pileMotif.size(); i++) {
            if (pilePlateau[i].getCouleur() != pileMotif[i].getCouleur()) {
                return false;
            }
        }
    }
    return true;
}

CaseRelative rotate60(const CaseRelative& c) {
    int q = c.getDq();
    int r = c.getDr();
    int s = c.getDs();

    int nq = -s;
    int nr = -q;
    int ns = -r;

    return CaseRelative(nq, nr, ns, c.getPile());
}

Motif rotateMotif60(const Motif& m) {
    std::vector<CaseRelative> newCases;

    for (const auto& c : m.getCases()) {
        newCases.push_back(rotate60(c));
    }

    return Motif(newCases);
}

bool CubeAnimal::motifRespecteOrientation(const PlateauPersonnel& plateau,const Hex& origin) {
    Motif m = motif_;

    for (int i = 0; i < 6; i++) {

        if (motifRespecte(plateau, m, origin)) {
            return true;
        }

        m = rotateMotif60(m); // rotation suivante
    }

    return false;
}
