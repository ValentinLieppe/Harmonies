#include "jeu.h"
#include <iostream>

int main() {
    std::string config = "(0,0,0)[2,2,3]";
    CaseRelative caseRel(config);
    std::cout << caseRel.getDq() << " " << caseRel.getDr() << " " << caseRel.getDs() << std::endl;
    std::cout << "Pile de jetons : ";
    for (const Jeton& jeton : caseRel.getPile()) {
        std::cout << jeton.getCouleur() << " ";
    }
    return 0;
}
