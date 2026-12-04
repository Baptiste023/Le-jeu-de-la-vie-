#include "Cellule.h"
#include "EtatVivant.h"
#include "EtatMort.h"

Cellule::Cellule(bool vivante) {
    etat = vivante ? EtatVivant::instance() : EtatMort::instance();
    prochainEtat = vivante;
}

bool Cellule::estVivante() const {
    return etat->estVivante();
}

void Cellule::calculerProchainEtat(const RegleJeu& regle, int nbVoisines) {
    prochainEtat = regle.calculerEtat(estVivante(), nbVoisines);
}

void Cellule::setVivante(bool vivante) {
    etat = vivante ? EtatVivant::instance() : EtatMort::instance();
    prochainEtat = vivante;
}

bool Cellule::appliquerProchainEtat() {
    bool avant = estVivante();
    etat = prochainEtat ? EtatVivant::instance() : EtatMort::instance();
    return avant != prochainEtat;
}
