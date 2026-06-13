#ifndef JOUEUR_H
#define JOUEUR_H
#include <string>

#include "plateau_personnel.h"
#include <algorithm>
#include "carte_animal.h"
#include <optional>

class Joueur {
private:
    std::string nom_;
    PlateauPersonnel plateau_;
    std::vector<CarteAnimal> cartesAnimauxActives_;
    std::vector<CarteAnimal> cartesAnimauxCompletees_;
    std::optional<CarteEsprit> spiritCard_;
public:
    Joueur(const std::string& nom, const PlateauPersonnel& plateau) 
        : nom_(nom), plateau_(plateau), cartesAnimauxActives_(), cartesAnimauxCompletees_(), spiritCard_(std::nullopt) {}

    const std::string& getNom() const;
    PlateauPersonnel& getPlateau() {return plateau_;}
    const PlateauPersonnel& getPlateau() const { return plateau_; }
    
    void ajouterCarteActive(const CarteAnimal& carte) {
        if (!peutPrendreCarte()) {
            throw std::runtime_error("Maximum de 4 cartes actives atteint");
        }
        cartesAnimauxActives_.push_back(carte);
    }

    void setSpiritCard(const CarteEsprit& carte) {
        if (!peutPrendreCarte()) {
             throw std::runtime_error("Maximum de 4 cartes actives atteint");
        }
        spiritCard_ = carte;
    }

    std::optional<CarteEsprit>& getSpiritCard() { return spiritCard_; }
    const std::optional<CarteEsprit>& getSpiritCard() const { return spiritCard_; }
    
    bool peutPrendreCarte() const {
        int count = cartesAnimauxActives_.size();
        if (spiritCard_.has_value() && !spiritCard_->estCompletee()) {
            count++;
        }
        return count < 4;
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
};

#endif // JOUEUR_H
