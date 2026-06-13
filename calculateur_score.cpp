#include "calculateur_score.h"
#include <queue>
#include <map>
#include <algorithm>
#include <set>

CalculateurScore::CalculateurScore(
    const PlateauPersonnel& plateau,
    const std::vector<CarteAnimal>& cartesAnimaux,
    FacePlateau face,
    std::optional<CarteEsprit> carteEsprit
) : plateau_(plateau), cartesAnimaux_(cartesAnimaux), face_(face), carteEsprit_(carteEsprit) {}

const Case* CalculateurScore::getCase(const Hex& pos) const {
    return plateau_.trouverCase(pos.getQ(), pos.getR(), pos.getS());
}

bool CalculateurScore::estDansPlateau(const Hex& pos) const {
    return getCase(pos) != nullptr;
}


bool CalculateurScore::estPile(const Hex& pos, const std::vector<Couleur>& couleurs) const {
    const Case* c = getCase(pos);

    if (c == nullptr) {
        return false;
    }

    const std::vector<Jeton>& pile = c->getPileJetons();

    if (pile.size() != couleurs.size()) {
        return false;
    }

    for (size_t i = 0; i < couleurs.size(); i++) {
        if (pile[i].getCouleur() != couleurs[i]) {
            return false;
        }
    }

    return true;
}

std::vector<Hex> CalculateurScore::getVoisins(const Hex& pos) const {
    std::vector<Hex> candidats = {
        Hex(pos.getQ(),     pos.getR() - 1, pos.getS() + 1),
        Hex(pos.getQ() + 1, pos.getR() - 1, pos.getS()),
        Hex(pos.getQ() + 1, pos.getR(),     pos.getS() - 1),
        Hex(pos.getQ(),     pos.getR() + 1, pos.getS() - 1),
        Hex(pos.getQ() - 1, pos.getR() + 1, pos.getS()),
        Hex(pos.getQ() - 1, pos.getR(),     pos.getS() + 1)
    };

    std::vector<Hex> result;
    for (const auto& h : candidats) {
        if (estDansPlateau(h)) {
            result.push_back(h);
        }
    }
    return result;
}

Score CalculateurScore::calculerScoreTotal() {
    Score score;

    champsVisites_.clear();
    rivieresVisitees_.clear();
    ilesVisitees_.clear();
    groupesVisites_.clear();

    for (const auto& pair : plateau_.getCases()) {
        const Hex& pos = pair.first;

        score.arbres += calculerScoreArbres(pos);
        score.montagnes += calculerScoreMontagnes(pos);
        score.champs += calculerScoreChamps(pos);
        score.batiments += calculerScoreBatiments(pos);

        if (face_ == FacePlateau::A) {
            score.rivieres += calculerScoreRivieres(pos);
        } else {
            std::vector<Hex> ile = trouverIle(pos);
            if (!ile.empty()) {
                score.iles += 5;
            }
        }
        
        if (carteEsprit_.has_value()) {
            if (carteEsprit_->ptsParGroupe()) {
                score.carteEsprit += calculerScoreEspritGroupe(pos);
            } else {
                score.carteEsprit += calculerScoreEsprit(pos);
            }

        }
    }

    for (const auto& carte : cartesAnimaux_) {
        if (carte.estCompletee()) {
            const auto& points = carte.getPoints();
            if (!points.empty()) {
                score.cartesAnimal += points.back();
            }
        }
    }

    return score;
}

int CalculateurScore::calculerScoreArbres(const Hex& pos) {
    if (!estPile(pos, {Couleur::Marron, Couleur::Vert})) {
        return 0;
    }

    int score = 2;
    for (const auto& v : getVoisins(pos)) {
        if (estPile(v, {Couleur::Marron, Couleur::Vert})) {
            score += 1;
        }
    }
    return score;
}

int CalculateurScore::calculerScoreMontagnes(const Hex& pos) {
    if (!estPile(pos, {Couleur::Gris, Couleur::Gris})) {
        return 0;
    }

    int score = 3;
    for (const auto& v : getVoisins(pos)) {
        if (estPile(v, {Couleur::Gris, Couleur::Gris})) {
            score += 1;
        }
    }
    return score;
}

int CalculateurScore::calculerScoreChamps(const Hex& pos) {
    if (!estPile(pos, {Couleur::Jaune}) || champsVisites_.count(pos)) {
        return 0;
    }

    std::vector<Hex> champ = trouverChamp(pos);
    int n = champ.size();

    if (n >= 2) {
        return 5;
    }
    return 0;
}

int CalculateurScore::calculerScoreBatiments(const Hex& pos) {
    if (!estPile(pos, {Couleur::Rouge})) {
        return 0;
    }

    std::set<Couleur> couleursVoisines;
    for (const auto& v : getVoisins(pos)) {
        const Case* c = getCase(v);
        if (c && !c->getPileJetons().empty()) {
            couleursVoisines.insert(c->getPileJetons().back().getCouleur());
        }
    }

    if (couleursVoisines.size() >= 3) {
        return 5;
    }
    if (couleursVoisines.size() == 2) {
        return 2;
    }
    return 0;
}

int CalculateurScore::calculerScoreRivieres(const Hex& pos) {
    if (!estPile(pos, {Couleur::Bleu}) || rivieresVisitees_.count(pos)) {
        return 0;
    }

    std::vector<Hex> riviere = trouverRiviere(pos);
    return scoreRiviereSelonLongueur(riviere.size());
}

int CalculateurScore::scoreRiviereSelonLongueur(int longueur) const {
    if (longueur >= 10) return 20;
    if (longueur >= 7) return 15;
    if (longueur >= 4) return 10;
    if (longueur >= 2) return 5;
    return 0;
}

int CalculateurScore::calculerScoreEsprit(const Hex& pos) {
    if (!carteEsprit_.has_value()) return 0;
    
    const Case* c = getCase(pos);
    if (!c || c->getPileJetons().empty()) return 0;
    
    if (c->getPileJetons().back().getCouleur() == carteEsprit_->getCouleurPoints()) {
        return carteEsprit_->getPoints()[0];
    }
    return 0;
}

int CalculateurScore::calculerScoreEspritGroupe(const Hex& pos) {
    if (!carteEsprit_.has_value() || groupesVisites_.count(pos)) return 0;
    
    const Case* c = getCase(pos);
    if (!c || c->getPileJetons().empty() || c->getPileJetons().back().getCouleur() != carteEsprit_->getCouleurPoints()) return 0;
    
    std::vector<Hex> groupe = trouverGroupe(pos, carteEsprit_->getCouleurPoints());
    if (groupe.size() >= 2) {
        return carteEsprit_->getPoints()[0];
    }
    return 0;
}

std::vector<Hex> CalculateurScore::trouverChamp(const Hex& depart) {
    std::vector<Hex> champ;
    std::queue<Hex> q;
    q.push(depart);
    champsVisites_.insert(depart);

    while (!q.empty()) {
        Hex curr = q.front();
        q.pop();
        champ.push_back(curr);

        for (const auto& v : getVoisins(curr)) {
            if (estPile(v, {Couleur::Jaune}) && !champsVisites_.count(v)) {
                champsVisites_.insert(v);
                q.push(v);
            }
        }
    }
    return champ;
}

std::vector<Hex> CalculateurScore::trouverRiviere(const Hex& depart) {
    std::vector<Hex> riviere;
    std::queue<Hex> q;
    q.push(depart);
    rivieresVisitees_.insert(depart);

    while (!q.empty()) {
        Hex curr = q.front();
        q.pop();
        riviere.push_back(curr);

        for (const auto& v : getVoisins(curr)) {
            if (estPile(v, {Couleur::Bleu}) && !rivieresVisitees_.count(v)) {
                rivieresVisitees_.insert(v);
                q.push(v);
            }
        }
    }
    return riviere;
}

std::vector<Hex> CalculateurScore::trouverIle(const Hex& depart) {
    if (!estPile(depart, {Couleur::Bleu}) || ilesVisitees_.count(depart)) {
        return {};
    }

    std::vector<Hex> riviere;
    std::queue<Hex> q;
    q.push(depart);
    ilesVisitees_.insert(depart);

    bool toucheBord = false;

    while (!q.empty()) {
        Hex curr = q.front();
        q.pop();
        riviere.push_back(curr);
        
        // Simplification pour l'exemple : une île est une rivière isolée
        // On pourrait complexifier la définition selon les règles exactes
    }
    return riviere;
}

std::vector<Hex> CalculateurScore::trouverGroupe(const Hex& depart, Couleur couleur) {
    std::vector<Hex> groupe;
    std::queue<Hex> q;
    q.push(depart);
    groupesVisites_.insert(depart);

    while (!q.empty()) {
        Hex curr = q.front();
        q.pop();
        groupe.push_back(curr);

        for (const auto& v : getVoisins(curr)) {
            const Case* c = getCase(v);
            if (c && !c->getPileJetons().empty() && c->getPileJetons().back().getCouleur() == couleur && !groupesVisites_.count(v)) {
                groupesVisites_.insert(v);
                q.push(v);
            }
        }
    }
    return groupe;
}

ResultatSolo CalculateurScore::calculerResultatSolo() const {
    ResultatSolo res;
    // ... implémentation simplifiée
    return res;
}
