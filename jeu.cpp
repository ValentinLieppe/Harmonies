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

/*
bool CubeAnimal::motifrespecte(const PlateauCentral& board, const Motif& motif, const Case& origin) const {
    for (const auto& h : motif.getCases()) {
        Case placed(h.getDq()+origin.getQ(), h.getDr()+origin.getQ(), h.getDs());
        

        if (board.find(placed) == board.end()) {
            return false;
        }
    }
    return true;
}

bool motifrespecte(const PlateauCentral& board, const Motif& motif, const Case& origin) const {
    for (const auto& c : motif.getCases()) {

        // convertir relatif → absolu
        Hex relative(c.getDq(), c.getDr(), -c.getDq() - c.getDr());
        Hex placed = relative + origin;

        auto it = board.find(placed);

        if (it == board.end()) {
            return false;
        }

        // vérifier couleur
        if (it->second.couleur != c.getCouleur()) {
            return false;
        }

        // vérifier hauteur
        if (it->second.hauteur != c.getHauteur()) {
            return false;
        }
    }

    return true;
}
 */
bool CubeAnimal::motifrespecté(const PlateauPersonnel& plateau,const Hex& origin) {
    for (const auto& c : motif_.getCases()) {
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
}
