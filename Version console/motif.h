#ifndef MOTIF_H
#define MOTIF_H
#include <vector>
#include "case_relative.h"
#include "include/json.hpp"

using json = nlohmann::json;

class Motif {
private:
    std::vector<CaseRelative> cases_;

public:
    Motif() = default;
    explicit Motif(const std::vector<CaseRelative>& cases) : cases_(cases) {}
    Motif(const json& chaine) {
        // Recuperation des cases relatives en utilisant le constructeur de CaseRelative
        for (const auto& item : chaine) {
            cases_.emplace_back(CaseRelative(item.get<json>()));
        }
        // get<json> gere les erreurs de conversion
    }

    const std::vector<CaseRelative>& getCases() const {
        return cases_;
    }
    
    void ajouterCaseRelative(const CaseRelative& c) {
        cases_.push_back(c);
    }

    bool estVide() const {
        return cases_.empty();
    }
};
#endif // MOTIF_H
