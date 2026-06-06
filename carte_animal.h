#ifndef CARTE_ANIMAL_H
#define CARTE_ANIMAL_H

#include <vector>
#include "motif.h"
#include "cube_animal.h"
#include "jeton.h"
#include "include/json.hpp"

using json = nlohmann::json;

class Carte{
private:
    std::string nom_;
    Motif motif_;
    int nombreCubesPoses_ = 0;
    std::vector<size_t> points_;
public:
    explicit Carte(const std::string& nom, int nbCubes, const std::vector<size_t>& pts, const Motif& m)
        : nom_(nom), nombreCubesPoses_(nbCubes), points_(pts), motif_(m) {}
    ~Carte() = default;

    // Construction a partir d'un JSON
    explicit Carte(const json& data);
    
    bool operator==(const CarteAnimal& other) const {
        return nom_ == other.nom_;
    }
    const std::string& getNom() const { return nom_; }
    size_t getNbCubes() const { return cubes_.size(); }
    const std::vector<size_t>& getPoints() const { return points_; }
    const Motif& getMotif() const { return motif_; }
    virtual bool estCompletee() const = 0;
};

class CarteAnimal : public Carte{
private:
    std::vector<CubeAnimal> cubes_;
public:
    explicit CarteAnimal(const std::string& nom, int nbCubes, const std::vector<size_t>& pts, const Motif& m)
        : Carte(nom, nbCubes, pts, m) {}

    // Construction a partir d'un JSON
    explicit CarteAnimal(const json& data) : Carte(data);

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

class CarteEsprit : public Class{
private:
    CubeEsprit cube_;
    Couleur couleurPts_;
    bool ptsParGroupe_;
public:
    explicit CarteEsprit(const std::string& nom, int nbCubes, const std::vector<size_t>& pts, const Motif& m, Couleur c, bool groupe)
        : Carte(nom, nbCubes, pts, m), couleurPts_(c), ptsParGroupe_(groupe) {}

    CubeEsprit getCube() {return cube_;}
    Couleur getCouleurPoints() {return couleurPts_}
    bool ptsParGroupe() {return ptsParGroupe_}
    void initialiserCube() {}
    bool estCompletee() const {return cube_.estPlace();}
};

#endif // CARTE_ANIMAL_H
