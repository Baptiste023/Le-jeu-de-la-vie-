#ifndef CELLULE_H
#define CELLULE_H

#include "EtatCellule.h"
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
    void setVivante(bool vivante);
};

#endif
