#ifndef MOTIF_H
#define MOTIF_H
#include <vector>
#include "case_relative.h"
class Motif {
private:
    std::vector<CaseRelative> cases_;

public:
    Motif() = default;
    explicit Motif(const std::vector<CaseRelative>& cases) : cases_(cases) {}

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
