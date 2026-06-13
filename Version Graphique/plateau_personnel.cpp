//
//  plateau_personnel.cpp
//  Harmonies
//
//  Created by Valentin Lieppe on 15/05/2026.
//

#include "plateau_personnel.h"
#include <iostream>
#include <map>
#include <vector>
#include <algorithm>
#include <string>


void PlateauPersonnel::afficherPlateauPersonnelConsole() const {

    std::map<int, std::vector<const Case*>, std::greater<int>> lignes;

    for (const auto& pair : cases_) {
        const Case& c = pair.second;

        int q = c.getPosition().getQ();

        lignes[q].push_back(&c);
    }

    int minimum = std::min(lignes[0].size(), lignes[1].size());

    std::string barre ;
    for (int i = 0; i<=minimum ; i++) {
        barre += "----------";
    }
    barre += "-\n";

    std::cout << barre;
    // Affichage
    for (const auto& [r, vec] : lignes) {

        if (vec.size() == minimum)
            std::cout << "    ";
        
        std::string str = "|\n";
        std::string str2 = "";
        
        if (vec.size() == minimum) {
            str = str + "    |";
            str2 = str2 + "    |";
        }
        else {
            str = str + "|";
            str2 = str2 + "|";
        }
        
        for (const Case* c : vec) {
            int q = c->getPosition().getQ();
            int r = c->getPosition().getR();
            int s = c->getPosition().getS();

            printf("| %2d %2d %2d", q, r, s);

            size_t i =0;
            for(const Jeton jeton : c->getPileJetons()) {
                str += "  " + jeton.getInitiale();
                i+=1;
            }
            for(i;i<3;i++) {
                str = str + "   ";
            }
            str = str + "|";
            if(c->contientCube()) {
                str2 = str2 + "   Cube  |";
            }
            else {
                str2 += "         |";
            }
        }
        std::cout << str;
        std::cout << "\n";
        std::cout << str2;
        std::cout << "\n";
        std::cout << barre;
    } 


}

int PlateauPersonnel::compterCasesInoccupees() const {
    int compteur = 0;

    for (const auto& pair : cases_) {
        const Case& c = pair.second;

        if (c.getPileJetons().empty()) {
            compteur++;
        }
    }

    return compteur;
}

bool PlateauPersonnel::aDeuxCasesLibresOuMoins() const {
    return compterCasesInoccupees() <= 2;
}

