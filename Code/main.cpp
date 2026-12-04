#include "FichierGrille.h"
#include "InterfaceSFML.h"
#include "Jeu.h"
#include "ModeConsole.h"
#include "RegleJeu.h"

#include <filesystem>
#include <iostream>
#include <string>

// Usage : ./jeu <fichier> [nbIterations] [--gui]
//   sans --gui : mode console, écrit chaque itération dans <fichier>_out/
//   avec --gui : mode graphique SFML
int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage : " << argv[0] << " <fichier> [nbIterations] [--gui]\n";
        return 1;
    }

    int nbIterations = 10;
    bool graphique = false;
    for (int i = 2; i < argc; i++) {
        const std::string argument = argv[i];
        if (argument == "--gui") {
            graphique = true;
        } else {
            nbIterations = std::stoi(argument);
        }
    }

    try {
        RegleConway regle;
        Jeu jeu(FichierGrille::charger(argv[1]), &regle, nbIterations);

        if (graphique) {
            InterfaceSFML interface(jeu, 200);
            interface.executer();
        } else {
            ModeConsole console(jeu, ModeConsole::dossierSortiePour(argv[1]), nbIterations, std::cout);
            console.executer();
        }
    } catch (const std::exception& e) {
        std::cerr << "Erreur : " << e.what() << "\n";
        return 1;
    }
    return 0;
}
