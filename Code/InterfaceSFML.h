#pragma once

#include <SFML/Graphics.hpp>

#include <cstddef>
#include <string>

class Jeu;

// Mode graphique : affiche la grille du Jeu et traduit les actions de l'utilisateur.
// C'est la seule classe qui dépend de SFML ; la logique (Jeu, Grille, Cellule...) l'ignore.
//
// Commandes :
//   Espace          pause / reprise
//   Flèche droite   une itération (en pause)
//   Haut / Bas      accélérer / ralentir (aussi + et -)
//   Tab             changer d'outil (cellule, planeur, canon...)
//   Clic gauche     poser l'outil choisi
//   Clic droit      poser / retirer un obstacle
//   T               grille torique oui / non
//   Suppr / E       vider la grille
//   Échap           quitter
class InterfaceSFML
{
public:
    InterfaceSFML(Jeu &jeu, int delaiMs, int iterationsMax);
    void executer();

private:
    static constexpr int DELAI_MIN = 10;
    static constexpr int DELAI_MAX = 5000;

    Jeu &jeu_;
    float tailleCellule_;
    sf::RenderWindow fenetre_;
    sf::VertexArray cases_;
    sf::Clock horloge_;
    int delaiMs_;
    int iterationsMax_;
    bool enPause_ = false;
    std::string titre_;     // dernier titre affiché (évite de le renvoyer à chaque image)
    std::size_t outil_ = 0; // 0 = cellule seule, sinon index+1 dans Motif::catalogue()

    bool simulationTerminee() const;
    void gererEvenements();
    void gererTouche(sf::Keyboard::Key touche);
    void gererClic(sf::Mouse::Button bouton, sf::Vector2i position);
    void avancerSiNecessaire();
    void dessiner();
    void mettreAJourTitre();
    void changerDelai(double facteur);
};
