#ifndef CELLULE_H
#define CELLULE_H

#include "Etat.h"
#include "RegleJeu.h"

class Cellule {
private:
    EtatCellule* etat;
    bool prochainEtat;

public:
    Cellule(bool vivante = false);

    bool estVivante() const;
    void calculerProchainEtat(const RegleJeu& regle, int nbVoisines);
    bool appliquerProchainEtat();
};

#endif
