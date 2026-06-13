#include <QApplication>
#include <QInputDialog>
#include <QMessageBox>
#include <QDir>
#include <QFile>
#include <QCoreApplication>
#include <QIcon>
#include <fstream>
#include <unordered_set>
#include "mainwindow.h"
#include "jeu.h"
#include "include/json.hpp"

using json = nlohmann::json;

bool setupGame(int& loadedPlayerIdx, char& sideUsed) {
    Jeu& jeu = Jeu::getInstance();
    loadedPlayerIdx = 0;
    sideUsed = 'A';
    
    QMessageBox startBox;
    startBox.setWindowTitle("Harmonies - Accueil");
    startBox.setText("Bienvenue dans Harmonies !");
    startBox.addButton("Nouvelle Partie", QMessageBox::AcceptRole);
    QPushButton* loadGameBtn = startBox.addButton("Reprendre une Sauvegarde", QMessageBox::AcceptRole);
    startBox.exec();

    if (startBox.clickedButton() == loadGameBtn) {
        QString appDir = QCoreApplication::applicationDirPath();
        QDir dir(appDir);
        QStringList filters;
        filters << "*.json";
        QStringList files = dir.entryList(filters, QDir::Files);
        
        files.removeAll("cartes_animal.json");
        files.removeAll("package.json");
        
        if (files.isEmpty()) {
            QMessageBox::warning(nullptr, "Erreur", "Aucune sauvegarde trouvée dans :\n" + appDir);
            return setupGame(loadedPlayerIdx, sideUsed);
        }
        
        bool ok;
        QString file = QInputDialog::getItem(nullptr, "Reprendre Sauvegarde", 
                                            "Choisissez une sauvegarde :", files, 0, false, &ok);
        if (!ok) return setupGame(loadedPlayerIdx, sideUsed);
        
        QString fullPath = appDir + "/" + file;
        QString dataPath = appDir + "/data/cartes_animal.json";
        if (!QFile::exists(dataPath)) dataPath = QDir::currentPath() + "/data/cartes_animal.json";

        if (jeu.reprendrePartie(fullPath.toStdString(), dataPath.toStdString(), loadedPlayerIdx)) {
            // How to get the side from a private member without changing jeu.h?
            // Actually, we can check the case count of the first player
            if (!jeu.getJoueurs().empty() && jeu.getJoueurs()[0].getPlateau().getCases().size() == 25) {
                sideUsed = 'B';
            } else {
                sideUsed = 'A';
            }
            return true;
        } else {
            QMessageBox::critical(nullptr, "Erreur", "La reprise de la partie a échoué. Vérifiez l'intégrité du fichier de sauvegarde.");
            return setupGame(loadedPlayerIdx, sideUsed);
        }
    }

    // --- Nouvelle Partie ---
    bool ok;
    int nbJoueurs = QInputDialog::getInt(nullptr, "Harmonies - Setup", 
                                       "Combien de joueurs vont participer ? (1-4)", 
                                       2, 1, 4, 1, &ok);
    if (!ok) return false;
    
    std::vector<Joueur> joueurs;
    std::unordered_set<std::string> noms;

    QStringList sides;
    sides << "A" << "B";
    QString sideChoice = QInputDialog::getItem(nullptr, "Harmonies - Setup",
                                         "Choisissez le côté du plateau pour cette partie (A recommandé pour débuter) :",
                                         sides, 0, false, &ok);
    if (!ok) return false;
    sideUsed = sideChoice.at(0).toLatin1();
    
    for (int i = 0; i < nbJoueurs; ++i) {
        QString name = QInputDialog::getText(nullptr, "Harmonies - Setup", 
                                            QString("Entrez le nom du joueur %1 :").arg(i + 1),
                                            QLineEdit::Normal, "", &ok);
        if (!ok) return false;
        if (name.isEmpty()) {
            QMessageBox::warning(nullptr, "Erreur", "Le nom ne peut pas être vide.");
            i--;
            continue;
        }
        
        std::string stdName = name.toStdString();
        if (noms.count(stdName)) {
            QMessageBox::warning(nullptr, "Erreur", "Deux joueurs ne peuvent pas avoir le même nom.");
            i--;
            continue;
        }
        
        noms.insert(stdName);
        joueurs.push_back(Joueur(stdName, PlateauPersonnel(sideUsed)));
    }
    
    jeu.initialiser(joueurs);
    
    if (nbJoueurs > 1) {
        QStringList items;
        for (const auto& j : joueurs) items << QString::fromStdString(j.getNom());
        
        QString winner = QInputDialog::getItem(nullptr, "Harmonies - Ordre",
                                              "Qui est le dernier à avoir vu un beau paysage ?",
                                              items, 0, false, &ok);
        if (ok) {
            int indice = 0;
            std::string winName = winner.toStdString();
            auto& players = jeu.getJoueurs();
            for (size_t i = 0; i < players.size(); i++) {
                if (players[i].getNom() == winName) {
                    indice = i;
                    break;
                }
            }
            std::rotate(players.begin(), players.begin() + indice, players.end());
        }
    }
    
    jeu.getSac().initialiser();
    
    QString dataPath = QCoreApplication::applicationDirPath() + "/data/cartes_animal.json";
    if (!QFile::exists(dataPath)) dataPath = QDir::currentPath() + "/data/cartes_animal.json";

    if (!QFile::exists(dataPath)) {
        QMessageBox::critical(nullptr, "Erreur", "Le fichier cartes_animal.json est introuvable.");
        return false;
    }
    
    std::ifstream fichier(dataPath.toStdString());
    json data;
    try {
        fichier >> data;
    } catch (...) {
        QMessageBox::critical(nullptr, "Erreur", "Erreur lors de la lecture du fichier JSON.");
        return false;
    }
    
    jeu.getPiocheAnimaux().initialiserJSON(data["cartes"]);
    
    // Chargement des Cartes Esprit
    QString spiritDataPath = QCoreApplication::applicationDirPath() + "/data/cartes_esprit.json";
    if (!QFile::exists(spiritDataPath)) spiritDataPath = QDir::currentPath() + "/data/cartes_esprit.json";
    
    if (QFile::exists(spiritDataPath)) {
        std::ifstream spiritFile(spiritDataPath.toStdString());
        json spiritData;
        spiritFile >> spiritData;
        jeu.initialiserEsprits(spiritData["cartes"]);
    }
    
    int nbGroupes = (nbJoueurs == 1) ? 3 : 5;
    jeu.setModeSolo(nbJoueurs == 1);
    
    for (int i = 0; i < nbGroupes; i++) {
        jeu.getPlateauCentral().ajouterGroupe(jeu.getSac().piocher());
    }
    for (int i = 0; i < (nbJoueurs == 1 ? 3 : 5); i++) {
        jeu.piocherCarteAnimal();
    }
    
    return true;
}

int main(int argc, char *argv[]) {
    QApplication a(argc, argv);
    a.setWindowIcon(QIcon("Resources/icons/app.icns"));

    
    
    int loadedPlayerIdx = 0;
    char sideUsed = 'A';
    if (!setupGame(loadedPlayerIdx, sideUsed)) {
        return 0;
    }
    
    MainWindow w(loadedPlayerIdx, sideUsed);
    QPalette palette = w.palette();
    palette.setColor(QPalette::Window, QColor(18, 18, 18));
    w.setAutoFillBackground(true);
    w.setPalette(palette);
    w.show();
    return a.exec();
}
