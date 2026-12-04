#pragma once

#include <SFML/Graphics.hpp>

#include <string>

class Jeu;

// Mode graphique : affiche la grille du Jeu et traduit les actions de l'utilisateur.
// C'est la seule classe qui dépend de SFML ; la logique (Jeu, Grille, Cellule...) l'ignore.
//
// Commandes :
//   Espace          pause / reprise
//   Flèche droite   une itération (en pause)
//   Haut / Bas      accélérer / ralentir (aussi + et -)
//   Clic gauche     rendre une cellule vivante / morte
//   Suppr / E       vider la grille
//   Échap           quitter
class InterfaceSFML
{
public:
    InterfaceSFML(Jeu &jeu, int delaiMs);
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
    bool enPause_ = false;
    std::string titre_; // dernier titre affiché (évite de le renvoyer à chaque image)

    void gererEvenements();
    void gererTouche(sf::Keyboard::Key touche);
    void gererClic(sf::Mouse::Button bouton, int x, int y);
    void avancerSiNecessaire();
    void dessiner();
    void mettreAJourTitre();
    void changerDelai(double facteur);
};
