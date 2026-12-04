#include "InterfaceSFML.h"

#include "Jeu.h"

#include <algorithm>
#include <cmath>
#include <string>

namespace
{
const sf::Color COULEUR_FOND(25, 25, 30);
const sf::Color COULEUR_VIVANTE(235, 235, 235);

// Taille d'une cellule pour que la grille tienne dans l'écran (entre 1 et 30 pixels)
float calculerTailleCellule(int lignes, int colonnes)
{
    const sf::VideoMode ecran = sf::VideoMode::getDesktopMode();
    const float largeurMax = static_cast<float>(ecran.width) * 0.9f / static_cast<float>(colonnes);
    const float hauteurMax = static_cast<float>(ecran.height) * 0.8f / static_cast<float>(lignes);
    return std::clamp(std::floor(std::min(largeurMax, hauteurMax)), 1.f, 30.f);
}

sf::VideoMode modeFenetre(int lignes, int colonnes, float taille)
{
    return sf::VideoMode(static_cast<unsigned>(static_cast<float>(colonnes) * taille),
                         static_cast<unsigned>(static_cast<float>(lignes) * taille));
}
}

InterfaceSFML::InterfaceSFML(Jeu &jeu, int delaiMs)
    : jeu_(jeu),
      tailleCellule_(calculerTailleCellule(jeu.getGrille().getNbLignes(), jeu.getGrille().getNbColonnes())),
      fenetre_(modeFenetre(jeu.getGrille().getNbLignes(), jeu.getGrille().getNbColonnes(), tailleCellule_),
               "Jeu de la vie", sf::Style::Titlebar | sf::Style::Close),
      cases_(sf::Triangles),
      delaiMs_(std::clamp(delaiMs, DELAI_MIN, DELAI_MAX))
{
    fenetre_.setFramerateLimit(60);
}

void InterfaceSFML::executer()
{
    while (fenetre_.isOpen())
    {
        gererEvenements();
        avancerSiNecessaire();
        dessiner();
        mettreAJourTitre();
    }
}

void InterfaceSFML::gererEvenements()
{
    sf::Event evenement;
    while (fenetre_.pollEvent(evenement))
    {
        if (evenement.type == sf::Event::Closed)
            fenetre_.close();
        else if (evenement.type == sf::Event::KeyPressed)
            gererTouche(evenement.key.code);
        else if (evenement.type == sf::Event::MouseButtonPressed)
            gererClic(evenement.mouseButton.button, evenement.mouseButton.x, evenement.mouseButton.y);
    }
}

void InterfaceSFML::gererTouche(sf::Keyboard::Key touche)
{
    switch (touche)
    {
    case sf::Keyboard::Escape:
        fenetre_.close();
        break;
    case sf::Keyboard::Space:
        enPause_ = !enPause_;
        break;
    case sf::Keyboard::Right:
        if (enPause_)
            jeu_.iterer(); // ne fait rien si le jeu est terminé
        break;
    case sf::Keyboard::Up:
    case sf::Keyboard::Add:
    case sf::Keyboard::Equal:
        changerDelai(1.0 / 1.5); // plus rapide
        break;
    case sf::Keyboard::Down:
    case sf::Keyboard::Subtract:
    case sf::Keyboard::Hyphen:
        changerDelai(1.5); // plus lent
        break;
    case sf::Keyboard::Delete:
    case sf::Keyboard::E:
        jeu_.vider();
        break;
    default:
        break;
    }
}

void InterfaceSFML::gererClic(sf::Mouse::Button bouton, int x, int y)
{
    if (bouton != sf::Mouse::Left)
        return;
    const int colonne = static_cast<int>(static_cast<float>(x) / tailleCellule_);
    const int ligne = static_cast<int>(static_cast<float>(y) / tailleCellule_);
    jeu_.basculerCellule(ligne, colonne); // ignore les clics hors de la grille
}

void InterfaceSFML::avancerSiNecessaire()
{
    if (enPause_ || jeu_.estTermine())
    {
        horloge_.restart();
        return;
    }
    if (horloge_.getElapsedTime().asMilliseconds() >= delaiMs_)
    {
        horloge_.restart();
        jeu_.iterer();
    }
}

void InterfaceSFML::changerDelai(double facteur)
{
    delaiMs_ = std::clamp(static_cast<int>(std::lround(delaiMs_ * facteur)), DELAI_MIN, DELAI_MAX);
}

// Toutes les cellules vivantes sont envoyées en un seul appel à la carte graphique
// (2 triangles par cellule) : beaucoup plus rapide qu'un RectangleShape par cellule.
void InterfaceSFML::dessiner()
{
    const Grille &grille = jeu_.getGrille();
    const float marge = tailleCellule_ >= 4.f ? 1.f : 0.f;
    const float cote = tailleCellule_ - marge;

    cases_.clear();
    for (int l = 0; l < grille.getNbLignes(); ++l)
    {
        for (int c = 0; c < grille.getNbColonnes(); ++c)
        {
            if (!grille.getCellule(l, c).estVivante())
                continue; // les cellules mortes ont la couleur du fond

            const float x = static_cast<float>(c) * tailleCellule_;
            const float y = static_cast<float>(l) * tailleCellule_;
            const sf::Vector2f a{x, y}, b{x + cote, y}, d{x, y + cote}, e{x + cote, y + cote};
            for (const sf::Vector2f &point : {a, b, d, b, e, d})
                cases_.append(sf::Vertex(point, COULEUR_VIVANTE));
        }
    }

    fenetre_.clear(COULEUR_FOND);
    fenetre_.draw(cases_);
    fenetre_.display();
}

void InterfaceSFML::mettreAJourTitre()
{
    std::string etat;
    if (jeu_.estStable())
        etat = " | TERMINÉ : grille stable";
    else if (jeu_.estTermine())
        etat = " | TERMINÉ : nombre d'itérations atteint";
    else if (enPause_)
        etat = " | PAUSE";

    const std::string titre = "Jeu de la vie | itération " + std::to_string(jeu_.getIteration()) + " | " +
                              std::to_string(delaiMs_) + " ms" + etat;
    if (titre != titre_)
    {
        titre_ = titre;
        fenetre_.setTitle(sf::String::fromUtf8(titre_.begin(), titre_.end()));
    }
}
