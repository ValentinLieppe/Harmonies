#include "jeu.h"
#include <iostream>

int main() {
    std::cout << "--- Bienvenue dans Harmonies (version console) ! ---\n";
    Jeu& jeu = Jeu::getInstance();
    jeu.initialisationDesJoueurs();
    jeu.ordreJoueurs();
    std::cout << "\nLa partie commence !\n";

    bool enCours = true;
    int tour = 1;
    while (enCours) {
        std::cout << "\n--- Tour " << tour << " ---\n";
        for (const auto& joueur : jeu.getJoueurs()) {
            std::cout << "C'est au tour de " << joueur.getNom() << " !\n";
            // à ajouter les actions liés aux tours etc
        }

        std::cout << "Voulez-vous continuer la partie ? (o/n) : ";
        char reponse;
        std::cin >> reponse;
        if (reponse == 'n' || reponse == 'N') {
            enCours = false;
        } else {
            ++tour;
        }
    }

    std::cout << "\nMerci d'avoir joué !\n";
    return 0;
}
