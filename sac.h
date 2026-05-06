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
    void ajouterJeton(const Jeton& jeton) { jetons_.push_back(jeton); }
    bool estVide() const { return jetons_.empty(); }
    GroupeJetons piocher() {
        GroupeJetons groupe(jetons_);
        jetons_.clear();
        return groupe;
    }
};

#endif // SAC_H
