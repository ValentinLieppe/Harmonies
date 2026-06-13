#ifndef JOUEUR_H
#define JOUEUR_H

#include <string>
#include <vector>
#include <algorithm>
#include <stdexcept>
#include <optional>

#include "plateau_personnel.h"
#include "carte_animal.h"

class Joueur {
private:
    std::string nom_;
    PlateauPersonnel plateau_;
    std::vector<CarteAnimal> cartesAnimauxActives_;
    std::vector<CarteAnimal> cartesAnimauxCompletees_;
    std::optional<CarteEsprit> carteEsprit_;

public:
    Joueur(const std::string& nom, const PlateauPersonnel& plateau)
        : nom_(nom), plateau_(plateau), carteEsprit_(std::nullopt) {}

    const std::string& getNom() const;

    PlateauPersonnel& getPlateau() { return plateau_; }
    const PlateauPersonnel& getPlateau() const { return plateau_; }

    bool peutPrendreCarte() const {
        int count = (int)cartesAnimauxActives_.size();
        if (carteEsprit_.has_value() && !carteEsprit_->estCompletee()) {
            count++;
        }
        return count < 4;
    }

    void ajouterCarteActive(const CarteAnimal& carte) {
        if (!peutPrendreCarte()) {
            throw std::runtime_error("Maximum de 4 cartes actives atteint");
        }
        cartesAnimauxActives_.push_back(carte);
    }

    std::vector<CarteAnimal>& getCartesActives() {
        return cartesAnimauxActives_;
    }

    const std::vector<CarteAnimal>& getCartesActives() const {
        return cartesAnimauxActives_;
    }

    const std::vector<CarteAnimal>& getCartesCompletees() const {
        return cartesAnimauxCompletees_;
    }

    void completerCarte(const CarteAnimal& carte) {
        auto it = std::find(cartesAnimauxActives_.begin(),
                            cartesAnimauxActives_.end(),
                            carte);

        if (it != cartesAnimauxActives_.end()) {
            cartesAnimauxCompletees_.push_back(*it);
            cartesAnimauxActives_.erase(it);
        }
    }

    void setCarteEsprit(const CarteEsprit& carte) {
        if (!peutPrendreCarte()) {
             throw std::runtime_error("Maximum de 4 cartes actives atteint");
        }
        carteEsprit_ = carte;
    }

    std::optional<CarteEsprit>& getCarteEsprit() {
        return carteEsprit_;
    }

    const std::optional<CarteEsprit>& getCarteEsprit() const {
        return carteEsprit_;
    }
};

#endif
