#include "jeu.h"
#include <unordered_set>
#include <fstream>
#include <random>
#include <algorithm>
#include "include/json.hpp"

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

void Jeu::initialiserEsprits(const json& data) {
    cartesEsprit_.clear();
    for (const auto& item : data) {
        cartesEsprit_.push_back(CarteEsprit(item));
    }
    
    // Mélange
    std::random_device rd;
    std::mt19937 g(rd());
    std::shuffle(cartesEsprit_.begin(), cartesEsprit_.end(), g);
    
    // Distribution de 2 par joueur
    choixEsprits_.clear();
    for (size_t i = 0; i < joueurs_.size(); ++i) {
        for (int k = 0; k < 2 && !cartesEsprit_.empty(); ++k) {
            choixEsprits_[(int)i].push_back(cartesEsprit_.back());
            cartesEsprit_.pop_back();
        }
    }
}

void Jeu::initialisationPlateauPersonnel() {
    std::string reponse;
    std::cout << "Quel plateau voulez-vous utiliser ? (A ou B) \n";
    std::cout << "Pour vos premieres parties, nous vous conseillons de prendre le plateau A. \n";
    std::cout << "Choix : ";
    std::cin >> reponse;

    if (reponse.size()!=1) {
        std::cout << "Nom de plateau invalide. Veuillez choisir A ou B.\n";
        initialisationPlateauPersonnel();
    } else {
        typePlateauPersonnel_ = reponse[0];
    }
}

void Jeu::initialisationDesJoueurs() {
    /* Cette méthode demande le nombre de joueurs, et ensuite demande leur nom.*/

    // Demande du nombre de joueurs
    size_t nombre_joueurs_voulus = 0;
    std::cout << "Combien de joueurs vont participer ? (min:1 | max:4) : ";
    std::cin >> nombre_joueurs_voulus;
    if (nombre_joueurs_voulus < 1 || nombre_joueurs_voulus > 4) {
        std::cout << "Nombre de joueurs invalide. Veuillez entrer un nombre entre 1 et 4." << std::endl;
        initialisationDesJoueurs();
        return;
    }

    // Demande des noms des joueurs
    std::string nom;
    std::cout << "Je vous prie d'entrer le nom des joueurs de gauche vers la droite. (" << nombre_joueurs_voulus << " joueurs)" << std::endl;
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
    std::cout << "Qui est le dernier d'entre vous à avoir vu un beau paysage ? (Entrez le nom du joueur) : ";
    std::string nom;
    std::cin >> nom;

    size_t indice = 0;

    for (size_t i = 0; i < this->getNombreJoueurs(); i++) {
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
    while (choixGroupe < 0 || (size_t)choixGroupe >= groupes.size());
    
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

            if (choixJeton < 0 || (size_t)choixJeton >= jetonsRestants.size()) {
                std::cout << "Choix invalide. Reessayez.\n";
            }

        } while (choixJeton < 0 || (size_t)choixJeton >= jetonsRestants.size());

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
          << joueur.getCarteEsprit()->getNom();

    if (joueur.getCarteEsprit()->estCompletee()) {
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
                (size_t)choixCarte < cartesAnimauxVisibles_.size()) {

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
        int idxCube = -1;
        for (size_t i = 0; i < cubes.size(); ++i) {
            if (!cubes[i].estPlace()) {
                idxCube = (int)i;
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

    if (!joueur.getCarteEsprit()->estCompletee()) {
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
            else if (joueur.getCarteEsprit()->getCube().motifRespecteOrientation(plateau, pos)) {
                joueur.getCarteEsprit()->getCube().placer(pos);
                caseCube->poserCube();

                std::cout << "Cube Esprit pose sur la carte "
                        << joueur.getCarteEsprit()->getNom()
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
                  << ", choisissez votre carte Esprit :\n";

        std::cout << "0 : " << carte1.getNom() << "\n";
        std::cout << "1 : " << carte2.getNom() << "\n";

        int choix;
        do {
            std::cout << "Choix : ";
            std::cin >> choix;
        } while (choix != 0 && choix != 1);

        if (choix == 0) {
            joueur.setCarteEsprit(carte1);
        } else {
            joueur.setCarteEsprit(carte2);
        }

        std::cout << "Carte Esprit choisie : "
                  << joueur.getCarteEsprit()->getNom()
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

void Jeu::sauvegarderPartie(const std::string& filename, int currentPlayerIdx) const {
    json sauvegarde;

    sauvegarde["modeSolo"] = modeSolo_;
    sauvegarde["currentPlayerIdx"] = currentPlayerIdx;
    sauvegarde["joueurs"] = json::array();
    sauvegarde["typePlateauPersonnel"] = std::string(1, typePlateauPersonnel_);

    for (const Joueur& joueur : joueurs_) {
        json joueurJson;


        joueurJson["nom"] = joueur.getNom();

        if (joueur.getCarteEsprit().has_value()) {
            joueurJson["carteEsprit"] = joueur.getCarteEsprit()->getNom();
            joueurJson["cubeEspritPose"] = joueur.getCarteEsprit()->estCompletee();

            if (joueur.getCarteEsprit()->estCompletee()) {
                Hex pos = joueur.getCarteEsprit()->getCube().getEmplacement();
                joueurJson["cubeEspritQ"] = pos.getQ();
                joueurJson["cubeEspritR"] = pos.getR();
                joueurJson["cubeEspritS"] = pos.getS();
            }
        }

        joueurJson["plateau"] = json::array();
    joueurJson["cartesActives"] = json::array();

        for (const CarteAnimal& carte : joueur.getCartesActives()) {
            json c;
            c["nom"] = carte.getNom();
            c["cubesPoses"] = (int)carte.nbCubesPoses();
            joueurJson["cartesActives"].push_back(c);
        }

        for (const CarteAnimal& carte : joueur.getCartesCompletees()) {
            joueurJson["cartesCompletees"].push_back(carte.getNom());
        }

        for (const auto& pair : joueur.getPlateau().getCases()) {
            const Case& casePlateau = pair.second;
            json caseJson;
            caseJson["q"] = casePlateau.getQ();
            caseJson["r"] = casePlateau.getR();
            caseJson["s"] = casePlateau.getS();
            caseJson["cube"] = casePlateau.contientCube();
            caseJson["jetons"] = json::array();
            for (const Jeton& jeton : casePlateau.getPileJetons()) {
                caseJson["jetons"].push_back(static_cast<int>(jeton.getCouleur()));
            }
            joueurJson["plateau"].push_back(caseJson);
        }
        sauvegarde["joueurs"].push_back(joueurJson);
    }

    sauvegarde["sac"] = json::array();
    for (const Jeton& jeton : sac_.getJetons()) {
        sauvegarde["sac"].push_back(static_cast<int>(jeton.getCouleur()));
    }

    sauvegarde["plateauCentral"] = json::array();
    for (const GroupeJetons& groupe : plateauCentral_.getGroupesJetons()) {
        json groupeJson = json::array();
        for (const Jeton& jeton : groupe.getJetons()) {
            groupeJson.push_back(static_cast<int>(jeton.getCouleur()));
        }
        sauvegarde["plateauCentral"].push_back(groupeJson);
    }

    sauvegarde["cartesAnimauxVisibles"] = json::array();
    for (const CarteAnimal& carte : getCartesAnimauxVisibles()) {
        sauvegarde["cartesAnimauxVisibles"].push_back(carte.getNom());
    }

    std::ofstream fichier(filename);
    if (fichier) {
        fichier << sauvegarde.dump(4);
    }
}

bool Jeu::demanderSauvegardeEtQuitter(const Joueur& joueur) const {
    char reponse;

    std::cout << "\n" << joueur.getNom()
              << ", voulez-vous sauvegarder et quitter ? (o/n) : ";
    std::cin >> reponse;

    if (reponse == 'o' || reponse == 'O') {
        sauvegarderPartie("sauvegarde_partie.json", 0);
        return true;
    }

    return false;
}

bool Jeu::reprendrePartie(const std::string& filename, const std::string& dataPath, int& currentPlayerIdx) {
    std::ifstream fichier(filename);
    if (!fichier) {
        std::cerr << "Reprise : Impossible d'ouvrir " << filename << std::endl;
        return false;
    }

    json sauvegarde;
    try {
        fichier >> sauvegarde;
    } catch (const std::exception& e) {
        std::cerr << "Reprise : Erreur JSON sauvegarde : " << e.what() << std::endl;
        return false;
    }

    std::ifstream fichierCartes(dataPath);
    if (!fichierCartes) {
        std::cerr << "Reprise : Impossible d'ouvrir " << dataPath << std::endl;
        return false;
    }
    json dataCartes;
    try {
        fichierCartes >> dataCartes;
    } catch (const std::exception& e) {
        std::cerr << "Reprise : Erreur JSON cartes animal : " << e.what() << std::endl;
        return false;
    }

    // Try to load Spirit cards too
    std::string spiritPath = dataPath;
    size_t pos_animal = spiritPath.find("cartes_animal.json");
    if (pos_animal != std::string::npos) {
        spiritPath.replace(pos_animal, 18, "cartes_esprit.json");
    }
    std::ifstream fichierEsprits(spiritPath);
    json dataEsprits;
    bool hasEspritsData = false;
    if (fichierEsprits) {
        try {
            fichierEsprits >> dataEsprits;
            hasEspritsData = true;
        } catch (...) {
            std::cerr << "Reprise : Avertissement : Impossible de lire " << spiritPath << std::endl;
        }
    }

    try {
        modeSolo_ = sauvegarde.value("modeSolo", false);
        std::string sideStr = sauvegarde.value("typePlateauPersonnel", "A");
        typePlateauPersonnel_ = sideStr.empty() ? 'A' : sideStr[0];
        currentPlayerIdx = sauvegarde.value("currentPlayerIdx", 0);

        joueurs_.clear();
        for (const auto& joueurJson : sauvegarde["joueurs"]) {
            PlateauPersonnel plateau;
            for (const auto& caseJson : joueurJson["plateau"]) {
                Case c(caseJson["q"], caseJson["r"], caseJson["s"]);
                if (caseJson.value("cube", false)) c.poserCube();
                for (int col : caseJson["jetons"]) {
                    c.ajouterJeton(Jeton(static_cast<Couleur>(col)));
                }
                plateau.ajouterCase(c);
            }

            Joueur joueur(joueurJson["nom"], plateau);
            
            // Restore regular cards
            for (const auto& cData : joueurJson["cartesActives"]) {
                std::string name = cData.is_string() ? cData.get<std::string>() : cData["nom"].get<std::string>();
                int cubesPoses = cData.is_string() ? 0 : cData["cubesPoses"].get<int>();

                for (const auto& cJson : dataCartes["cartes"]) {
                    if (cJson["nom"] == name) {
                        CarteAnimal carte(cJson);
                        for(int k=0; k<cubesPoses; ++k) carte.CubePose();
                        joueur.ajouterCarteActive(carte);
                        break;
                    }
                }
            }

            if (joueurJson.contains("cartesCompletees")) {
                for (const auto& name : joueurJson["cartesCompletees"]) {
                    for (const auto& cJson : dataCartes["cartes"]) {
                        if (cJson["nom"] == name.get<std::string>()) {
                            CarteAnimal carte(cJson);
                            for(size_t k=0; k<carte.getNbCubes(); ++k) carte.CubePose();
                            // Hack to put it in completed list: add to active then complete
                            joueur.ajouterCarteActive(carte);
                            joueur.completerCarte(carte);
                            break;
                        }
                    }
                }
            }

            // Restore Spirit Card
            if (joueurJson.contains("carteEsprit") && hasEspritsData) {
                std::string spiritName = joueurJson["carteEsprit"];
                for (const auto& eJson : dataEsprits["cartes"]) {
                    if (eJson["nom"] == spiritName) {
                        CarteEsprit esprit(eJson);
                        if (joueurJson.value("cubeEspritPose", false)) {
                            esprit.getCube().placer(Hex(
                                joueurJson.value("cubeEspritQ", 0),
                                joueurJson.value("cubeEspritR", 0),
                                joueurJson.value("cubeEspritS", 0)
                            ));
                        }
                        joueur.setCarteEsprit(esprit);
                        break;
                    }
                }
            }
            
            joueurs_.push_back(joueur);
        }

        sac_.getJetons().clear();
        for (int col : sauvegarde["sac"]) sac_.ajouterJeton(Jeton(static_cast<Couleur>(col)));

        plateauCentral_.getGroupesJetons().clear();
        for (const auto& grp : sauvegarde["plateauCentral"]) {
            std::vector<Jeton> v;
            for (int col : grp) v.push_back(Jeton(static_cast<Couleur>(col)));
            plateauCentral_.ajouterGroupe(GroupeJetons(v));
        }

        cartesAnimauxVisibles_.clear();
        if (sauvegarde.contains("cartesAnimauxVisibles")) {
            for (const auto& name : sauvegarde["cartesAnimauxVisibles"]) {
                for (const auto& cJson : dataCartes["cartes"]) {
                    if (cJson["nom"] == name.get<std::string>()) {
                        cartesAnimauxVisibles_.push_back(CarteAnimal(cJson));
                        break;
                    }
                }
            }
        }
    } catch (const std::exception& e) {
        std::cerr << "Reprise : Exception pendant la reconstruction : " << e.what() << std::endl;
        return false;
    }
    modeSolo_ = (joueurs_.size() == 1);

    std::cout << "\nPartie reprise avec succès depuis " << filename << std::endl;
    return true;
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
                (size_t)choix < cartesAnimauxVisibles_.size()) {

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

