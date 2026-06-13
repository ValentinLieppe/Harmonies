#ifndef CUBE_ANIMAL_H
#define CUBE_ANIMAL_H

#include "hex.h"
#include "motif.h"
#include "plateau_personnel.h"

class Cube {
protected:
    Hex emplacement_;
    Motif motif_;
    bool place_ = false;

public:
    Cube(const Hex& e = Hex(), const Motif& m = Motif())
        : emplacement_(e), motif_(m) {}

    ~Cube() = default;

    Motif getMotif() const { return motif_; }
    Hex getEmplacement() const { return emplacement_; }

    void setEmplacement(const Hex& e) {
        emplacement_ = e;
        place_ = true;
    }

    void placer(const Hex& e) {
        setEmplacement(e);
    }

    bool estPlace() const {
        return place_;
    }

    bool motifRespecte(const PlateauPersonnel& plateau, const Motif& motif, const Hex& origin);
    bool motifRespecteOrientation(const PlateauPersonnel& plateau, const Hex& origin);
};

class CubeAnimal : public Cube {
public:

    CubeAnimal(const Hex& e = Hex(), const Motif& m = Motif())
        : Cube(e, m) {}
};

class CubeEsprit : public Cube {
public:
    CubeEsprit(const Hex& e = Hex(), const Motif& m = Motif())
        : Cube(e, m) {}
};

#endif
