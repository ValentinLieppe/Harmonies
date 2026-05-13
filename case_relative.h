#ifndef CASE_RELATIVE_H
#define CASE_RELATIVE_H
#include <vector>
#include <string>
#include <sstream>
#include "jeton.h"


class CaseRelative {
private:
    int dq_ = 0, dr_ = 0, ds_ = 0;
    std::vector<Couleur> pile_;
public:
    CaseRelative(int dq = 0, int dr = 0, int ds = 0, const std::vector<Couleur>& pile = {}) : dq_(dq), dr_(dr), ds_(ds), pile_(pile) {} ;
    CaseRelative(const std::string& str) {
        if (str[0] == '(') {
            std::string nombre = "";
            size_t i = 1; 
            std::vector<int> coordonnees;
            while (str[i] != ')' && i < str.size()) {
                if (str[i] == ',') {
                    if (nombre.empty()) {
                        throw std::invalid_argument("Format de chaîne invalide pour les coordonnées de CaseRelative : il n'y a pas de nombre avant la virgule.");
                    }
                    coordonnees.push_back(std::stoi(nombre));
                    nombre.clear();
                }
                else {
                    nombre += str[i];
                }
                i++;
            }
            // Erreur s'il n'y a pas de parenthèse fermante 
            if (i >= str.size()) {
                throw std::invalid_argument("Format de chaîne invalide pour les coordonnées de CaseRelative : il n'y a pas de parenthèse fermante.");
            }

            // On ajoute la dernière coordonnée 
            if (nombre.empty()) {
                        throw std::invalid_argument("Format de chaîne invalide pour les coordonnées de CaseRelative : il n'y a pas de nombre après la dernière virgule.");
            }
            coordonnees.push_back(std::stoi(nombre));

            // On renvoie une erreur si le nombre de coordonnées n'est pas égal à 3
            if (coordonnees.size() != 3) {
                throw std::invalid_argument("Format de chaîne invalide pour les coordonnées de CaseRelative : le nombre de coordonnées n'est pas égal à 3.");
            }

            // On recupere nombre et size pour la pile de jetons
            nombre.clear();
            i = 0;
            str.substr(i + 1); // On enlève la partie des coordonnées de la chaîne


            if (str[0] == '[') {
                while (str[i] != ']' && i < str.size()) {
                if (str[i] == ',') {
                    if (nombre.empty()) {
                        throw std::invalid_argument("Format de chaîne invalide pour les coordonnées de CaseRelative : il n'y a pas de nombre/couleur avant la virgule.");
                    }
                    pile_.push_back(Couleur(std::stoi(nombre)));
                    nombre.clear();
                    }
                else {
                    nombre += str[i];
                    }
                i++;
                }

                // erreur il n'y a pas de crochet fermant
                if (i >= str.size()) {
                    throw std::invalid_argument("Format de chaîne invalide pour les coordonnées de CaseRelative : il n'y a pas de crochet fermant pour la pile de jetons.");
                }

                // Ajout du dernier jeton dans la pile
                if (nombre.empty()) {
                        throw std::invalid_argument("Format de chaîne invalide pour les coordonnées de CaseRelative");
                }
                pile_.push_back(Couleur(std::stoi(nombre)));


            } else {
                throw std::invalid_argument("Format de chaîne invalide pour CaseRelative : il n'y a pas de crochet ouvrant pour la pile de jetons.");
            }
                       


        }
        else {
            throw std::invalid_argument("Format de chaîne invalide pour les coordonnées de CaseRelative : il n'y a pas de parenthèse ouvrante pour les coordonnées.");
        }       
    } ;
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
