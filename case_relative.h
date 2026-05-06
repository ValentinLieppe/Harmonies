#ifndef CASE_RELATIVE_H
#define CASE_RELATIVE_H
#include <vector>
#include "jeton.h"
class CaseRelative {
private:
    int dq_ = 0, dr_ = 0, ds_ = 0;
    std::vector<Couleur> pile_;
public:
    CaseRelative(int dq = 0, int dr = 0, int ds = 0, const std::vector<Couleur>& pile = {}) : dq_(dq), dr_(dr), ds_(ds), pile_(pile) {}
    ~CaseRelative() = default;
    int getDq() const { return dq_; }
    int getDr() const { return dr_; }
    int getDs() const { return ds_; }
    const std::vector<Couleur>& getPile() const { return pile_; }
    void ajouterCaseRelative(const CaseRelative& c) {
        dq_ += c.dq_;
        dr_ += c.dr_;
        ds_ += c.ds_;
        pile_.insert(pile_.end(), c.pile_.begin(), c.pile_.end());
    }
    bool estVide() const { return pile_.empty(); }
};
#endif // CASE_RELATIVE_H
