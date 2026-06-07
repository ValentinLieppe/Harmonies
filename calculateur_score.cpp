#include "calculateur_score.h"
#include <queue>
#include <map>
#include <algorithm>
#include <set>

CalculateurScore::CalculateurScore(
    const PlateauPersonnel& plateau,
    const std::vector<CarteAnimal>& cartesAnimaux,
    FacePlateau face
) : plateau_(plateau), cartesAnimaux_(cartesAnimaux), face_(face) {}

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

    std::vector<Hex> voisins;

    for (const Hex& h : candidats) {
        if (estDansPlateau(h)) {
            voisins.push_back(h);
        }
    }

    return voisins;
}

int CalculateurScore::calculerScoreArbres(const Hex& pos) {
    if (estPile(pos, {Couleur::Vert})) {
        return 1;
    }

    if (estPile(pos, {Couleur::Marron, Couleur::Vert})) {
        return 3;
    }

    if (estPile(pos, {Couleur::Marron, Couleur::Marron, Couleur::Vert})) {
        return 7;
    }

    return 0;
}

int CalculateurScore::calculerScoreMontagnes(const Hex& pos) {
    bool estMontagne =
        estPile(pos, {Couleur::Gris}) ||
        estPile(pos, {Couleur::Gris, Couleur::Gris}) ||
        estPile(pos, {Couleur::Gris, Couleur::Gris, Couleur::Gris});

    if (!estMontagne) {
        return 0;
    }

    bool aVoisinMontagne = false;

    for (const Hex& voisin : getVoisins(pos)) {
        if (estPile(voisin, {Couleur::Gris}) ||
            estPile(voisin, {Couleur::Gris, Couleur::Gris}) ||
            estPile(voisin, {Couleur::Gris, Couleur::Gris, Couleur::Gris})) {
            aVoisinMontagne = true;
        }
    }

    if (!aVoisinMontagne) {
        return 0;
    }

    if (estPile(pos, {Couleur::Gris})) {
        return 1;
    }

    if (estPile(pos, {Couleur::Gris, Couleur::Gris})) {
        return 3;
    }

    if (estPile(pos, {Couleur::Gris, Couleur::Gris, Couleur::Gris})) {
        return 7;
    }

    return 0;
}

std::vector<Hex> CalculateurScore::trouverChamp(const Hex& depart) {
    std::vector<Hex> champ;

    if (!estPile(depart, {Couleur::Jaune})) {
        return champ;
    }

    champsVisites_.insert(depart);
    champ.push_back(depart);

    for (const Hex& voisin : getVoisins(depart)) {

        if (champsVisites_.find(voisin) == champsVisites_.end()
            && estPile(voisin, {Couleur::Jaune})) {

            std::vector<Hex> suite = trouverChamp(voisin);

            champ.insert(
                champ.end(),
                suite.begin(),
                suite.end()
            );
        }
    }

    return champ;
}

int CalculateurScore::calculerScoreChamps(const Hex& pos) {

    if (!estPile(pos, {Couleur::Jaune})) {
        return 0;
    }

    if (champsVisites_.find(pos) != champsVisites_.end()) {
        return 0;
    }

    std::vector<Hex> champ = trouverChamp(pos);

    if (champ.size() >= 2) {
        return 5;
    }

    return 0;
}

int CalculateurScore::calculerScoreBatiments(const Hex& pos) {
    bool estBatiment =
        estPile(pos, {Couleur::Rouge, Couleur::Rouge}) ||
        estPile(pos, {Couleur::Gris, Couleur::Rouge}) ||
        estPile(pos, {Couleur::Marron, Couleur::Rouge});

    if (!estBatiment) {
        return 0;
    }

    std::set<Couleur> couleursAutour;

    for (const Hex& voisin : getVoisins(pos)) {
        const Case* c = getCase(voisin);

        if (c != nullptr && !c->estVide()) {
            couleursAutour.insert(c->getPileJetons().back().getCouleur());
        }
    }

    if (couleursAutour.size() >= 3) {
        return 5;
    }

    return -2;
}

std::vector<Hex> CalculateurScore::trouverRiviere(const Hex& depart) {
    std::vector<Hex> riviere;

    if (!estPile(depart, {Couleur::Bleu})) {
        return riviere;
    }

    rivieresVisitees_.insert(depart);
    riviere.push_back(depart);

    for (const Hex& voisin : getVoisins(depart)) {
        if (rivieresVisitees_.find(voisin) == rivieresVisitees_.end()
            && estPile(voisin, {Couleur::Bleu})) {

            std::vector<Hex> suite = trouverRiviere(voisin);

            riviere.insert(
                riviere.end(),
                suite.begin(),
                suite.end()
            );
        }
    }

    return riviere;
}

int CalculateurScore::distanceMinimaleDansRiviere(
    const Hex& depart,
    const Hex& arrivee,
    const std::set<Hex>& casesRiviere
) const {
    std::queue<Hex> file;
    std::map<Hex, int> distances;

    file.push(depart);
    distances[depart] = 1;

    while (!file.empty()) {
        Hex courant = file.front();
        file.pop();

        if (courant == arrivee) {
            return distances[courant];
        }

        for (const Hex& voisin : getVoisins(courant)) {
            if (casesRiviere.find(voisin) != casesRiviere.end()
                && distances.find(voisin) == distances.end()) {

                distances[voisin] = distances[courant] + 1;
                file.push(voisin);
            }
        }
    }

    return 0;
}

int CalculateurScore::calculerScoreRivieres(const Hex& pos) {
    if (!estPile(pos, {Couleur::Bleu})) {
        return 0;
    }

    if (rivieresVisitees_.find(pos) != rivieresVisitees_.end()) {
        return 0;
    }

    std::vector<Hex> riviere = trouverRiviere(pos);

    std::set<Hex> casesRiviere(
        riviere.begin(),
        riviere.end()
    );

    int meilleureLongueurDansCetteRiviere = 0;

    for (const Hex& depart : riviere) {
        for (const Hex& arrivee : riviere) {
            int distance = distanceMinimaleDansRiviere(
                depart,
                arrivee,
                casesRiviere
            );

            meilleureLongueurDansCetteRiviere = std::max(
                meilleureLongueurDansCetteRiviere,
                distance
            );
        }
    }

    return scoreRiviereSelonLongueur(meilleureLongueurDansCetteRiviere);
}
int CalculateurScore::scoreRiviereSelonLongueur(int longueur) const {
    if (longueur <= 1) return 0;
    if (longueur == 2) return 2;
    if (longueur == 3) return 5;
    if (longueur == 4) return 8;
    if (longueur == 5) return 11;
    if (longueur == 6) return 15;

    return 15 + (longueur - 6) * 4;
}

std::vector<Hex> CalculateurScore::trouverIle(const Hex& depart) {
    std::vector<Hex> ile;

    if (estPile(depart, {Couleur::Bleu})) {
        return ile;
    }

    ilesVisitees_.insert(depart);
    ile.push_back(depart);

    for (const Hex& voisin : getVoisins(depart)) {
        if (ilesVisitees_.find(voisin) == ilesVisitees_.end()
            && !estPile(voisin, {Couleur::Bleu})) {

            std::vector<Hex> suite = trouverIle(voisin);
            ile.insert(ile.end(), suite.begin(), suite.end());
        }
    }

    return ile;
}

int calculerScoreEsprit(const Hex& pos){
    if(carteEsprit_.couleurPts_ == Couleur::Vert){
        if (estPile(pos, {Couleur::Vert})) {
            return carteEsprit_.points_[0];
        }
        if (estPile(pos, {Couleur::Marron, Couleur::Vert})) {
            return carteEsprit_.points_[1];
        }
        if (estPile(pos, {Couleur::Marron, Couleur::Marron, Couleur::Vert})) {
            return carteEsprit_.points_[2];
        }
        return 0;
    }
    if(carteEsprit_.couleurPts_ == Couleur::Gris){
        if (estPile(pos, {Couleur::Gris})) {
            return carteEsprit_.points_[0];
        }
        if (estPile(pos, {Couleur::Gris, Couleur::Gris})) {
            return carteEsprit_.points_[1];
        }
        if (estPile(pos, {Couleur::Gris, Couleur::Gris, Couleur::Gris})) {
            return carteEsprit_.points_[2];
        }
        return 0;
    }
    if(carteEsprit_.couleurPts_ == Couleur::Rouge){
        if (estPile(pos, {Couleur::Rouge, Couleur::Rouge}) || estPile(pos, {Couleur::Marron, Couleur::Rouge}) || 
            estPile(pos, {Couleur::Gris, Couleur::Rouge})) {
            return carteEsprit_.points_[1];
        }
        return 0;
    }
    if(carteEsprit_.couleurPts_ == Couleur::Jaune){
        if (estPile(pos, {Couleur::Jaune})) {
            return carteEsprit_.points_[0];
        }
        return 0;
    }
    if(carteEsprit_.couleurPts_ == Couleur::Bleu){
        if (estPile(pos, {Couleur::Bleu})) {
            return carteEsprit_.points_[0];
        }
        return 0;
    }
}

std::vector<Hex> CalculateurScore::trouverGroupe(const Hex& depart, Couleur couleur) {
    bool estArbre =
        estPile(pos, {Couleur::Vert}) ||
        estPile(pos, {Couleur::Marron, Couleur::Vert}) ||
        estPile(pos, {Couleur::Marron, Couleur::Marron, Couleur::Vert});
    bool estMontagne =
        estPile(pos, {Couleur::Gris}) ||
        estPile(pos, {Couleur::Gris, Couleur::Gris}) ||
        estPile(pos, {Couleur::Gris, Couleur::Gris, Couleur::Gris});
    bool estBatiment =
        estPile(pos, {Couleur::Rouge, Couleur::Rouge}) ||
        estPile(pos, {Couleur::Gris, Couleur::Rouge}) ||
        estPile(pos, {Couleur::Marron, Couleur::Rouge});
    std::vector<Hex> groupe;
    groupesVisites_.insert(depart);
    groupe.push_back(depart);
    if(couleur == Couleur::Vert){
        for (const Hex& voisin : getVoisins(depart)) {
            if (groupesVisites_.find(voisin) == groupesVisites_.end() && estArbre(voisin)) {
                std::vector<Hex> suite = trouverGroupe(voisin, couleur);
                groupe.insert(groupe.end(), suite.begin(), suite.end());
            }
        }
    }
    if(couleur == Couleur::Gris){
        for (const Hex& voisin : getVoisins(depart)) {
            if (groupesVisites_.find(voisin) == groupesVisites_.end() && estMontagne(voisin)) {
                std::vector<Hex> suite = trouverGroupe(voisin, couleur);
                groupe.insert(groupe.end(), suite.begin(), suite.end());
            }
        }
    }
    if(couleur == Couleur::Rouge){
        for (const Hex& voisin : getVoisins(depart)) {
        if (groupesVisites_.find(voisin) == groupesVisites_.end() && estBatiment(voisin)) {
            std::vector<Hex> suite = trouverGroupe(voisin, couleur);
            groupe.insert(
                groupe.end(), suite.begin(), suite.end()
            );
            }
        }
    }
    for (const Hex& voisin : getVoisins(depart)) {
        if (groupesVisites_.find(voisin) == groupesVisites_.end()
            && estPile(voisin, {couleur})) {
            std::vector<Hex> suite = trouverGroupe(voisin, couleur);
            groupe.insert(
                groupe.end(),
                suite.begin(),
                suite.end()
            );
        }
    }
    return groupe;
}

int CalculateurScore::calculerScoreEspritGroupe(const Hex& pos) {
    bool estArbre =
        estPile(pos, {Couleur::Vert}) ||
        estPile(pos, {Couleur::Marron, Couleur::Vert}) ||
        estPile(pos, {Couleur::Marron, Couleur::Marron, Couleur::Vert});
    bool estMontagne =
        estPile(pos, {Couleur::Gris}) ||
        estPile(pos, {Couleur::Gris, Couleur::Gris}) ||
        estPile(pos, {Couleur::Gris, Couleur::Gris, Couleur::Gris});
    bool estBatiment =
        estPile(pos, {Couleur::Rouge, Couleur::Rouge}) ||
        estPile(pos, {Couleur::Gris, Couleur::Rouge}) ||
        estPile(pos, {Couleur::Marron, Couleur::Rouge});
    if(carteEsprit_.couleurPts_ == Couleur::Vert && !estArbre(pos)) return 0;
    if(carteEsprit_.couleurPts_ == Couleur::Gris && !estMontagne(pos)) return 0;
    if(carteEsprit_.couleurPts_ == Couleur::Rouge && !estBatiment(pos)) return 0;
    if(carteEsprit_.couleurPts_ != Couleur::Vert && carteEsprit_.couleurPts_ != Couleur::Gris && 
        carteEsprit_.couleurPts_ != Couleur::Rouge && !estPile(pos, {carteEsprit_.couleurPts_})) return 0;
    if (groupesVisites_.find(pos) != groupesVisites_.end()) {
        return 0;
    }
    std::vector<Hex> groupe = trouverGroupe(pos, carteEsprit_.couleurPts_);
    if (groupe.size() == 1) {
        return carteEsprit_.points_[0];
    }
    if (groupe.size() == 2) {
        return carteEsprit_.points_[1];
    }
    if (groupe.size() >= 3) {
        return carteEsprit_.points_[2];
    }
    return 0;
}

Score CalculateurScore::calculerScoreTotal() {
    Score score;

    champsVisites_.clear();
    rivieresVisitees_.clear();
    ilesVisitees_.clear();

    for (const auto& pair : plateau_.getCases()) {
        const Hex& pos = pair.first;

        score.arbres += calculerScoreArbres(pos);
        score.montagnes += calculerScoreMontagnes(pos);
        score.batiments += calculerScoreBatiments(pos);
        score.champs += calculerScoreChamps(pos);

        if (face_ == FacePlateau::A) {
            score.rivieres = std::max(
                score.rivieres,
                calculerScoreRivieres(pos)
            );
        }
        else {
            if (!estPile(pos, {Couleur::Bleu})
                && ilesVisitees_.find(pos) == ilesVisitees_.end()) {

                std::vector<Hex> ile = trouverIle(pos);

                if (!ile.empty()) {
                    score.iles += 5;
                }
            }
        }
    }

    if (face_ == FacePlateau::A) {
        score.iles = 0;
    }
    else {
        score.rivieres = 0;
    }

    //Ajouter ici vérification s'il y a bien une carte esprit
    if(carteEsprit_.ptsParGroupe_) score.carteEsprit += calculerScoreEspritGroupe;
    else score.carteEsprit += calculerScoreEsprit;

    score.cartesAnimal = 0;

    return score;
}

int CalculateurScore::calculerEtoilesScoreSolo(int score) const {
    if (score >= 160) return 8;
    if (score >= 150) return 7;
    if (score >= 140) return 6;
    if (score >= 130) return 5;
    if (score >= 110) return 4;
    if (score >= 90) return 3;
    if (score >= 70) return 2;
    if (score >= 40) return 1;

    return 0;
}

ResultatSolo CalculateurScore::calculerResultatSolo() const {
    CalculateurScore calculateur(
        plateau_,
        cartesAnimaux_,
        face_
    );

    Score scoreNormal = calculateur.calculerScoreTotal();

    ResultatSolo resultat;

    resultat.score = scoreNormal.total();
    resultat.etoilesScore = calculerEtoilesScoreSolo(resultat.score);

    if (face_ == FacePlateau::A) {
        resultat.etoilesFace = 1;
    } else {
        resultat.etoilesFace = 0;
    }


    resultat.etoilesNature = 0;

    resultat.etoilesTotales =
        resultat.etoilesScore +
        resultat.etoilesFace +
        resultat.etoilesNature;

    return resultat;
}
