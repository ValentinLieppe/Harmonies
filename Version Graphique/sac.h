//
//  sac.h
//  Harmonies
//
//  Created by Valentin Lieppe on 06/05/2026.
//

#ifndef SAC_H
#define SAC_H

#include <vector>
#include "jeton.h"

#include <algorithm>
#include <random>

class Sac {
private:
    std::vector<Jeton> jetons_;
    Sac() = default;
    explicit Sac(const std::vector<Jeton>& jetons) : jetons_(jetons) {}
public:
    ~Sac() = default;
    Sac(const Sac&) = delete;
    Sac& operator=(const Sac&) = delete;

    static Sac& getInstance() {
        static Sac instance;
        return instance;
    }
    
    const std::vector<Jeton>& getJetons() const { return jetons_; }
    std::vector<Jeton>& getJetons() { return jetons_; }
    void ajouterJeton(const Jeton& jeton) { jetons_.push_back(jeton); }
    bool estVide() const { return jetons_.empty(); }
    void initialiser() {
        jetons_.clear();

        for (int i = 0; i < 23; i++) jetons_.emplace_back(Couleur::Bleu);
        for (int i = 0; i < 23; i++) jetons_.emplace_back(Couleur::Gris);
        for (int i = 0; i < 21; i++) jetons_.emplace_back(Couleur::Marron);
        for (int i = 0; i < 19; i++) jetons_.emplace_back(Couleur::Vert);
        for (int i = 0; i < 19; i++) jetons_.emplace_back(Couleur::Jaune);
        for (int i = 0; i < 15; i++) jetons_.emplace_back(Couleur::Rouge);
        
        // Mélange
        std::random_device rd;
        std::mt19937 gen(rd());
        std::shuffle(jetons_.begin(), jetons_.end(), gen);
    }
    GroupeJetons piocher() {
        if (jetons_.size() < 3) {
            throw std::runtime_error("Pas assez de jetons dans le sac pour piocher un groupe");
        }

        std::vector<Jeton> tirage;

        for (int i = 0; i < 3; i++) {
            tirage.push_back(jetons_.back());
            jetons_.pop_back();
        }

        return GroupeJetons(tirage);
    }
};

#endif // SAC_H
