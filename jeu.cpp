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

CarteAnimal PiocheAnimal::piocher() {
    if (cartes_.empty()) {
        throw std::runtime_error("La pioche est vide ! Impossible de piocher une carte.");
    }
    // Recuperation du dernier element de la pioche
    CarteAnimal carte = cartes_.back();

    // Suppression de la carte de la pioche
    cartes_.pop_back();

    return carte;
}

}