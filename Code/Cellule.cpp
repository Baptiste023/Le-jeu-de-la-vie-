#include "Cellule.h"

static EtatVivant etatVivant;
static EtatMort etatMort;

Cellule::Cellule(bool vivante) {
    if (vivante) {
        etat = &etatVivant;
    } else {
        etat = &etatMort;
    }
    prochainEtat = vivante;
}

bool Cellule::estVivante() const {
    return etat->estVivante();
}

void Cellule::calculerProchainEtat(const RegleJeu& regle, int nbVoisines) {
    prochainEtat = regle.calculerEtat(estVivante(), nbVoisines);
}

bool Cellule::appliquerProchainEtat() {
    bool avant = estVivante();
    if (prochainEtat) {
        etat = &etatVivant;
    } else {
        etat = &etatMort;
    }
    return avant != prochainEtat;
}
