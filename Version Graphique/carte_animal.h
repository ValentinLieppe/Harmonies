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
    size_t nombreCubesPoses_ = 0;
    std::vector<size_t> points_;
public:
    explicit Carte(const std::string& nom, int nbCubes, const std::vector<size_t>& pts, const Motif& m)
        : nom_(nom), motif_(m), nombreCubesPoses_(static_cast<size_t>(nbCubes)), points_(pts) {}
    virtual ~Carte() = default;

    // Construction a partir d'un JSON
    explicit Carte(const json& data);
    
    bool operator==(const Carte& other) const {
        return nom_ == other.nom_;
    }
    const std::string& getNom() const { return nom_; }
    const std::vector<size_t>& getPoints() const { return points_; }
    const Motif& getMotif() const { return motif_; }
    size_t nbCubesPoses() const { return nombreCubesPoses_; }
    
    void CubePose() {
        nombreCubesPoses_ +=1;
    }
    
    size_t getNbCubes() const { return points_.size();}

    virtual bool estCompletee() const = 0;
};

class CarteAnimal : public Carte{
private:
    std::vector<CubeAnimal> cubes_;
public:
    explicit CarteAnimal(const std::string& nom, int nbCubes, const std::vector<size_t>& pts, const Motif& m)
        : Carte(nom, nbCubes, pts, m) {}

    // Construction a partir d'un JSON
    explicit CarteAnimal(const json& data);

    std::vector<CubeAnimal>& getCubes() { return cubes_; }
    void initialiserCubes() {}
    bool estCompletee() const { return nbCubesPoses() == getNbCubes(); }
    
    bool operator==(const CarteAnimal& other) const {
        return getNom() == other.getNom();
    }
    
    size_t getScore() const {
        if (nbCubesPoses() == 0) {
            return 0;
        }
    
        size_t index = nbCubesPoses() - 1;
    
        if (index >= getPoints().size()) {
            return 0;
        }
    
        return getPoints()[index];
    }
};
std::ostream& operator<<(std::ostream& os, const Carte& ca);

class CarteEsprit : public Carte {
private:
    CubeEsprit cube_;
    Couleur couleurPts_;
    bool ptsParGroupe_;

public:
    CarteEsprit()
        : Carte("Esprit", 0, {0}, Motif()),
          cube_(),
          couleurPts_(Couleur::Gris),
          ptsParGroupe_(false) {}

    explicit CarteEsprit(
        const std::string& nom,
        int nbCubes,
        const std::vector<size_t>& pts,
        const Motif& m,
        Couleur c,
        bool groupe
    )
        : Carte(nom, nbCubes, pts, m),
          cube_(Hex(), m),
          couleurPts_(c),
          ptsParGroupe_(groupe) {}

    explicit CarteEsprit(const json& data);

    CubeEsprit& getCube() { return cube_; }
    const CubeEsprit& getCube() const { return cube_; }

    Couleur getCouleurPoints() const { return couleurPts_; }
    bool ptsParGroupe() const { return ptsParGroupe_; }

    void initialiserCube() {}

    bool estCompletee() const override {
        return cube_.estPlace();
    }
};

#endif // CARTE_ANIMAL_H
