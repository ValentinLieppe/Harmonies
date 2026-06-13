#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <vector>
#include <QLabel>
#include <QPushButton>
#include <QHBoxLayout>
#include <QTimer>
#include "boardview.h"
#include "centralboardview.h"
#include "animalcardwidget.h"
#include "jeu.h"

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    MainWindow(int initialPlayerIdx = 0, char face = 'A', QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onGroupSelected(int index);
    void onCellSelected(int q, int r, int s);
    void onTokenSelected();
    void onCardClicked(int index);
    void onFinishTurn();
    void onCancelPlacement();
    void onQuitClicked();
    void updateUISlot() { updateUI(); }

private:
    std::vector<BoardView*> playerViews;
    std::vector<QLabel*> playerLabels;
    std::vector<QHBoxLayout*> playerCardLayouts;
    std::vector<QHBoxLayout*> playerTokenLayouts;
    CentralBoardView* centralBoardView;
    
    QLabel* sacStatusLabel;
    QLabel* piocheStatusLabel;
    QLabel* statusLabel;
    
    QWidget* visibleCardsWidget;
    QHBoxLayout* visibleCardsLayout;
    std::vector<AnimalCardWidget*> visibleCardWidgets;
    
    std::vector<QPushButton*> tokenButtons;
    int selectedTokenIdx = -1;
    
    int selectedCardIdxForCube = -1;
    
    QPushButton* finishTurnButton;
    QPushButton* cancelPlacementButton;
    QPushButton* quitButton;
    
    int currentPlayerIdx = 0;
    char plateauFace = 'A';
    enum Phase { SELECT_GROUP, PLACE_JETONS, TAKE_CARD, PLACE_CUBE } phase;
    std::vector<Jeton> jetonsToPlace;
    bool cardTakenThisTurn = false;
    std::set<int> espritsChoisis_;
    
    void updateUI();
    void triggerUIUpdate();
    void updateTokenSelectionUI();
    void updateVisibleCardsUI();
    void updatePlayerCardsUI();
    void nextTurn();
};

#endif // MAINWINDOW_H
