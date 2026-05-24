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
    int emplacementsCubesAnimal_ = 0;
    std::vector<int> points_;
    Motif motif_;
    std::vector<CubeAnimal> cubes_;
public:
    explicit CarteAnimal(const std::string& nom, int nbCubes, const std::vector<int>& pts, const Motif& m)
        : nom_(nom), emplacementsCubesAnimal_(nbCubes), points_(pts), motif_(m) {}
    ~CarteAnimal() = default;

    // Construction a partir d'un JSON
    explicit CarteAnimal(const json& data){
        std::cout<<"test1\n";
        nom_ = data.value("nom","probleme_nom_carte");
        emplacementsCubesAnimal_ = data.value("emplacementsCubesAnimal", 0);
        points_ = data.value("points", std::vector<int>());
        motif_ = Motif(data.value("motif", json()));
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
