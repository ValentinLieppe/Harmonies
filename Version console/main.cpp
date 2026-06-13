#include "jeu.h"
#include <iostream>

#include "include/json.hpp"
using json = nlohmann::json;
#include <fstream>

int main() {
    std::cout << "--- Bienvenue dans Harmonies (version console) ! ---\n";

    Jeu& jeu = Jeu::getInstance();

    char choix;

    std::cout << "\n1. Nouvelle partie\n";
    std::cout << "2. Reprendre la partie sauvegardee\n";
    std::cout << "Choix : ";
    std::cin >> choix;

    if (choix == '2') {
        jeu.reprendrePartie();
    } else {
        jeu.initialisationPlateauPersonnel();

        jeu.initialisationDesJoueurs();

    jeu.demanderUtilisationCartesEsprit();
    
    if (jeu.avecCartesEsprit()) {
        jeu.chargerCartesEsprit("data/cartes_esprit.json");
        jeu.distribuerCartesEsprit();
    }

        if (jeu.getNombreJoueurs() != 1)
            jeu.ordreJoueurs();

        jeu.getSac().initialiser();

        std::ifstream fichier("data/cartes_animal.json");

        if (!fichier) {
            std::cerr << "Erreur : le fichier data/cartes_animal.json est introuvable ou illisible." << std::endl;
            return 1;
        }

        json data;
        fichier >> data;

        jeu.getPiocheAnimaux().initialiserJSON(data["cartes"]);

        int nbGroupes = jeu.estModeSolo() ? 3 : 5;
        int nbCartes = jeu.estModeSolo() ? 3 : 5;

        for (int i = 0; i < nbGroupes; i++) {
            jeu.getPlateauCentral().ajouterGroupe(
                jeu.getSac().piocher()
            );
        }

        for (int i = 0; i < nbCartes; i++) {
            jeu.piocherCarteAnimal();
        }
    }

    std::cout << "\nLa partie commence !\n";

    bool enCours = true;
    int tour = 1;

while (enCours) {
        std::cout << "\n--- Tour " << tour << " ---\n";

        for (size_t i = jeu.getJoueurCourant(); i < jeu.getJoueurs().size(); ++i) {
            Joueur& joueur = jeu.getJoueurs()[i];

            jeu.setJoueurCourant(i);

            std::cout << "C'est au tour de " << joueur.getNom() << " !\n";
            joueur.getPlateau().afficherPlateauPersonnelConsole();

            if (jeu.demanderSauvegardeEtQuitter(joueur)) {
                enCours = false;
                break;
            }

            jeu.jouerTour(joueur);

            if (jeu.conditionFinPartie()) {
                enCours = false;
                break;
            }
        }

        jeu.setJoueurCourant(0);

        if (enCours) {
            ++tour;
        }
    }
    jeu.afficherScoresFinaux();

    std::cout << "\nMerci d'avoir joué !\n";
    return 0;
}
