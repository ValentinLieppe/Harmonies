#include "scoresheetwindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QTableWidget>
#include <QHeaderView>
#include <QPushButton>
#include <algorithm>

ScoreSheetWindow::ScoreSheetWindow(const std::vector<Joueur>& joueurs, FacePlateau face, QWidget* parent)
    : QDialog(parent) {
    setWindowTitle("Résultats de la partie");
    setupUI(joueurs, face);
    resize(850, 550);
}

void ScoreSheetWindow::setupUI(const std::vector<Joueur>& joueurs, FacePlateau face) {
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(20);
    mainLayout->setContentsMargins(20, 20, 20, 20);

    QLabel* titleLabel = new QLabel("Tableau des Scores", this);
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setStyleSheet("font-size: 24px; font-weight: bold; color: #FBC02D;");
    mainLayout->addWidget(titleLabel);

    QTableWidget* table = new QTableWidget(this);
    int nbJoueurs = joueurs.size();
    table->setColumnCount(nbJoueurs);
    table->setRowCount(9); // Arbres, Montagnes, Champs, Batiments, Riv/Ile, Animal, Esprit, TOTAL, Rang

    QStringList playerNames;
    for (const auto& j : joueurs) playerNames << QString::fromStdString(j.getNom());
    table->setHorizontalHeaderLabels(playerNames);

    QStringList categories = {
        "Arbres", "Montagnes", "Champs", "Bâtiments", 
        (face == FacePlateau::A ? "Rivière (Face A)" : "Îles (Face B)"),
        "Cartes Animal", "Esprit de la Nature", "TOTAL", "Classement"
    };
    table->setVerticalHeaderLabels(categories);
    table->verticalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setSelectionMode(QAbstractItemView::NoSelection);

    struct PlayerResult {
        std::string name;
        int total;
        int index;
    };
    std::vector<PlayerResult> results;

    for (int i = 0; i < nbJoueurs; ++i) {
        const Joueur& joueur = joueurs[i];
        
        std::vector<CarteAnimal> allCards = joueur.getCartesActives();
        const auto& completed = joueur.getCartesCompletees();
        allCards.insert(allCards.end(), completed.begin(), completed.end());
        
        CalculateurScore calc(joueur.getPlateau(), allCards, joueur.getCarteEsprit().value(), face);
        Score score = calc.calculerScoreTotal();
        
        table->setItem(0, i, new QTableWidgetItem(QString::number(score.arbres)));
        table->setItem(1, i, new QTableWidgetItem(QString::number(score.montagnes)));
        table->setItem(2, i, new QTableWidgetItem(QString::number(score.champs)));
        table->setItem(3, i, new QTableWidgetItem(QString::number(score.batiments)));
        
        int rivIleScore = (face == FacePlateau::A) ? score.rivieres : score.iles;
        table->setItem(4, i, new QTableWidgetItem(QString::number(rivIleScore)));
        
        table->setItem(5, i, new QTableWidgetItem(QString::number(score.cartesAnimal)));
        table->setItem(6, i, new QTableWidgetItem(QString::number(score.carteEsprit)));
        
        QTableWidgetItem* totalItem = new QTableWidgetItem(QString::number(score.total()));
        totalItem->setFont(QFont("Arial", 12, QFont::Bold));
        totalItem->setTextAlignment(Qt::AlignCenter);
        table->setItem(7, i, totalItem);

        results.push_back({joueur.getNom(), score.total(), i});
    }

    // Determine ranking
    std::sort(results.begin(), results.end(), [](const PlayerResult& a, const PlayerResult& b) {
        return a.total > b.total;
    });

    for (int rank = 0; rank < (int)results.size(); ++rank) {
        int playerIdx = results[rank].index;
        QString rankText = (rank == 0) ? "🥇 Gagnant" : QString("%1ème").arg(rank + 1);
        QTableWidgetItem* rankItem = new QTableWidgetItem(rankText);
        rankItem->setTextAlignment(Qt::AlignCenter);
        if (rank == 0) rankItem->setBackground(QColor(251, 192, 45, 100)); // Gold background
        table->setItem(8, playerIdx, rankItem);
    }

    mainLayout->addWidget(table);

    if (nbJoueurs > 1) {
        QLabel* winnerLabel = new QLabel(this);
        winnerLabel->setAlignment(Qt::AlignCenter);
        if (results.size() > 1 && results[0].total == results[1].total) {
            winnerLabel->setText("C'est une égalité ! Bravo à tous !");
        } else {
            winnerLabel->setText(QString("🎉 Félicitations à %1 qui gagne la partie ! 🎉")
                                .arg(QString::fromStdString(results[0].name)));
        }
        winnerLabel->setStyleSheet("font-size: 20px; font-weight: bold; color: #FBC02D; margin-top: 10px;");
        mainLayout->addWidget(winnerLabel);
    }

    QPushButton* closeButton = new QPushButton("Fermer", this);
    closeButton->setFixedWidth(120);
    closeButton->setStyleSheet("height: 40px; background-color: #FBC02D; color: black; border-radius: 5px; font-weight: bold;");
    connect(closeButton, &QPushButton::clicked, this, &QDialog::accept);
    
    QHBoxLayout* btnLayout = new QHBoxLayout();
    btnLayout->addStretch();
    btnLayout->addWidget(closeButton);
    btnLayout->addStretch();
    mainLayout->addLayout(btnLayout);
}
