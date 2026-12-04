#include "ModeConsole.hpp"

#include "FichierGrille.hpp"
#include "Jeu.hpp"

#include <ostream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace
{
const std::string PREFIXE = "iteration_";
const std::string EXTENSION = ".txt";
}

ModeConsole::ModeConsole(Jeu &jeu, std::filesystem::path dossierSortie, int nombreIterations, std::ostream &journal)
    : jeu_(jeu), dossierSortie_(std::move(dossierSortie)), nombreIterations_(nombreIterations), journal_(journal)
{
    if (nombreIterations <= 0)
        throw std::invalid_argument("Le nombre d'itérations doit être strictement positif");
}

std::filesystem::path ModeConsole::dossierSortiePour(const std::filesystem::path &fichierEntree)
{
    return fichierEntree.parent_path() / (fichierEntree.stem().string() + "_out");
}

// Crée le dossier et supprime les résultats d'une exécution précédente
// (sinon d'anciens fichiers iteration_<k>.txt pourraient fausser la correction).
void ModeConsole::preparerDossier() const
{
    std::filesystem::create_directories(dossierSortie_);
    std::vector<std::filesystem::path> anciens;
    for (const auto &entree : std::filesystem::directory_iterator(dossierSortie_))
    {
        const std::string nom = entree.path().filename().string();
        if (entree.is_regular_file() && nom.rfind(PREFIXE, 0) == 0 && entree.path().extension() == EXTENSION)
            anciens.push_back(entree.path());
    }
    for (const auto &chemin : anciens)
        std::filesystem::remove(chemin);
}

int ModeConsole::executer()
{
    preparerDossier();
    int ecrites = 0;
    while (ecrites < nombreIterations_)
    {
        const bool changement = jeu_.iterer();
        ++ecrites;
        FichierGrille::sauver(jeu_.grille(),
                              dossierSortie_ / (PREFIXE + std::to_string(jeu_.iteration()) + EXTENSION));
        if (!changement)
        {
            journal_ << "Grille stable à l'itération " << jeu_.iteration() << " : arrêt." << std::endl;
            break;
        }
    }
    journal_ << ecrites << " itération(s) écrite(s) dans " << dossierSortie_.string() << std::endl;
    return ecrites;
}
