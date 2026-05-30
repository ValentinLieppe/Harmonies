#include "carte_animal.h"

CarteAnimal::CarteAnimal(const json& data){
        // Recuperation du nom 
        std::string nom = data["nom"].get<std::string>();

        // Verification de la validite du nom
        if (nom.empty()) {
            throw std::invalid_argument("Le nom de la carte ne peut pas être vide");
        } else if (nom.length() > 20) {
            throw std::invalid_argument("Le nom de la carte ne peut pas dépasser 20 caractères");
        } else if (nom.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ ") != std::string::npos) {
            throw std::invalid_argument("Le nom de la carte ne peut contenir que des lettres et des espaces");
        } else {
            nom_ = nom;
        }

        // Recuperation du nombre de cubes
        int nbCubes = data["emplacementCubesAnimal"].get<int>();

        // Verification de la validite du nombre de cubes
        if (nbCubes < 0 || nbCubes > 3) {
            throw std::invalid_argument("Le nombre de cubes doit être compris entre 0 et 3");
        } else {
            emplacementsCubesAnimal_ = nbCubes;
        }

        // Recuperation des points
        std::vector<size_t> points = data["pointhttps://github.com/ValentinLieppe/Harmonies/pull/40/conflict?name=carte_animal.cpp&base_oid=ba8b33f384c87074bd02ab2333f15e20d062827e&head_oid=772b490ce4ba007c904916d0bd9128db294d8c1bs"].get<std::vector<size_t>>();

        // Verification de la validite des points
        if (points.empty()) {
            throw std::invalid_argument("La carte doit avoir au moins un point");
        } else if (points.size() > 6) {
            throw std::invalid_argument("La carte ne peut pas avoir plus de 6 points");
        } else {
            for (size_t point : points) {
                if (point > 30) {
                    throw std::invalid_argument("Les points doivent être compris entre 0 et 30.");
                }
            }

            points_ = points;
        }

        // Recuperation du motif par constructeur de motif
        motif_ = Motif(data["motif"].get<json>());
}



std::ostream& operator<<(std::ostream& os, const CarteAnimal& ca) {
    os << ca.getNom();
    return os;
}
