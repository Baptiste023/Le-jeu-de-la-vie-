#pragma once

#include <filesystem>
#include <iosfwd>

class Jeu;

// Mode console : écrit l'état de la grille à chaque itération dans
// <dossier>/iteration_<k>.txt (même format que le fichier d'entrée).
class ModeConsole
{
public:
    ModeConsole(Jeu &jeu, std::filesystem::path dossierSortie, int nombreIterations, std::ostream &journal);

    // Lance la simulation. S'arrête après `nombreIterations` ou dès que la grille n'évolue plus.
    // Retourne le nombre d'itérations écrites.
    int executer();

    // "chemin/exemple.txt" -> "chemin/exemple_out"
    static std::filesystem::path dossierSortiePour(const std::filesystem::path &fichierEntree);

private:
    Jeu &jeu_;
    std::filesystem::path dossierSortie_;
    int nombreIterations_;
    std::ostream &journal_;

    void preparerDossier() const;
};
 
