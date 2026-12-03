#ifndef GRILLE_H
#define GRILLE_H

#include <vector>
#include "Cellule.h"
#include "RegleJeu.h"

class Grille {
private:
    int nbLignes;
    int nbColonnes;
    std::vector<std::vector<Cellule>> cellules;   // tableau de lignes, chaque ligne = tableau de cellules

public:
    Grille(int nbLignes, int nbColonnes);

    int getNbLignes() const;
    int getNbColonnes() const;
    Cellule& getCellule(int ligne, int colonne);               // pour modifier une cellule
    const Cellule& getCellule(int ligne, int colonne) const;   // pour seulement la lire

    int compterVoisinesVivantes(int ligne, int colonne) const;
    bool evoluer(const RegleJeu& regle);          // passe à la génération suivante, renvoie true si quelque chose a changé
    bool operator==(const Grille& autre) const;   // deux grilles identiques ?
};

#endif
