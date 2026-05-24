#include "jeu.h"
#include "include/json.hpp"
#include <iostream>
#include <fstream>

int main() {
    /*
    std::cout << "--- Bienvenue dans Harmonies (version console) ! ---\n";
    Jeu& jeu = Jeu::getInstance();
    jeu.initialisationDesJoueurs();
    if(jeu.getNombreJoueurs() !=1)
        jeu.ordreJoueurs();
    jeu.getSac().initialiser();
    for(auto i = 0;i<5;i++) {
        jeu.getPlateauCentral().ajouterGroupe((jeu.getSac().piocher()));
    }
    std::cout << "\nLa partie commence !\n";

    bool enCours = true;
    int tour = 1;
    while (enCours) {
        std::cout << "\n--- Tour " << tour << " ---\n";
        for (const auto& joueur : jeu.getJoueurs()) {
            std::cout << "C'est au tour de " << joueur.getNom() << " !\n";
            joueur.getPlateau().afficherPlateauPersonnelConsole();
            jeu.jouerTour(const_cast<Joueur&>(joueur));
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
    */
    std::cout << "\nMerci d'avoir joué !\n";

    std::ifstream f("data/cartes_animal.json");
    json data = json::parse(f);
    CarteAnimal carte(data["cartes"][0]);
    std::cout << "Carte : " << carte.getNom() << "\n";


    return 0;
}