#ifndef PIOCHE_ANIMAL_H
#define PIOCHE_ANIMAL_H

#include <vector>
#include <algorithm>
#include <random>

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
    void initialiserJSON(const json& data) {
        if (!data.is_array()) {
            throw std::invalid_argument("initialiserJSON attend un tableau JSON");
        }

        cartesCachees_.clear();

        for (const auto& element : data) {
            cartesCachees_.emplace_back(element);
        }
        
        std::random_device rd;
        std::mt19937 g(rd());
        std::shuffle(cartesCachees_.begin(), cartesCachees_.end(), g);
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

