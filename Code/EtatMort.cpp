#include "EtatMort.h"

bool EtatMort::estVivante() const { return false; }

EtatCellule* EtatMort::instance() {
    static EtatMort inst;
    return &inst;
}
