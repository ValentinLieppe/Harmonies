class Controleur {
public:
    Controleur(): pioche(PiocheAnimal.getInstance()), sac(Sac.getInstance()){}
    void alimenter_plateau();
    void alimenter_cartes();
    ~Controleur();
    const PlateauCentral& getPlateau() const { return plateau; }
    PlateauCentral& getPlateau() { return plateau; }
    const Pioche& getPioche() const { return *pioche; }
    Controleur(const Controleur& c) = delete;
    Controleur& operator=(const Controleur& c) = delete;
private:
    PiocheAnimal* pioche=nullptr;
    Sac* sac=nullptr;
    PlateauCentral plateau;
};
