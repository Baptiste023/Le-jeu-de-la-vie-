#include "Jeu.h"

Jeu::Jeu(Grille grille, RegleJeu* regle, int iterationMax)
    : grille(grille), regle(regle), iteration(0), iterationMax(iterationMax), stable(false) {
    // Après le ":" on remplit les attributs. C'est obligatoire pour grille,
    // car Grille n'a pas de constructeur sans argument.
}

bool Jeu::iterer() {
    if (estTermine()) {
        return false;   // le jeu est fini, on ne fait rien
    }

    bool changement = grille.evoluer(*regle);   // *regle = la règle pointée par regle
    iteration++;

    if (!changement) {
        stable = true;   // la grille n'a pas bougé : elle est stable
    }
    return changement;
}

bool Jeu::estTermine() const {
    return stable || iteration >= iterationMax;
}

const Grille& Jeu::getGrille() const {
    return grille;
}

int Jeu::getIteration() const {
    return iteration;
}

bool Jeu::estStable() const {
    return stable;
}

void Jeu::basculerCellule(int ligne, int colonne) {
    if (ligne < 0 || ligne >= grille.getNbLignes() || colonne < 0 || colonne >= grille.getNbColonnes()) {
        return;
    }
    Cellule& cellule = grille.getCellule(ligne, colonne);
    cellule.setVivante(!cellule.estVivante());
    stable = false;   // la grille a été modifiée : elle peut de nouveau évoluer
}

void Jeu::vider() {
    for (int l = 0; l < grille.getNbLignes(); l++) {
        for (int c = 0; c < grille.getNbColonnes(); c++) {
            grille.getCellule(l, c).setVivante(false);
        }
    }
    stable = false;
}
