#include "mainwindow.h"
#include "scoresheetwindow.h"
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

MainWindow::MainWindow(int initialPlayerIdx, QWidget *parent)
    : QMainWindow(parent), currentPlayerIdx(initialPlayerIdx), phase(SELECT_GROUP) {
    
    Jeu& jeu = Jeu::getInstance();
    
    QWidget* centralWidget = new QWidget(this);
    QVBoxLayout* mainLayout = new QVBoxLayout(centralWidget);
    mainLayout->setContentsMargins(10, 10, 10, 10);
    mainLayout->setSpacing(5);
    
    QHBoxLayout* topBarLayout = new QHBoxLayout();
    sacStatusLabel = new QLabel(this);
    piocheStatusLabel = new QLabel(this);
    QString labelStyle = "background-color: #E3F2FD; padding: 5px; border: 1px solid #2196F3; border-radius: 5px; font-weight: bold;";
    sacStatusLabel->setStyleSheet(labelStyle);
    piocheStatusLabel->setStyleSheet(labelStyle);
    topBarLayout->addWidget(sacStatusLabel);
    topBarLayout->addWidget(piocheStatusLabel);
    topBarLayout->addStretch();
    mainLayout->addLayout(topBarLayout);
    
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
        bv->setPlateau(joueur.getPlateau());
        bv->setFixedSize(220, 220);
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
    scrollArea->setFixedHeight(480);
    mainLayout->addWidget(scrollArea);
    
    QHBoxLayout* bottomAreaLayout = new QHBoxLayout();
    
    QVBoxLayout* centralStuffLayout = new QVBoxLayout();
    QLabel* centralLabel = new QLabel("Plateau Central", this);
    centralLabel->setAlignment(Qt::AlignCenter);
    centralLabel->setStyleSheet("font-weight: bold;");
    centralStuffLayout->addWidget(centralLabel);
    
    centralBoardView = new CentralBoardView(this);
    centralBoardView->setPlateauCentral(jeu.getPlateauCentral());
    centralBoardView->setFixedSize(220, 220); 
    connect(centralBoardView, &CentralBoardView::groupClicked, this, &MainWindow::onGroupSelected);
    centralStuffLayout->addWidget(centralBoardView);
    bottomAreaLayout->addLayout(centralStuffLayout);
    
    QVBoxLayout* visibleCardsSection = new QVBoxLayout();
    QLabel* visibleCardsLabel = new QLabel("Pioche Commune", this);
    visibleCardsLabel->setAlignment(Qt::AlignCenter);
    visibleCardsLabel->setStyleSheet("font-weight: bold;");
    visibleCardsSection->addWidget(visibleCardsLabel);
    
    visibleCardsWidget = new QWidget(this);
    visibleCardsLayout = new QHBoxLayout(visibleCardsWidget);
    visibleCardsLayout->setSpacing(5);
    visibleCardsSection->addWidget(visibleCardsWidget);
    visibleCardsSection->addStretch();
    
    bottomAreaLayout->addLayout(visibleCardsSection);
    mainLayout->addLayout(bottomAreaLayout);
    
    QHBoxLayout* actionButtonsLayout = new QHBoxLayout();
    
    cancelPlacementButton = new QPushButton("Annuler placement", this);
    cancelPlacementButton->setFixedWidth(180);
    cancelPlacementButton->setStyleSheet("background-color: #f44336; color: white; font-weight: bold; height: 35px; border-radius: 5px;");
    connect(cancelPlacementButton, &QPushButton::clicked, this, &MainWindow::onCancelPlacement);
    actionButtonsLayout->addWidget(cancelPlacementButton);
    
    finishTurnButton = new QPushButton("Finir le tour", this);
    finishTurnButton->setFixedWidth(180);
    finishTurnButton->setStyleSheet("background-color: #4CAF50; color: white; font-weight: bold; height: 35px; border-radius: 5px;");
    connect(finishTurnButton, &QPushButton::clicked, this, &MainWindow::onFinishTurn);
    actionButtonsLayout->addWidget(finishTurnButton);

    quitButton = new QPushButton("Quitter", this);
    quitButton->setFixedWidth(180);
    quitButton->setStyleSheet("background-color: #9E9E9E; color: white; font-weight: bold; height: 35px; border-radius: 5px;");
    connect(quitButton, &QPushButton::clicked, this, &MainWindow::onQuitClicked);
    actionButtonsLayout->addWidget(quitButton);
    
    mainLayout->addLayout(actionButtonsLayout);
    
    setCentralWidget(centralWidget);
    resize(1200, 950);
    updateUI();
}

void MainWindow::triggerUIUpdate() {
    QTimer::singleShot(0, this, &MainWindow::updateUISlot);
}

void MainWindow::updateUI() {
    Jeu& jeu = Jeu::getInstance();
    sacStatusLabel->setText(QString("Sac : %1 jetons").arg(jeu.getSac().getJetons().size()));
    piocheStatusLabel->setText(QString("Pioche : %1 cartes").arg(jeu.getPiocheAnimaux().getCartes().size()));
    
    for (size_t i = 0; i < playerLabels.size(); ++i) {
        QFont f = playerLabels[i]->font();
        if (i == (size_t)currentPlayerIdx) {
            f.setBold(true);
            f.setPointSize(13);
            playerLabels[i]->setStyleSheet("color: #007AFF; border: 2px solid #007AFF; padding: 2px; border-radius: 5px; background-color: #E3F2FD;");
        } else {
            f.setBold(false);
            f.setPointSize(11);
            playerLabels[i]->setStyleSheet("color: black; border: none; background: transparent;");
        }
        playerLabels[i]->setFont(f);
        playerViews[i]->setPlateau(jeu.getJoueurs()[i].getPlateau());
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
    
    statusBar()->showMessage(QString("Tour de %1 - %2")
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
        acw->setClickable(phase == TAKE_CARD && !cardTakenThisTurn && jeu.getJoueurs()[currentPlayerIdx].getCartesActives().size() < 4);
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
        
        const auto& activeCards = jeu.getJoueurs()[i].getCartesActives();
        for (size_t j = 0; j < activeCards.size(); ++j) {
            AnimalCardWidget* acw = new AnimalCardWidget(activeCards[j], this);
            // Removed fixed size to let it show correctly without clipping
            
            // Only allow cube interaction during TAKE_CARD phase
            if (i == (size_t)currentPlayerIdx && phase == TAKE_CARD) {
                connect(acw, &AnimalCardWidget::cubeClicked, [this, j]() {
                    selectedCardIdxForCube = j;
                    phase = PLACE_CUBE;
                    updateUI();
                });
            }
            
            playerCardLayouts[i]->addWidget(acw);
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
    if (index < (int)cards.size() && currentJoueur.getCartesActives().size() < 4) {
        currentJoueur.ajouterCarteActive(cards[index]);
        cards.erase(cards.begin() + index);
        
        if (!jeu.getPiocheAnimaux().estVide()) {
            jeu.ajouterCarteVisible(jeu.getPiocheAnimaux().piocher());
        }
        
        cardTakenThisTurn = true;
        triggerUIUpdate();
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
        ScoreSheetWindow* ssw = new ScoreSheetWindow(jeu.getJoueurs(), FacePlateau::A, this);
        ssw->exec(); // Use exec() to block until closed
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
        ScoreSheetWindow* ssw = new ScoreSheetWindow(jeu.getJoueurs(), FacePlateau::A, this);
        ssw->exec();
        close();
    }
}

MainWindow::~MainWindow() {}
