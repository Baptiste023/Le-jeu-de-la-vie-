#include "Grille.h"

Grille::Grille(int nbLignes, int nbColonnes) {
    this->nbLignes = nbLignes;
    this->nbColonnes = nbColonnes;

    // on crée les lignes, chacune contient nbColonnes cellules (mortes au départ)
    for (int i = 0; i < nbLignes; i++) {
        cellules.push_back(std::vector<Cellule>(nbColonnes));
    }
}

int Grille::getNbLignes() const {
    return nbLignes;
}

int Grille::getNbColonnes() const {
    return nbColonnes;
}

Cellule& Grille::getCellule(int ligne, int colonne) {
    return cellules[ligne][colonne];
}

const Cellule& Grille::getCellule(int ligne, int colonne) const {
    return cellules[ligne][colonne];
}

int Grille::compterVoisinesVivantes(int ligne, int colonne) const {
    int compte = 0;

    // on parcourt le carré de 3x3 cases autour de la cellule
    for (int l = ligne - 1; l <= ligne + 1; l++) {
        for (int c = colonne - 1; c <= colonne + 1; c++) {
            bool dansLaGrille = (l >= 0 && l < nbLignes && c >= 0 && c < nbColonnes);
            bool estLaCellule = (l == ligne && c == colonne);

            if (dansLaGrille && !estLaCellule && cellules[l][c].estVivante()) {
                compte++;
            }
        }
    }
    return compte;
}

bool Grille::evoluer(const RegleJeu& regle) {
    // 1) chaque cellule calcule son futur (sans rien changer)
    for (int l = 0; l < nbLignes; l++) {
        for (int c = 0; c < nbColonnes; c++) {
            cellules[l][c].calculerProchainEtat(regle, compterVoisinesVivantes(l, c));
        }
    }

    // 2) chaque cellule applique son futur
    bool changement = false;
    for (int l = 0; l < nbLignes; l++) {
        for (int c = 0; c < nbColonnes; c++) {
            if (cellules[l][c].appliquerProchainEtat()) {
                changement = true;
            }
        }
    }
    return changement;
}

bool Grille::operator==(const Grille& autre) const {
    if (nbLignes != autre.nbLignes || nbColonnes != autre.nbColonnes) {
        return false;   // tailles différentes
    }
    for (int l = 0; l < nbLignes; l++) {
        for (int c = 0; c < nbColonnes; c++) {
            if (cellules[l][c].estVivante() != autre.cellules[l][c].estVivante()) {
                return false;   // une case différente
            }
        }
    }
    return true;
}
