#include "mainwindow.h"
#include "scoresheetwindow.h"
#include "backgroundwidget.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QScrollArea>
#include <QMessageBox>
#include <QStatusBar>
#include <QTimer>
#include <QInputDialog>
#include <QLineEdit>
#include <QCoreApplication>

static QColor getJetonColor(Couleur c) {
    switch(c) {
        case Couleur::Gris: return Qt::gray;
        case Couleur::Bleu: return QColor(0, 191, 255);
        case Couleur::Marron: return QColor(139, 69, 19);
        case Couleur::Vert: return QColor(34, 139, 34);
        case Couleur::Jaune: return Qt::yellow;
        case Couleur::Rouge: return Qt::red;
        default: return Qt::black;
    }
}

MainWindow::MainWindow(int initialPlayerIdx, char face, QWidget *parent)
    : QMainWindow(parent), currentPlayerIdx(initialPlayerIdx), plateauFace(face), phase(SELECT_GROUP) {
    this->setStyleSheet("background: transparent;");

    Jeu& jeu = Jeu::getInstance();
    
    BackgroundWidget* centralWidget = new BackgroundWidget(this);
    QVBoxLayout* mainLayout = new QVBoxLayout(centralWidget);
    centralWidget->setStyleSheet("background: transparent;");
    mainLayout->setContentsMargins(10, 10, 10, 10);
    mainLayout->setSpacing(5);

    QHBoxLayout* topBarLayout = new QHBoxLayout();
    sacStatusLabel = new QLabel(this);
    piocheStatusLabel = new QLabel(this);
    QString labelStyle = "background-color: #222; padding: 5px; border: 1px solid #FBC02D; border-radius: 5px; font-weight: bold; color: #FBC02D;";
    sacStatusLabel->setStyleSheet(labelStyle);
    piocheStatusLabel->setStyleSheet(labelStyle);
    topBarLayout->addWidget(sacStatusLabel);
    topBarLayout->addWidget(piocheStatusLabel);
    topBarLayout->addStretch();
    mainLayout->addLayout(topBarLayout);
        
    statusLabel = new QLabel(this);

    statusBar()->addWidget(statusLabel);
    
    QWidget* playersContainer = new QWidget(this);
    QHBoxLayout* playersLayout = new QHBoxLayout(playersContainer);
    playersLayout->setSpacing(20);
    
    for (size_t i = 0; i < jeu.getNombreJoueurs(); ++i) {
        auto& joueur = jeu.getJoueurs()[i];
        QWidget* pWidget = new QWidget(this);
        QVBoxLayout* pLayout = new QVBoxLayout(pWidget);
        pLayout->setContentsMargins(0, 0, 0, 0);
        
        QLabel* pLabel = new QLabel(QString::fromStdString(joueur.getNom()), this);
        pLabel->setAlignment(Qt::AlignCenter);
        playerLabels.push_back(pLabel);
        
        BoardView* bv = new BoardView(this);
        bv->setPlateau(joueur.getPlateau(), i == (size_t)currentPlayerIdx, plateauFace);
        bv->setFixedSize(260, 260); // Increased size for Face B
        connect(bv, &BoardView::cellClicked, this, &MainWindow::onCellSelected);
        
        QHBoxLayout* pTokens = new QHBoxLayout();
        pTokens->setAlignment(Qt::AlignCenter);
        pTokens->setSpacing(5);
        playerTokenLayouts.push_back(pTokens);
        
        QHBoxLayout* pCards = new QHBoxLayout();
        pCards->setAlignment(Qt::AlignCenter);
        pCards->setSpacing(5);
        playerCardLayouts.push_back(pCards);
        
        pLayout->addWidget(pLabel);
        pLayout->addWidget(bv, 0, Qt::AlignCenter);
        pLayout->addLayout(pTokens);
        pLayout->addLayout(pCards);
        pLayout->addStretch();
        
        playersLayout->addWidget(pWidget);
        playerViews.push_back(bv);
    }
    
    QScrollArea* scrollArea = new QScrollArea(this);
    scrollArea->setWidget(playersContainer);
    scrollArea->setWidgetResizable(true);
    scrollArea->setFixedHeight(500); // Slightly more height
    scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    scrollArea->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    mainLayout->addWidget(scrollArea);
    
    QHBoxLayout* bottomAreaLayout = new QHBoxLayout();
    
    QVBoxLayout* centralStuffLayout = new QVBoxLayout();
    
    
    centralBoardView = new CentralBoardView(this);
    centralBoardView->setFixedSize(240, 240); 
    centralBoardView->setPlateauCentral(jeu.getPlateauCentral());
    connect(centralBoardView, &CentralBoardView::groupClicked, this, &MainWindow::onGroupSelected);
    centralStuffLayout->addWidget(centralBoardView);
    bottomAreaLayout->addLayout(centralStuffLayout);
    
    QVBoxLayout* visibleCardsSection = new QVBoxLayout();
        
    statusLabel->setStyleSheet("background: transparent; color: #FBC02D");

    visibleCardsWidget = new QWidget(this);
    visibleCardsWidget->setFixedWidth(600); // Just enough for 5 cards side-by-side
    visibleCardsWidget->setStyleSheet("background: transparent;");
    visibleCardsLayout = new QHBoxLayout(visibleCardsWidget);
    visibleCardsLayout->setContentsMargins(5, 5, 5, 5);
    visibleCardsLayout->setSpacing(5);
    visibleCardsSection->addWidget(visibleCardsWidget);

    // MOVE BUTTONS HERE (Under Pioche)
    QHBoxLayout* actionButtonsLayout = new QHBoxLayout();
    actionButtonsLayout->setSpacing(10);
    
    cancelPlacementButton = new QPushButton("Annuler placement", this);
    cancelPlacementButton->setFixedWidth(180);
    cancelPlacementButton->setStyleSheet("QPushButton { background-color: #BBAC8B; color: #f44336; border: 2px solid #f44336; font-weight: bold; height: 35px; border-radius: 5px; } "
                                         "QPushButton:hover { background-color: #311; }");
    connect(cancelPlacementButton, &QPushButton::clicked, this, &MainWindow::onCancelPlacement);
    actionButtonsLayout->addWidget(cancelPlacementButton);
    
    finishTurnButton = new QPushButton("Finir le tour", this);
    finishTurnButton->setFixedWidth(180);
    finishTurnButton->setStyleSheet("QPushButton { background-color: #FBC02D; color: black; font-weight: bold; height: 35px; border-radius: 5px; } "
                                    "QPushButton:hover { background-color: #FDD835; } "
                                    "QPushButton:disabled { background-color: #444; color: #777; }");
    connect(finishTurnButton, &QPushButton::clicked, this, &MainWindow::onFinishTurn);
    actionButtonsLayout->addWidget(finishTurnButton);

    quitButton = new QPushButton("Quitter", this);
    quitButton->setFixedWidth(180);
    quitButton->setStyleSheet("QPushButton { background-color: #BBAC8B; color: #f44336; border: 2px solid #f44336; font-weight: bold; height: 35px; border-radius: 5px; } "
                               "QPushButton:hover { background-color: #211; }");
    connect(quitButton, &QPushButton::clicked, this, &MainWindow::onQuitClicked);
    actionButtonsLayout->addWidget(quitButton);

    visibleCardsSection->addLayout(actionButtonsLayout);
    visibleCardsSection->addStretch();
    
    bottomAreaLayout->addLayout(visibleCardsSection);
    mainLayout->addLayout(bottomAreaLayout);
    
    setCentralWidget(centralWidget);
    resize(1200, 950);

    updateUI();
}

void MainWindow::triggerUIUpdate() {
    QTimer::singleShot(0, this, &MainWindow::updateUISlot);
}

void MainWindow::updateUI() {
    Jeu& jeu = Jeu::getInstance();
    
    // Check for Spirit card selection (first turn)
    if (espritsChoisis_.find(currentPlayerIdx) == espritsChoisis_.end() && 
        !jeu.getJoueurs()[currentPlayerIdx].getCarteEsprit().has_value()) {
        auto& choices = jeu.getChoixEsprits(currentPlayerIdx);
        if (!choices.empty()) {
            QDialog dialog(this);
            dialog.setWindowTitle("Choix de la Carte Esprit");
            dialog.setStyleSheet("background-color: transparent; color: white;");
            QVBoxLayout* layout = new QVBoxLayout(&dialog);
            QLabel* label = new QLabel("Choisissez votre Esprit de la Nature :", &dialog);
            label->setStyleSheet("font-weight: bold; font-size: 14px; margin-bottom: 10px; color: #FBC02D;");
            layout->addWidget(label);
            
            QHBoxLayout* cardsLayout = new QHBoxLayout();
            for (int i = 0; i < (int)choices.size(); ++i) {
                // Pass true for faceDown parameter
                AnimalCardWidget* acw = new AnimalCardWidget(choices[i], &dialog, true);
                acw->setClickable(true);
                connect(acw, &AnimalCardWidget::clicked, [&dialog, &choices, i, this]() {
                    Jeu::getInstance().getJoueurs()[currentPlayerIdx].setCarteEsprit(choices[i]);
                    dialog.accept();
                });
                cardsLayout->addWidget(acw);
            }
            layout->addLayout(cardsLayout);
            dialog.exec();
            espritsChoisis_.insert(currentPlayerIdx);
        }
    }

    sacStatusLabel->setText(QString("Sac : %1 jetons").arg(jeu.getSac().getJetons().size()));
    piocheStatusLabel->setText(QString("Pioche : %1 cartes").arg(jeu.getPiocheAnimaux().getCartes().size()));
    
    for (size_t i = 0; i < playerLabels.size(); ++i) {
        QFont f = playerLabels[i]->font();
        if (i == (size_t)currentPlayerIdx) {
            f.setBold(true);
            f.setPointSize(13);
            playerLabels[i]->setStyleSheet("color: #FBC02D; border: 2px solid #FBC02D; padding: 5px; border-radius: 8px; background-color: #222;");
        } else {
            f.setBold(false);
            f.setPointSize(11);
            playerLabels[i]->setStyleSheet("color: black; border: 1px solid #333; padding: 5px; border-radius: 8px; background-color: transparent;");
        }
        playerLabels[i]->setFont(f);
        playerViews[i]->setPlateau(jeu.getJoueurs()[i].getPlateau(), i == (size_t)currentPlayerIdx, plateauFace);
    }
    
    centralBoardView->setPlateauCentral(jeu.getPlateauCentral());
    updateTokenSelectionUI();
    updateVisibleCardsUI();
    updatePlayerCardsUI();
    
    finishTurnButton->setEnabled(phase == TAKE_CARD);
    cancelPlacementButton->setVisible(phase == PLACE_CUBE);
    
    QString status;
    if (phase == SELECT_GROUP) status = "Sélectionnez un groupe au centre";
    else if (phase == PLACE_JETONS) {
        if (selectedTokenIdx == -1) status = "Choisissez un jeton ci-dessous";
        else status = "Placez le jeton sur votre plateau";
    }
    else if (phase == TAKE_CARD) status = "Prendre une carte (optionnel) ou placer un cube";
    else if (phase == PLACE_CUBE) status = "Choisissez une case pour poser le cube";
    
    
    statusLabel->setText(QString("Tour de %1 - %2")
        .arg(QString::fromStdString(jeu.getJoueurs()[currentPlayerIdx].getNom()))
        .arg(status));
}

void MainWindow::updateVisibleCardsUI() {
    for (auto w : visibleCardWidgets) {
        visibleCardsLayout->removeWidget(w);
        w->deleteLater();
    }
    visibleCardWidgets.clear();
    
    Jeu& jeu = Jeu::getInstance();
    const auto& cards = jeu.getCartesAnimauxVisibles();
    
    for (size_t i = 0; i < cards.size(); ++i) {
        AnimalCardWidget* acw = new AnimalCardWidget(cards[i], this);
        // Keep it clickable as long as phase and turn allow, so we can show the limit popup
        acw->setClickable(phase == TAKE_CARD && !cardTakenThisTurn);
        connect(acw, &AnimalCardWidget::clicked, [this, i]() { onCardClicked(i); });
        visibleCardsLayout->addWidget(acw);
        visibleCardWidgets.push_back(acw);
    }
}

void MainWindow::updatePlayerCardsUI() {
    Jeu& jeu = Jeu::getInstance();
    for (size_t i = 0; i < (size_t)jeu.getNombreJoueurs(); ++i) {
        QLayoutItem* item;
        while ((item = playerCardLayouts[i]->takeAt(0)) != nullptr) {
            if (item->widget()) item->widget()->deleteLater();
            delete item;
        }
        
        Joueur& joueur = jeu.getJoueurs()[i];
        
        // 1. Animal Cards
        const auto& activeCards = joueur.getCartesActives();
        for (size_t j = 0; j < activeCards.size(); ++j) {
            AnimalCardWidget* acw = new AnimalCardWidget(activeCards[j], this);
            if (i == (size_t)currentPlayerIdx && phase == TAKE_CARD) {
                connect(acw, &AnimalCardWidget::cubeClicked, [this, j]() {
                    selectedCardIdxForCube = (int)j;
                    phase = PLACE_CUBE;
                    updateUI();
                });
            }
            playerCardLayouts[i]->addWidget(acw);
        }

        // 2. Spirit Card
        if (joueur.getCarteEsprit().has_value()) {
            AnimalCardWidget* scw = new AnimalCardWidget(joueur.getCarteEsprit().value(), this);
            if (i == (size_t)currentPlayerIdx && phase == TAKE_CARD) {
                connect(scw, &AnimalCardWidget::cubeClicked, [this]() {
                    selectedCardIdxForCube = 999; // Flag for Spirit
                    phase = PLACE_CUBE;
                    updateUI();
                });
            }
            playerCardLayouts[i]->addWidget(scw);
        }
    }
}

void MainWindow::updateTokenSelectionUI() {
    for (size_t p = 0; p < playerTokenLayouts.size(); ++p) {
        QLayoutItem* item;
        while ((item = playerTokenLayouts[p]->takeAt(0)) != nullptr) {
            if (item->widget()) item->widget()->deleteLater();
            delete item;
        }
    }
    tokenButtons.clear();
    
    if (phase == PLACE_JETONS) {
        for (size_t i = 0; i < jetonsToPlace.size(); ++i) {
            QPushButton* btn = new QPushButton(this);
            btn->setFixedSize(35, 35);
            QColor col = getJetonColor(jetonsToPlace[i].getCouleur());
            QString style = QString("background-color: %1; border-radius: 17px; border: 3px solid %2;")
                            .arg(col.name())
                            .arg((selectedTokenIdx == (int)i) ? "black" : "white");
            btn->setStyleSheet(style);
            btn->setProperty("index", (int)i);
            connect(btn, &QPushButton::clicked, this, &MainWindow::onTokenSelected);
            playerTokenLayouts[currentPlayerIdx]->addWidget(btn);
            tokenButtons.push_back(btn);
        }
    }
}

void MainWindow::onTokenSelected() {
    QPushButton* btn = qobject_cast<QPushButton*>(sender());
    if (btn) {
        selectedTokenIdx = btn->property("index").toInt();
        triggerUIUpdate();
    }
}

void MainWindow::onGroupSelected(int index) {
    if (phase != SELECT_GROUP) return;
    
    Jeu& jeu = Jeu::getInstance();
    auto& groupes = jeu.getPlateauCentral().getGroupesJetons();
    
    if (index >= 0 && (size_t)index < groupes.size()) {
        jetonsToPlace = groupes[index].getJetons();
        groupes.erase(groupes.begin() + index);
        
        if (jeu.getSac().getJetons().size() >= 3) {
            jeu.getPlateauCentral().ajouterGroupe(jeu.getSac().piocher());
        }
        
        phase = PLACE_JETONS;
        selectedTokenIdx = -1;
        triggerUIUpdate();
    }
}

void MainWindow::onCellSelected(int q, int r, int s) {
    BoardView* bv = qobject_cast<BoardView*>(sender());
    if (bv != playerViews[currentPlayerIdx]) return;
    
    Jeu& jeu = Jeu::getInstance();
    Joueur& currentJoueur = jeu.getJoueurs()[currentPlayerIdx];
    PlateauPersonnel& plateau = currentJoueur.getPlateau();
    Case* targetCase = plateau.trouverCase(q, r, s);
    if (!targetCase) return;

    if (phase == PLACE_JETONS && selectedTokenIdx != -1) {
        if (targetCase->placementJetonPossible(jetonsToPlace[selectedTokenIdx])) {
            targetCase->ajouterJeton(jetonsToPlace[selectedTokenIdx]);
            jetonsToPlace.erase(jetonsToPlace.begin() + selectedTokenIdx);
            selectedTokenIdx = -1;
            if (jetonsToPlace.empty()) phase = TAKE_CARD;
            triggerUIUpdate();
        } else {
            QMessageBox::warning(this, "Placement impossible", "Vous ne pouvez pas placer ce jeton ici selon les règles du jeu.");
        }
    } else if (phase == PLACE_CUBE && selectedCardIdxForCube != -1) {
        if (selectedCardIdxForCube == 999) {
            // Handle Spirit Card
            if (!currentJoueur.getCarteEsprit().has_value()) return;
            CarteEsprit& carte = currentJoueur.getCarteEsprit().value();
            CubeEsprit& cube = carte.getCube();
            Hex pos(q, r, s);
            
            if (targetCase->contientCube()) {
                QMessageBox::warning(this, "Erreur", "Un cube est déjà présent.");
            } else if (cube.motifRespecteOrientation(plateau, pos)) {
                cube.setEmplacement(pos);
                targetCase->poserCube();
                QMessageBox::information(this, "Esprit placé", "Votre Esprit de la Nature a rejoint votre plateau !");
                phase = TAKE_CARD;
                selectedCardIdxForCube = -1;
                triggerUIUpdate();
            } else {
                QMessageBox::warning(this, "Erreur", "Le motif de l'Esprit n'est pas respecté.");
            }
            return;
        }

        // Regular Animal Cards
        CarteAnimal& carte = currentJoueur.getCartesActives()[selectedCardIdxForCube];
        auto& cubes = carte.getCubes();
        
        int idxCube = -1;
        for (size_t i = 0; i < cubes.size(); ++i) {
            if (!cubes[i].estPlace()) { idxCube = (int)i; break; }
        }

        if (idxCube != -1) {
            Hex pos(q, r, s);
            if (targetCase->contientCube()) {
                QMessageBox::warning(this, "Erreur", "Un cube est déjà présent.");
            } else if (cubes[idxCube].motifRespecteOrientation(plateau, pos)) {
                cubes[idxCube].setEmplacement(pos);
                carte.CubePose();
                targetCase->poserCube();
                
                if (carte.estCompletee()) {
                    QMessageBox::information(this, "Bravo !", "Carte complétée !");
                    currentJoueur.completerCarte(carte);
                }
                phase = TAKE_CARD;
                selectedCardIdxForCube = -1;
                triggerUIUpdate();
            } else {
                QMessageBox::warning(this, "Erreur", "Le motif de l'animal n'est pas respecté à cette position.");
            }
        }
    }
}

void MainWindow::onCardClicked(int index) {
    if (phase != TAKE_CARD || cardTakenThisTurn) return;
    
    Jeu& jeu = Jeu::getInstance();
    Joueur& currentJoueur = jeu.getJoueurs()[currentPlayerIdx];
    
    auto& cards = jeu.getCartesAnimauxVisibles();
    if (index < (int)cards.size()) {
        if (currentJoueur.peutPrendreCarte()) {
            currentJoueur.ajouterCarteActive(cards[index]);
            cards.erase(cards.begin() + index);
            
            if (!jeu.getPiocheAnimaux().estVide()) {
                jeu.ajouterCarteVisible(jeu.getPiocheAnimaux().piocher());
            }
            
            cardTakenThisTurn = true;
            triggerUIUpdate();
        } else {
            QMessageBox::warning(this, "Action impossible", "Nombre de cartes actives maximum atteint.");
        }
    }
}

void MainWindow::onCancelPlacement() {
    if (phase == PLACE_CUBE) {
        phase = TAKE_CARD;
        selectedCardIdxForCube = -1;
        triggerUIUpdate();
    }
}

void MainWindow::onFinishTurn() {
    if (phase == TAKE_CARD || phase == PLACE_CUBE) {
        nextTurn();
    }
}

void MainWindow::nextTurn() {
    Jeu& jeu = Jeu::getInstance();
    
    if (jeu.conditionFinPartie()) {
        updateUI();
        FacePlateau face = (plateauFace == 'B') ? FacePlateau::B : FacePlateau::A;
        ScoreSheetWindow* ssw = new ScoreSheetWindow(jeu.getJoueurs(), face, this);
        ssw->exec(); 
        return;
    }
    
    currentPlayerIdx = (currentPlayerIdx + 1) % jeu.getNombreJoueurs();
    phase = SELECT_GROUP;
    cardTakenThisTurn = false;
    selectedCardIdxForCube = -1;
    triggerUIUpdate();
}

void MainWindow::onQuitClicked() {
    QMessageBox msgBox(this);
    msgBox.setWindowTitle("Quitter Harmonies");
    msgBox.setText("Que voulez-vous faire ?");
    
    QPushButton* saveBtn = msgBox.addButton("Sauvegarder", QMessageBox::ActionRole);
    QPushButton* endBtn = msgBox.addButton("Terminer la partie", QMessageBox::ActionRole);
    QPushButton* cancelBtn = msgBox.addButton("Annuler", QMessageBox::RejectRole);
    
    msgBox.exec();
    
    if (msgBox.clickedButton() == saveBtn) {
        bool ok;
        QString name = QInputDialog::getText(this, "Sauvegarder", 
                                            "Nom de la sauvegarde :", QLineEdit::Normal, 
                                            "sauvegarde_1", &ok);
        if (ok && !name.isEmpty()) {
            QString fullPath = QCoreApplication::applicationDirPath() + "/" + name + ".json";
            Jeu::getInstance().sauvegarderPartie(fullPath.toStdString(), currentPlayerIdx);
            QMessageBox::information(this, "Sauvegarde", "Partie sauvegardée dans :\n" + fullPath);
        }
    } else if (msgBox.clickedButton() == endBtn) {
        Jeu& jeu = Jeu::getInstance();
        FacePlateau face = (plateauFace == 'B') ? FacePlateau::B : FacePlateau::A;
        ScoreSheetWindow* ssw = new ScoreSheetWindow(jeu.getJoueurs(), face, this);
        ssw->exec();
        close();
    }
}

MainWindow::~MainWindow() {}
