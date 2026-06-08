#ifndef SCORESHEETWINDOW_H
#define SCORESHEETWINDOW_H

#include <QDialog>
#include <vector>
#include "joueur.h"
#include "calculateur_score.h"

class ScoreSheetWindow : public QDialog {
    Q_OBJECT
public:
    ScoreSheetWindow(const std::vector<Joueur>& joueurs, FacePlateau face = FacePlateau::A, QWidget* parent = nullptr);

private:
    void setupUI(const std::vector<Joueur>& joueurs, FacePlateau face);
};

#endif // SCORESHEETWINDOW_H
