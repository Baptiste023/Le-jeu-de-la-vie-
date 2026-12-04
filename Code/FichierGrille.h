#pragma once 
#include "Grille.h"
#include <string>

class FichierGrille:{
    public:
        static Grille charger(const std::string& chemin);
        static void sauvegarder(const Grille& grille, const std::string& chemin);

        FichierGrille() = delete;
};
