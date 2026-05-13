#ifndef CARTE_ANIMAL_H
#define CARTE_ANIMAL_H

#include <vector>
#include "motif.h"
#include "cube_animal.h"

class CarteAnimal {
private:
    std::string nom_;
    int emplacementsCubesAnimal_ = 0;
    std::vector<int> points_;
    Motif motif_;
    std::vector<CubeAnimal> cubes_;
public:
    explicit CarteAnimal(const std::string& nom, int nbCubes = 0, const std::vector<int>& pts = {}, const Motif& m = Motif())
        : nom_(nom), emplacementsCubesAnimal_(nbCubes), points_(pts), motif_(m) {}
    ~CarteAnimal() = default;
    explicit CarteAnimal(const std::string& chaine){
        std::istringstream iss(chaine);
        std::string element;

        // Recuperation du nom de la carte
        std::getline(iss, element, ';');
        nom_ = element;

        // Recuperation du nombre de cubes animal
        std::getline(iss, element, ';');
        emplacementsCubesAnimal_ = std::stoi(element);

        // Recuperation des points
        std::getline(iss, element, ';');
        std::istringstream issPoints(element);
        std::string pointStr;
        while (std::getline(issPoints, pointStr, ',')) {
            points_.push_back(std::stoi(pointStr));
        }

        // Recuperation du motif
        std::getline(iss, element, ';');
        motif_ = Motif(element);
    }

    const std::string& getNom() const { return nom_; }
    int getNbCubes() const { return emplacementsCubesAnimal_; }
    const std::vector<int>& getPoints() const { return points_; }
    const Motif& getMotif() const { return motif_; }
    std::vector<CubeAnimal>& getCubes() { return cubes_; }
    void initialiserCubes() {}
    bool estCompletee() const { return false; }
    int nbCubesPoses() const { return 0; }
    
    bool operator==(const CarteAnimal& other) const {
        return nom_ == other.nom_;
    }
};

#endif // CARTE_ANIMAL_H
