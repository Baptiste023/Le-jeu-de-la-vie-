#pragma once

#include "Grille.h"
#include "RegleJeu.h"

class Jeu {
private:
    Grille grille;
    RegleJeu* regle;     // la règle utilisée (Jeu ne la détruit pas)
    int iteration;       // nombre d'itérations déjà faites
    int iterationMax;    // on s'arrête à ce nombre d'itérations
    bool stable;         // true quand plus rien ne bouge

public:
    Jeu(Grille grille, RegleJeu* regle, int iterationMax);

    bool iterer();                  // fait avancer le jeu d'une génération, renvoie true si la grille a changé
    bool estTermine() const;        // true si le jeu est stable ou si on a atteint iterationMax
    const Grille& getGrille() const;
    int getIteration() const;
    bool estStable() const;

    // Modifications faites par l'utilisateur (mode graphique)
    void basculerCellule(int ligne, int colonne);   // vivante <-> morte
    void vider();                                   // tue toutes les cellules
};


