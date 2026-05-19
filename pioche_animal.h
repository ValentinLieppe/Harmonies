#ifndef PIOCHE_ANIMAL_H
#define PIOCHE_ANIMAL_H

#include <vector>

#include "carte_animal.h"

class PiocheAnimal {
private:
    std::vector<CarteAnimal> cartesCachees_;
    PiocheAnimal() = default;
    explicit PiocheAnimal(const std::vector<CarteAnimal>& cartes) : cartesCachees_(cartes) {}
public:
    ~PiocheAnimal() = default;
    PiocheAnimal(const PiocheAnimal&) = delete;
    PiocheAnimal& operator=(const PiocheAnimal&) = delete;

    static PiocheAnimal& getInstance() {
        static PiocheAnimal instance;
        return instance;
    }
    
    std::vector<CarteAnimal>& getCartes() { return cartesCachees_; }
    
    void ajouterCarte(const CarteAnimal& carte) { cartesCachees_.push_back(carte); }
    
    bool estVide() const { return cartesCachees_.empty(); }
    
    CarteAnimal piocher() {
        if (cartesCachees_.empty()) {
            throw std::runtime_error("Pioche vide : impossible de piocher une carte");
        }

        CarteAnimal c = cartesCachees_.back();
        cartesCachees_.pop_back();
        return c;
    }
};

#endif // PIOCHE_ANIMAL_H
