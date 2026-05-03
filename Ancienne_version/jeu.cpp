#include "jeu.h"

namespace harmonie {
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

bool CubeAnimal::estPlace() const {
    // On considère que le CubeAnimal n'est pas placé si ses coordonnées sont toutes à zéro
    return !(emplacement_.q == -5 && emplacement_.r == -5 && emplacement_.s == -5);
}

//Reste à vérifier les rotations
bool CubeAnimal::motifrespecté(const PlateauPersonnel& plateau, const Motif& motif, const Hex& origin) {
    
    for (const auto& c : motif.getCases()) {
        int q = origin.q + c.getDq();
        int r = origin.r + c.getDr();
        int s = -q - r;
        
        const Case* cp = plateau.trouverCase(q, r, s);
        
        if (!cp) return false;
        
        const auto& pilePlateau = cp->getPileJetons();
        const auto& pileMotif = c.getPile();
        
        if (pilePlateau.size() != pileMotif.size()) {
            return false;
        }
        
        for (size_t i = 0; i < pileMotif.size(); i++) {
            if (pilePlateau[i].getCouleur() != pileMotif[i]) {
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

    return CaseRelative(nq, nr, c.getPile());
}


Motif rotateMotif60(const Motif& m) {
    std::vector<CaseRelative> newCases;

    for (const auto& c : m.getCases()) {
        newCases.push_back(rotate60(c));
    }

    return Motif(newCases);
}

bool CubeAnimal::motifrespectétouteorientation(const PlateauPersonnel& plateau,const Hex& origin) {
    Motif m = motif_;

    for (int i = 0; i < 6; i++) {

        if (motifrespecté(plateau, m, origin)) {
            return true;
        }

        m = rotateMotif60(m); // rotation suivante
    }

    return false;
}

CarteAnimal PiocheAnimal::piocher() {
    if (cartes_.empty()) {
        throw std::out_of_range("La pioche est vide ! Impossible de piocher une carte.");
    }
    // Recuperation du dernier element de la pioche
    CarteAnimal carte = cartes_.back();

    // Suppression de la carte de la pioche
    cartes_.pop_back();

    return carte;
}

}