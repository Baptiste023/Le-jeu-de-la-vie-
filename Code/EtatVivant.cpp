#include "EtatVivant.h"

bool EtatVivant::estVivante() const { return true; }

EtatCellule* EtatVivant::instance() {
    static EtatVivant inst;
    return &inst;
}
