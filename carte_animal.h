#ifndef CARTE_ANIMAL_H
#define CARTE_ANIMAL_H

#include <vector>
#include "motif.h"
#include "cube_animal.h"

class CarteAnimal {
private:
    int emplacementsCubesAnimal_ = 0;
    std::vector<int> points_;
    Motif motif_;
    std::vector<CubeAnimal> cubes_;
public:
    CarteAnimal(int nbCubes = 0, const std::vector<int>& pts = {}, const Motif& m = Motif())
        : emplacementsCubesAnimal_(nbCubes), points_(pts), motif_(m) {}
    ~CarteAnimal() = default;

    int getNbCubes() const { return emplacementsCubesAnimal_; }
    const std::vector<int>& getPoints() const { return points_; }
    const Motif& getMotif() const { return motif_; }
    std::vector<CubeAnimal>& getCubes() { return cubes_; }
    void initialiserCubes() {}
    bool estCompletee() const { return false; }
    int nbCubesPoses() const { return 0; }
};

#endif // CARTE_ANIMAL_H
