#ifndef CUBE_ANIMAL_H
#define CUBE_ANIMAL_H
#include "hex.h"
#include "motif.h"
#include "plateau_personnel.h"
class CubeAnimal {
private:
    Hex emplacement_;
    Motif motif_;
    bool place_ = false;
public:
    CubeAnimal(const Hex& e = Hex(), const Motif& m = Motif()) : emplacement_(e), motif_(m) {}
    ~CubeAnimal() = default;
    Motif getMotif() const { return motif_; }
    Hex getEmplacement() const { return emplacement_; }
    void setEmplacement(const Hex& e) {
        emplacement_ = e;
        place_ = true;
    }
    bool estPlace() const { return place_; }
    bool motifRespecte(const PlateauPersonnel& plateau, const Motif& motif, const Hex& origin);
    bool motifRespecteOrientation(const PlateauPersonnel& plateau,const Hex& origin);
};
#endif // CUBE_ANIMAL_H
