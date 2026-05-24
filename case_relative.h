#ifndef CASE_RELATIVE_H
#define CASE_RELATIVE_H
#include <vector>
#include <string>
#include <sstream>
#include "jeton.h"
#include "include/json.hpp"

using json = nlohmann::json;


class CaseRelative {
private:
    int dq_ = 0, dr_ = 0, ds_ = 0;
    std::vector<Jeton> pile_;
public:
    CaseRelative(int dq = 0, int dr = 0, int ds = 0, const std::vector<Jeton>& pile = {}) : dq_(dq), dr_(dr), ds_(ds), pile_(pile) {} ;
    CaseRelative(const json& data) {
        std::cout<<"test3\n";

        dq_ = data["q"].get<int>();
        dr_ = data["r"].get<int>();
        ds_ = data["s"].get<int>();
        for (const auto& item : data["jetons"]) {
            pile_.emplace_back(Jeton(item.get<Couleur>()));
        }
    }
        
    ~CaseRelative() = default;
    int getDq() const { return dq_; }
    int getDr() const { return dr_; }
    int getDs() const { return ds_; }
    const std::vector<Jeton>& getPile() const { return pile_; }
    void ajouterCaseRelative(const CaseRelative& c) {
        dq_ += c.dq_;
        dr_ += c.dr_;
        ds_ += c.ds_;
        pile_.insert(pile_.end(), c.pile_.begin(), c.pile_.end());
    }
    bool estVide() const { return pile_.empty(); }
};
#endif // CASE_RELATIVE_H
