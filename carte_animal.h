#ifndef CARTE_ANIMAL_H
#define CARTE_ANIMAL_H

#include <vector>
#include "motif.h"
#include "cube_animal.h"
#include "include/json.hpp"

using json = nlohmann::json;

class CarteAnimal {
private:
    std::string nom_;
    int nombreCubesPoses_ = 0;
    std::vector<size_t> points_;
    Motif motif_;
    std::vector<CubeAnimal> cubes_;
public:
    explicit CarteAnimal(const std::string& nom, int nbCubes, const std::vector<size_t>& pts, const Motif& m)
        : nom_(nom), nombreCubesPoses_(nbCubes), points_(pts), motif_(m) {}
    ~CarteAnimal() = default;

    // Construction a partir d'un JSON
    explicit CarteAnimal(const json& data);

    const std::string& getNom() const { return nom_; }
    size_t getNbCubes() const { return cubes_.size(); }
    const std::vector<size_t>& getPoints() const { return points_; }
    const Motif& getMotif() const { return motif_; }
    std::vector<CubeAnimal>& getCubes() { return cubes_; }
    void initialiserCubes() {}
    bool estCompletee() const { return nombreCubesPoses_ == getNbCubes(); }
    int nbCubesPoses() const { return nombreCubesPoses_; }
    void CubePose() {
        nombreCubesPoses_ +=1;
    }
    
    bool operator==(const CarteAnimal& other) const {
        return nom_ == other.nom_;
    }
};
std::ostream& operator<<(std::ostream& os, const CarteAnimal& ca);

#endif // CARTE_ANIMAL_H
