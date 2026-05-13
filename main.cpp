#include "jeu.h"
#include <iostream>

int main() {
    std::string config = "ecureuil;1;15,9,4;(0,0,0)[6,5]&(-1,0,1)[2,2,3]";
    CarteAnimal carte(config);
    std::cout << "Nom de la carte : " << carte.getNom() << std::endl;
    std::cout << "Cases du motif :" << std::endl;
    for (const auto& caseRel : carte.getMotif().getCases()) {
        std::cout << caseRel.getDq() << " " << caseRel.getDr() << " " << caseRel.getDs() << std::endl;
        std::cout << "Pile de jetons : ";
        for (const Jeton& jeton : caseRel.getPile()) {
            std::cout << jeton.getCouleur() << " ";
        }
        std::cout << std::endl;
    }
    return 0;
}
