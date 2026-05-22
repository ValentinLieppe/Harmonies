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

    std::map<int, std::vector<const Case*>> lignes;

    for (const auto& pair : cases_) {
        const Case& c = pair.second;

        int q = c.getPosition().getQ();
        int r = c.getPosition().getR();

        lignes[q].push_back(&c);
    }

    // Tri des cases selon q
    for (auto& [r, vec] : lignes) {
        std::sort(vec.begin(), vec.end(),
                  [](const Case* a, const Case* b) {
            return a->getPosition().getQ()
                 < b->getPosition().getQ();
        });
    }
    std::cout << "--------------------------------------------------\n";
    // Affichage
    for (const auto& [r, vec] : lignes) {

        if (vec.size() == 4)
            std::cout << "    ";
        
        std::string str = "|\n";
        if (vec.size() == 4)
            str = str + "    |";
        else
            str = str + "|";
        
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
            
            
        }
        std::cout << str;
        std::cout << "\n";
        std::cout << "---------------------------------------------------\n";
    }


}
