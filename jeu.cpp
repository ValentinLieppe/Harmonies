#include "jeu.h"
#include "calculateur_score.h"
#include <unordered_set>
#include <fstream>
#include "include/json.hpp"
#include <algorithm>
#include <random>

using json = nlohmann::json;

void Jeu::initialiser(const std::vector<Joueur>& joueurs,
                      const std::vector<CarteAnimal>& cartesAnimauxVisibles) {
    joueurs_ = joueurs;
    cartesAnimauxVisibles_ = cartesAnimauxVisibles;
}

const std::vector<Joueur>& Jeu::getJoueurs() const {
    return joueurs_;
}

std::vector<Joueur>& Jeu::getJoueurs() {
    return joueurs_;
}

PlateauCentral& Jeu::getPlateauCentral() {
    return plateauCentral_;
}

const PlateauCentral& Jeu::getPlateauCentral() const {
    return plateauCentral_;
}

Sac& Jeu::getSac() {
    return sac_;
}

const Sac& Jeu::getSac() const {
    return sac_;
}

PiocheAnimal& Jeu::getPiocheAnimaux() {
    return piocheAnimaux_;
}

const PiocheAnimal& Jeu::getPiocheAnimaux() const {
    return piocheAnimaux_;
}

const std::vector<CarteAnimal>& Jeu::getCartesAnimauxVisibles() const {
    return cartesAnimauxVisibles_;
}

std::vector<CarteAnimal>& Jeu::getCartesAnimauxVisibles() {
    return cartesAnimauxVisibles_;
}

void Jeu::ajouterJoueur(const Joueur& joueur) {
    joueurs_.push_back(joueur);
}

void Jeu::ajouterCarteVisible(const CarteAnimal& carte) {
    cartesAnimauxVisibles_.push_back(carte);
}

size_t Jeu::getNombreJoueurs() const {
    return joueurs_.size();
}

void Jeu::initialisationPlateauPersonnel() {
    char reponse;
    std::cout << "\nQuel plateau voulez-vous utiliser ? (A ou B) \n";
    std::cout << "Pour vos premieres parties, nous vous conseillons de prendre le plateau A. \n";
    std::cout << "Choix : ";
    std::cin >> reponse;

    if (!std::cin || (reponse!='A' && reponse!='B')) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); //skip bad input
        std::cout << "Nom de plateau invalide. Veuillez choisir A ou B.\n";
        initialisationPlateauPersonnel();
    } else {
        typePlateauPersonnel_ = reponse;
    }
}

void Jeu::initialisationDesJoueurs() {
    /* Cette méthode demande le nombre de joueurs, et ensuite demande leur nom.*/

    // Demande du nombre de joueurs
    size_t nombre_joueurs_voulus = 0;
    std::cout << "\nCombien de joueurs vont participer ? (min:1 | max:4) : ";
    std::cin >> nombre_joueurs_voulus;
    if (!std::cin && (nombre_joueurs_voulus < 1 || nombre_joueurs_voulus > 4)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); //skip bad input
        std::cout << "Nombre de joueurs invalide. Veuillez entrer un nombre entre 1 et 4." << std::endl;
        initialisationDesJoueurs();
        return;
    }

    // Demande des noms des joueurs
    std::string nom;
    std::cout << "\nJe vous prie d'entrer le nom des joueurs de gauche vers la droite. (" << nombre_joueurs_voulus << " joueurs)" << std::endl;
    joueurs_.clear();

    while (nombre_joueurs_voulus != 0) {
        std::cout << "Entrez le nom du joueur " << this->getNombreJoueurs() + 1 << " : ";
        std::cin >> nom;
        // Ajout du joueur à la liste des joueurs
        joueurs_.push_back(Joueur(nom, PlateauPersonnel(typePlateauPersonnel_)));
        nombre_joueurs_voulus--;
    }
    // Vérification que les joueurs n'ont pas le même nom
    std::unordered_set<std::string> seen;
    for (const auto& joueur : joueurs_) {
        if (!seen.insert(joueur.getNom()).second) {
            std::cout << "Deux joueurs ne peuvent pas avoir le même nom. Recommencez l'inscription." << std::endl;
            initialisationDesJoueurs();
            return;
        }
    }
    modeSolo_ = (joueurs_.size() == 1);
}

void Jeu::ordreJoueurs() {
    // cette fonction va permettre de déterminer l'ordre des joueurs en fonction de la question suivante :
    // "Qui est le dernier d'entre vous à avoir vu un beau paysage ?"
    // et reordonne le vector ordre pour avoir les joueurs dans le bon ordre de jeu
    std::cout << "\nQui est le dernier d'entre vous à avoir vu un beau paysage ? (Entrez le nom du joueur) : ";
    std::string nom;
    std::cin >> nom;

    int indice = 0;

    for (int i = 0; i < this->getNombreJoueurs(); i++) {
        if (this->getJoueurs()[i].getNom() == nom) {
            indice = i;
        }
    }

    std::rotate(joueurs_.begin(), joueurs_.begin() + indice, joueurs_.end());
}

void Jeu::jouerTour(Joueur& joueur) {
    
    std::cout << "\n===== Tour de " << joueur.getNom() << " =====\n";
    
    // affichage plateau central
    std::cout << "\nGroupes disponibles :\n";
    
    const auto& groupes = plateauCentral_.getGroupesJetons();
    
    for (size_t i = 0; i < groupes.size(); ++i) {
        std::cout << i << " : ";
        
        for (const auto& jeton : groupes[i].getJetons()) {
            std::cout << jeton << " ";
        }
        
        std::cout << "\n";
    }
    
    // joueur choisit un groupe de jeton à piocher (action obligatoire)
    
    int choixGroupe;
    
    do {
        std::cout << "\nChoisissez un groupe de jetons : ";
        std::cin >> choixGroupe;
    }
    while (choixGroupe < 0 || choixGroupe >= groupes.size());
    
    GroupeJetons groupeChoisi = groupes[choixGroupe];
    
    // joueur place les jetons
    
    
    std::vector<Jeton> jetonsRestants = groupeChoisi.getJetons();

    while (!jetonsRestants.empty()) {
        std::cout << "\nJetons restants a placer :\n";

        for (size_t i = 0; i < jetonsRestants.size(); ++i) {
            std::cout << i << " : " << jetonsRestants[i] << "\n";
        }

        int choixJeton;

        do {
            std::cout << "\nChoisissez le jeton a placer : ";
            std::cin >> choixJeton;

            if (choixJeton < 0 || choixJeton >= jetonsRestants.size()) {
                std::cout << "Choix invalide. Reessayez.\n";
            }

        } while (choixJeton < 0 || choixJeton >= jetonsRestants.size());

        Jeton jetonChoisi = jetonsRestants[choixJeton];

        bool placementValide = false;

        while (!placementValide) {
            int q, r, s;

            std::cout << "\nPlacement du jeton " << jetonChoisi << "\n";
            std::cout << "Coord q r s : ";
            std::cin >> q >> r >> s;

            PlateauPersonnel& plateau = joueur.getPlateau();

            Case* caseModifiable = plateau.trouverCase(q, r, s);

            if (caseModifiable == nullptr) {
                std::cout << "Erreur : cette case n'existe pas sur le plateau. Reessayez.\n";
            } else {
                try {
                    caseModifiable->ajouterJeton(jetonChoisi);
                    placementValide = true;
                } catch (const std::exception& e) {
                    std::cout << "Placement impossible : " << e.what() << "\n";
                    std::cout << "Veuillez choisir une autre case.\n";
                }
            }
        }

        jetonsRestants.erase(jetonsRestants.begin() + choixJeton);
    }
    
        
    std::cout << "\nCartes animales actives :\n";
    const auto& cartesActives = joueur.getCartesActives();
    if (cartesActives.empty()) {
        std::cout << "Aucune carte animale active.\n";
    } else {
        for (const auto& carte : cartesActives) {
            std::cout << "- " << carte.getNom() << " : "
                      << carte.nbCubesPoses() << " cube(s) placé(s) sur "
                      << carte.getNbCubes() << " requis\n";
        }
    }

    std::cout << "\nCarte Esprit : "
          << joueur.getCarteEsprit().getNom();

    if (joueur.getCarteEsprit().estCompletee()) {
        std::cout << " (cube deja pose)\n";
    } else {
        std::cout << " (cube non pose)\n";
    }

        
    //piocher carte animal
    bool carteAnimalPrise = false;
    char prendreCarte;

    std::cout << "\nVoulez-vous prendre une carte animal ? (o/n) : ";
    std::cin >> prendreCarte;

    if (prendreCarte == 'o' || prendreCarte == 'O') {

    if (joueur.peutPrendreCarte() &&
       !cartesAnimauxVisibles_.empty()) {

            std::cout << "\nCartes disponibles :\n";

            for (size_t i = 0; i < cartesAnimauxVisibles_.size(); ++i) {
                std::cout << i << " : " << cartesAnimauxVisibles_[i] << "\n";
            }

            int choixCarte;

            std::cout << " \nChoix : ";
            std::cin >> choixCarte;

            if (choixCarte >= 0 &&
                choixCarte < cartesAnimauxVisibles_.size()) {

                joueur.ajouterCarteActive(cartesAnimauxVisibles_[choixCarte]);
                carteAnimalPrise = true;

                cartesAnimauxVisibles_.erase(cartesAnimauxVisibles_.begin() + choixCarte);

                if (!piocheAnimaux_.estVide()) {
                    cartesAnimauxVisibles_.push_back(piocheAnimaux_.piocher());
                }
            }
        }
        else {
            std::cout << "\nIl n'y a aucune carte animal disponible\n";
        }
    }

    // --- Placement d'un cube sur carte animale ---
    while (true) {
        char poserCube;
        std::cout << "\nVoulez-vous poser un cube sur une de vos cartes animales actives ? (o/n) : ";
        std::cin >> poserCube;
        if (poserCube != 'o' && poserCube != 'O') {
            break;
        }
        const auto& cartesActives = joueur.getCartesActives();
        if (cartesActives.empty()) {
            std::cout << "Vous n'avez pas de carte animale active.\n";
            break;
        }
        std::cout << "\nQuelle carte animale ?\n";
        for (size_t i = 0; i < cartesActives.size(); ++i) {
            std::cout << i << " : " << cartesActives[i].getNom() << " (" << cartesActives[i].nbCubesPoses() << "/" << cartesActives[i].getNbCubes() << ")\n";
        }
        int choixCarte;
        std::cout << "Choix : ";
        std::cin >> choixCarte;
        if (choixCarte < 0 || choixCarte >= static_cast<int>(cartesActives.size())) {
            std::cout << "Choix invalide.\n";
            continue;
        }
        CarteAnimal& carte = joueur.getCartesActives()[choixCarte];
        auto& cubes = carte.getCubes();
        size_t idxCube = -1;
        for (size_t i = 0; i < cubes.size(); ++i) {
            if (!cubes[i].estPlace()) {
                idxCube = i;
                break;
            }
        }
        if (idxCube == -1) {
            std::cout << "Tous les cubes de cette carte sont déjà placés.\n";
            continue;
        }
        int q, r, s;
        std::cout << "Entrez la position q r s où vous voulez poser le cube : ";
        std::cin >> q >> r >> s;
        PlateauPersonnel& plateau = joueur.getPlateau();
        Hex pos(q, r, s);
        
        Case* caseCube = plateau.trouverCase(q, r, s);

        if (caseCube == nullptr) {
            std::cout << "Cette case n'existe pas.\n";
            continue;
        }
        
        if (caseCube->contientCube()) {
            std::cout << "Un cube est déjà posé à cette position...\n";
            continue;
        }
        
        if (cubes[idxCube].motifRespecteOrientation(plateau, pos)) {
            cubes[idxCube].setEmplacement(pos);
            carte.CubePose();
            caseCube->poserCube();
            std::cout << "Cube posé de la carte " << carte.getNom() << " posé à la position (" << q << ", " << r << ", " << s << ").\n";

            if (carte.estCompletee()) {
                std::cout << "La carte " << carte.getNom() << " est complétée !\n";
                joueur.completerCarte(carte);
            }
        } else {
            std::cout << "Motif non respecté à cette position.\n";
            continue;
        }
    }

    if (!joueur.getCarteEsprit().estCompletee()) {
        char poserEsprit;

        std::cout << "\nVoulez-vous poser votre cube Esprit ? (o/n) : ";
        std::cin >> poserEsprit;

        if (poserEsprit == 'o' || poserEsprit == 'O') {
            int q, r, s;

            std::cout << "Entrez la position q r s où vous voulez poser le cube Esprit : ";
            std::cin >> q >> r >> s;

            PlateauPersonnel& plateau = joueur.getPlateau();
            Hex pos(q, r, s);

            Case* caseCube = plateau.trouverCase(q, r, s);

            if (caseCube == nullptr) {
                std::cout << "Cette case n'existe pas.\n";
            }
            else if (caseCube->contientCube()) {
                std::cout << "Un cube est déjà posé à cette position.\n";
            }
            else if (joueur.getCarteEsprit().getCube().motifRespecteOrientation(plateau, pos)) {
                joueur.getCarteEsprit().getCube().placer(pos);
                caseCube->poserCube();

                std::cout << "Cube Esprit pose sur la carte "
                        << joueur.getCarteEsprit().getNom()
                        << " en (" << q << ", " << r << ", " << s << ").\n";
            }
            else {
                std::cout << "Motif Esprit non respecte a cette position.\n";
            }
        }
    }

    plateauCentral_.getGroupesJetons().erase(plateauCentral_.getGroupesJetons().begin() + choixGroupe);

    if (modeSolo_) {

        gererFinTourSolo(carteAnimalPrise);

    }
    else {

        if (!sac_.estVide()) {

            try {
                plateauCentral_.ajouterGroupe(
                    sac_.piocher()
                );
            }
            catch (...) {
            }
        }
    }
}



void Jeu::piocherCarteAnimal() {
    if (!piocheAnimaux_.estVide()) {
        CarteAnimal carte = piocheAnimaux_.piocher();
        cartesAnimauxVisibles_.push_back(carte);
    } else {
        std::cout << "Pioche de cartes animaux vide : aucune carte à piocher." << std::endl;
    }
}

void Jeu::chargerCartesEsprit(const std::string& chemin) {
    std::ifstream fichier(chemin);

    if (!fichier) {
        throw std::runtime_error("Impossible d'ouvrir le fichier des cartes Esprit : " + chemin);
    }

    json data;
    fichier >> data;

    cartesEsprit_.clear();

    for (const auto& carteJson : data["cartes"]) {
        cartesEsprit_.emplace_back(CarteEsprit(carteJson));
    }

    std::random_device rd;
    std::mt19937 g(rd());
    std::shuffle(cartesEsprit_.begin(), cartesEsprit_.end(), g);
}
void Jeu::distribuerCartesEsprit() {
    if (cartesEsprit_.size() < joueurs_.size() * 2) {
        throw std::runtime_error("Pas assez de cartes Esprit.");
    }

    for (Joueur& joueur : joueurs_) {
        CarteEsprit carte1 = cartesEsprit_.back();
        cartesEsprit_.pop_back();

        CarteEsprit carte2 = cartesEsprit_.back();
        cartesEsprit_.pop_back();

        std::cout << "\n" << joueur.getNom()
                  << ", vous avez choisi deux cartes esprits dans la pioche, choisissez votre carte Esprit (0 ou 1) :\n";

        int choix;
        do {
            std::cout << "Choix : ";
            std::cin >> choix;
            if (!std::cin){
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); //skip bad input
                choix=2;
            }
        } while (choix != 0 && choix != 1);

        if (choix == 0) {
            joueur.setCarteEsprit(carte1);
        } else {
            joueur.setCarteEsprit(carte2);
        }

        std::cout << "Carte Esprit choisie : "
                  << joueur.getCarteEsprit().getNom()
                  << "\n";
    }
}

bool Jeu::conditionFinPartie() const {
    if (sac_.estVide()) {
        std::cout << "\nFin de partie : le sac est vide.\n";
        return true;
    }

    for (const Joueur& joueur : joueurs_) {
        if (joueur.getPlateau().aDeuxCasesLibresOuMoins()) {
            std::cout << "\nFin de partie : "
                      << joueur.getNom()
                      << " a 2 cases libres ou moins.\n";
            return true;
        }
    }

    return false;
}

void Jeu::sauvegarderPartie() const {
    json sauvegarde;

    sauvegarde["joueurs"] = json::array();
    sauvegarde["typePlateauPersonnel"] = std::string(1, typePlateauPersonnel_);
    sauvegarde["joueurCourant"] = joueurCourant_;
    sauvegarde["avecCartesEsprit"] = avecCartesEsprit_;

    for (const Joueur& joueur : joueurs_) {
        json joueurJson;

    joueurJson["nom"] = joueur.getNom();

    joueurJson["carteEsprit"] = joueur.getCarteEsprit().getNom();

    joueurJson["cubeEspritPose"] = joueur.getCarteEsprit().estCompletee();

    if (joueur.getCarteEsprit().estCompletee()) {
        Hex pos = joueur.getCarteEsprit().getCube().getEmplacement();

        joueurJson["cubeEspritQ"] = pos.getQ();
        joueurJson["cubeEspritR"] = pos.getR();
        joueurJson["cubeEspritS"] = pos.getS();
    }

    joueurJson["plateau"] = json::array();
    joueurJson["cartesActives"] = json::array();

        for (const CarteAnimal& carte : joueur.getCartesActives()) {
            joueurJson["cartesActives"].push_back(carte.getNom());
        }

        for (const auto& pair : joueur.getPlateau().getCases()) {
            const Hex& position = pair.first;
            const Case& casePlateau = pair.second;

            json caseJson;

            caseJson["q"] = position.getQ();
            caseJson["r"] = position.getR();
            caseJson["s"] = position.getS();

            caseJson["jetons"] = json::array();

            for (const Jeton& jeton : casePlateau.getPileJetons()) {
                caseJson["jetons"].push_back(
                    static_cast<int>(jeton.getCouleur())
                );
            }

            joueurJson["plateau"].push_back(caseJson);
        }

        sauvegarde["joueurs"].push_back(joueurJson);
    }

    sauvegarde["sac"] = json::array();

    for (const Jeton& jeton : sac_.getJetons()) {
        sauvegarde["sac"].push_back(
            static_cast<int>(jeton.getCouleur())
        );
    }

    sauvegarde["plateauCentral"] = json::array();
    sauvegarde["cartesAnimauxVisibles"] = json::array();

    for (const CarteAnimal& carte : cartesAnimauxVisibles_) {
        sauvegarde["cartesAnimauxVisibles"].push_back(carte.getNom());
    }

    for (const GroupeJetons& groupe : plateauCentral_.getGroupesJetons()) {
        json groupeJson = json::array();

        for (const Jeton& jeton : groupe.getJetons()) {
            groupeJson.push_back(
                static_cast<int>(jeton.getCouleur())
            );
        }

        sauvegarde["plateauCentral"].push_back(groupeJson);
    }

    std::ofstream fichier("sauvegarde_partie.json");

    if (!fichier) {
        std::cerr << "Erreur : impossible de créer le fichier de sauvegarde.\n";
        return;
    }

    fichier << sauvegarde.dump(4);

    std::cout << "\nPartie sauvegardée dans sauvegarde_partie.json\n";
}

bool Jeu::demanderSauvegardeEtQuitter(const Joueur& joueur) const {
    char reponse;

    std::cout << "\n" << joueur.getNom()
              << ", voulez-vous sauvegarder et quitter ? (o/n) : ";
    std::cin >> reponse;

    if (reponse == 'o' || reponse == 'O') {
        sauvegarderPartie();
        return true;
    }

    return false;
}

void Jeu::reprendrePartie() {
    std::ifstream fichier("sauvegarde_partie.json");

    if (!fichier) {
        std::cerr << "Aucune sauvegarde trouvée.\n";
        return;
    }

    json sauvegarde;
    fichier >> sauvegarde;

    std::ifstream fichierCartes("data/cartes_animal.json");
    if (!fichierCartes) {
        std::cerr << "Erreur : impossible d'ouvrir data/cartes_animal.json\n";
        return;
    }

    std::ifstream fichierCartesEsprit("data/cartes_esprit.json");
    if (!fichierCartesEsprit) {
        std::cerr << "Erreur : impossible d'ouvrir data/cartes_esprit.json\n";
        return;
    }

    json dataCartes;
    fichierCartes >> dataCartes;

    json dataCartesEsprit;
    fichierCartesEsprit >> dataCartesEsprit;

    typePlateauPersonnel_ =
        sauvegarde["typePlateauPersonnel"].get<std::string>()[0];
    avecCartesEsprit_ = sauvegarde.value("avecCartesEsprit", true);
    
    if (sauvegarde.contains("joueurCourant")) {
    joueurCourant_ = sauvegarde["joueurCourant"];
    } else {
        joueurCourant_ = 0;
    }

    joueurs_.clear();

    for (const auto& joueurJson : sauvegarde["joueurs"]) {
        std::string nom = joueurJson["nom"];

        PlateauPersonnel plateau(typePlateauPersonnel_);

        for (const auto& caseJson : joueurJson["plateau"]) {
            int q = caseJson["q"];
            int r = caseJson["r"];
            int s = caseJson["s"];

            Case c(q, r, s);

            for (int couleurInt : caseJson["jetons"]) {
                Jeton jeton(static_cast<Couleur>(couleurInt));
                c.ajouterJeton(jeton);
            }

            plateau.ajouterCase(c);
        }

        Joueur joueur(nom, plateau);

        if (joueurJson.contains("carteEsprit")) {
            std::string nomCarteEsprit = joueurJson["carteEsprit"];

            for (const auto& carteJson : dataCartesEsprit["cartes"]) {
                CarteEsprit carte(carteJson);

                if (carte.getNom() == nomCarteEsprit) {
                    joueur.setCarteEsprit(carte);
                    break;
                }
            }
        }

        if (joueurJson.contains("cubeEspritPose") &&
            joueurJson["cubeEspritPose"].get<bool>()) {

            int q = joueurJson["cubeEspritQ"];
            int r = joueurJson["cubeEspritR"];
            int s = joueurJson["cubeEspritS"];

            Hex pos(q, r, s);

            joueur.getCarteEsprit().getCube().placer(pos);

            Case* caseCube = joueur.getPlateau().trouverCase(q, r, s);
            if (caseCube != nullptr) {
                caseCube->poserCube();
            }
        }

        if (joueurJson.contains("cartesActives")) {
            for (const auto& nomCarteJson : joueurJson["cartesActives"]) {
                std::string nomCarte = nomCarteJson;

                for (const auto& carteJson : dataCartes["cartes"]) {
                    CarteAnimal carte(carteJson);

                    if (carte.getNom() == nomCarte) {
                        joueur.ajouterCarteActive(carte);
                        break;
                    }
                }
            }
        }

        joueurs_.push_back(joueur);
    }

    for (int couleurInt : sauvegarde["sac"]) {
        Jeton jeton(static_cast<Couleur>(couleurInt));
        sac_.ajouterJeton(jeton);
    }

    for (const auto& groupeJson : sauvegarde["plateauCentral"]) {
        std::vector<Jeton> jetons;

        for (int couleurInt : groupeJson) {
            Jeton jeton(static_cast<Couleur>(couleurInt));
            jetons.push_back(jeton);
        }

        GroupeJetons groupe(jetons);
        plateauCentral_.ajouterGroupe(groupe);
    }

    cartesAnimauxVisibles_.clear();

    if (sauvegarde.contains("cartesAnimauxVisibles")) {
        for (const auto& nomCarteJson : sauvegarde["cartesAnimauxVisibles"]) {
            std::string nomCarte = nomCarteJson;

            for (const auto& carteJson : dataCartes["cartes"]) {
                CarteAnimal carte(carteJson);

                if (carte.getNom() == nomCarte) {
                    cartesAnimauxVisibles_.push_back(carte);
                    break;
                }
            }
        }
    }

    modeSolo_ = (joueurs_.size() == 1);

    std::cout << "\nPartie reprise\n";
}

void Jeu::gererFinTourSolo(bool carteAnimalPrise) {

    plateauCentral_.getGroupesJetons().clear();

    for (int i = 0; i < 3; i++) {

        if (!sac_.estVide()) {

            try {
                plateauCentral_.ajouterGroupe(
                    sac_.piocher()
                );
            }
            catch (...) {
                break;
            }
        }
    }

    if (!carteAnimalPrise &&
        !cartesAnimauxVisibles_.empty() &&
        !piocheAnimaux_.estVide()) {

        char reponse;

        std::cout
            << "\nVoulez-vous remplacer une carte animal visible ? (o/n) : ";

        std::cin >> reponse;

        if (reponse == 'o' || reponse == 'O') {

            for (size_t i = 0;
                 i < cartesAnimauxVisibles_.size();
                 ++i) {

                std::cout
                    << i
                    << " : "
                    << cartesAnimauxVisibles_[i]
                    << "\n";
            }

            int choix;

            std::cout
                << "Choisissez la carte a remplacer : ";

            std::cin >> choix;

            if (choix >= 0 &&
                choix < cartesAnimauxVisibles_.size()) {

                cartesAnimauxVisibles_.erase(
                    cartesAnimauxVisibles_.begin() + choix
                );

                cartesAnimauxVisibles_.push_back(
                    piocheAnimaux_.piocher()
                );
            }
        }
    }
}

void Jeu::demanderUtilisationCartesEsprit() {
    char reponse;
    std::cout << "\nVoulez-vous jouer avec les cartes Esprit ? (o/n) : ";
    std::cin >> reponse;

    avecCartesEsprit_ = (reponse == 'o' || reponse == 'O');
}
void Jeu::afficherScoresFinaux() {
    std::cout << "\n===== SCORES FINAUX =====\n";

    FacePlateau face;
    if (typePlateauPersonnel_ == 'A') {
        face = FacePlateau::A;
    } else {
        face = FacePlateau::B;
    }

    for (Joueur& joueur : joueurs_) {
        CalculateurScore calculateur(
            joueur.getPlateau(),
            joueur.getCartesActives(),
            joueur.getCarteEsprit(),
            face,
            avecCartesEsprit_
        );

        Score score = calculateur.calculerScoreTotal();

        std::cout << "\nScore de " << joueur.getNom() << " :\n";
        std::cout << "Arbres : " << score.arbres << "\n";
        std::cout << "Montagnes : " << score.montagnes << "\n";
        std::cout << "Champs : " << score.champs << "\n";
        std::cout << "Batiments : " << score.batiments << "\n";
        std::cout << "Rivieres : " << score.rivieres << "\n";
        std::cout << "Iles : " << score.iles << "\n";
        std::cout << "Cartes animal : " << score.cartesAnimal << "\n";
        std::cout << "Carte esprit : " << score.carteEsprit << "\n";
        std::cout << "TOTAL : " << score.total() << "\n";

        if (modeSolo_) {
            ResultatSolo resultat = calculateur.calculerResultatSolo();

            std::cout << "Etoiles score : " << resultat.etoilesScore << "\n";
            std::cout << "Etoiles face : " << resultat.etoilesFace << "\n";
            std::cout << "Etoiles nature : " << resultat.etoilesNature << "\n";
            std::cout << "Etoiles totales : " << resultat.etoilesTotales << "\n";
        }
    }
}
