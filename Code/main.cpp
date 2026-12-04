#include "FichierGrille.h"
#include "Jeu.h"
#include "RegleJeu.h"

#include <filesystem>
#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage : " << argv[0] << " <fichier> [nbIterations]\n";
        return 1;
    }
    const int nbIterations = (argc >= 3) ? std::stoi(argv[2]) : 10;

    try {
        std::filesystem::path entree(argv[1]);
        std::filesystem::path sortie = entree.parent_path() / (entree.stem().string() + "_out");
        std::filesystem::create_directories(sortie);

        RegleConway regle;
        Jeu jeu(FichierGrille::charger(argv[1]), &regle, nbIterations);

        while (!jeu.estTermine()) {
            jeu.iterer();
            FichierGrille::sauvegarder(
                jeu.getGrille(),
                (sortie / ("iteration_" + std::to_string(jeu.getIteration()) + ".txt")).string());
        }
        std::cout << jeu.getIteration() << " iteration(s) ecrite(s) dans " << sortie << "\n";
    } catch (const std::exception& e) {
        std::cerr << "Erreur : " << e.what() << "\n";
        return 1;
    }
    return 0;
}
