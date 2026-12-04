#include "FichierGrille.h"
#include <fstream>
#include <stdexcept>
#include <string>

Grille FichierGrille::charger(const std::string& chemin) {
    std::ifstream fichier(chemin);
    if (!fichier) {
        throw std::runtime_error("Impossible d'ouvrir le fichier : " + chemin);
    }

    int nbLignes, nbColonnes;
    if (!(fichier >> nbLignes >> nbColonnes)) {
        throw std::runtime_error("Première ligne invalide (attendu : nbLignes nbColonnes) : " + chemin);
    }
    if (nbLignes <= 0 || nbColonnes <= 0) {
        throw std::runtime_error("Dimensions invalides : " + std::to_string(nbLignes)
                                 + " x " + std::to_string(nbColonnes));
    }

    Grille grille(nbLignes, nbColonnes);

    for (int l = 0; l < nbLignes; l++) {
        for (int c = 0; c < nbColonnes; c++) {
            int valeur;
            std::string position = "ligne " + std::to_string(l) + ", colonne " + std::to_string(c);

            if (!(fichier >> valeur)) {
                throw std::runtime_error("Valeur manquante ou illisible (" + position + ")");
            }
            if (valeur != 0 && valeur != 1) {
                throw std::runtime_error("Valeur autre que 0 ou 1 (" + position + ")");
            }
            if (valeur == 1) {
                grille.getCellule(l, c).setVivante(true);
            }
        }
    }

    int enTrop;
    if (fichier >> enTrop) {
        throw std::runtime_error("Le fichier contient plus de valeurs que la taille annoncée");
    }

    return grille;
}

void FichierGrille::sauvegarder(const Grille& grille, const std::string& chemin) {
    std::ofstream fichier(chemin);
    if (!fichier) {
        throw std::runtime_error("Impossible d'ecrire le fichier : " + chemin);
    }
    fichier << grille.getNbLignes() << " " << grille.getNbColonnes() << "\n";
    for (int l = 0; l < grille.getNbLignes(); l++) {
        for (int c = 0; c < grille.getNbColonnes(); c++) {
            if (c > 0) fichier << " ";
            fichier << (grille.getCellule(l, c).estVivante() ? 1 : 0);
        }
        fichier << "\n";
    }
}
