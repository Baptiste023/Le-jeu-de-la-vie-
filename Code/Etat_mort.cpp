#include "Etat_mort.h"

bool etat_mort::est_vivant() const { return false; }

etat* etat_mort::instance() {
    static etat_mort inst;
    return &inst;
}
