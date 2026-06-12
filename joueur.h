#ifndef JOUEUR_H
#define JOUEUR_H
#include <string>

#include "plateau_personnel.h"
#include <algorithm>
#include "carte_animal.h"

class Joueur {
private:
    std::string nom_;
    PlateauPersonnel plateau_;
    std::vector<CarteAnimal> cartesAnimauxActives_;
    std::vector<CarteAnimal> cartesAnimauxCompletees_;
    CarteEsprit carteEsprit_;
public:
    Joueur(const std::string& nom, const PlateauPersonnel& plateau) : nom_(nom), plateau_(plateau), cartesAnimauxActives_(), cartesAnimauxCompletees_() {}

    const std::string& getNom() const;
    PlateauPersonnel& getPlateau() {return plateau_;}
    const PlateauPersonnel& getPlateau() const { return plateau_; }
    
    void ajouterCarteActive(const CarteAnimal& carte) {

        if (cartesAnimauxActives_.size() >= 4) {
            throw std::runtime_error(
                "Maximum de 4 cartes actives atteint"
            );
        }

        cartesAnimauxActives_.push_back(carte);
    }
    
    
    
    bool peutPrendreCarte() const {
        return cartesAnimauxActives_.size() < 4;
    }
    if (!peutPrendreCarte()) {
        throw std::runtime_error(
            "Maximum de cartes actives atteint"
        );
    }

    cartesAnimauxActives_.push_back(carte);
}
    
    
   bool peutPrendreCarte() const {
    if (carteEsprit_.estCompletee()) {
        return cartesAnimauxActives_.size() < 4;
    }

    return cartesAnimauxActives_.size() < 3;
}
    
    std::vector<CarteAnimal>& getCartesActives() {
        return cartesAnimauxActives_;
    }

    const std::vector<CarteAnimal>& getCartesActives() const {
        return cartesAnimauxActives_;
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
    carteEsprit_ = carte;
 }

    CarteEsprit& getCarteEsprit() {
        return carteEsprit_;
    }

    const CarteEsprit& getCarteEsprit() const {
        return carteEsprit_;
    }
};

#endif // JOUEUR_H

