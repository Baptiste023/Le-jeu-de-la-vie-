#include "InterfaceSFML.hpp"

#include "Jeu.hpp"
#include "Motif.hpp"

#include <algorithm>
#include <cmath>
#include <optional>
#include <string>

namespace
{
const sf::Color COULEUR_FOND(25, 25, 30);
const sf::Color COULEUR_VIVANTE(235, 235, 235);
const sf::Color COULEUR_OBSTACLE_VIVANT(220, 70, 60);
const sf::Color COULEUR_OBSTACLE_MORT(90, 90, 110);

// Taille d'une cellule pour que la grille tienne dans l'écran (entre 1 et 30 pixels)
float calculerTailleCellule(int lignes, int colonnes)
{
    const sf::Vector2u ecran = sf::VideoMode::getDesktopMode().size;
    const float largeurMax = static_cast<float>(ecran.x) * 0.9f / static_cast<float>(colonnes);
    const float hauteurMax = static_cast<float>(ecran.y) * 0.8f / static_cast<float>(lignes);
    return std::clamp(std::floor(std::min(largeurMax, hauteurMax)), 1.f, 30.f);
}

sf::VideoMode modeFenetre(int lignes, int colonnes, float taille)
{
    return sf::VideoMode({static_cast<unsigned>(static_cast<float>(colonnes) * taille),
                          static_cast<unsigned>(static_cast<float>(lignes) * taille)});
}
}

InterfaceSFML::InterfaceSFML(Jeu &jeu, int delaiMs, int iterationsMax)
    : jeu_(jeu),
      tailleCellule_(calculerTailleCellule(jeu.grille().lignes(), jeu.grille().colonnes())),
      fenetre_(modeFenetre(jeu.grille().lignes(), jeu.grille().colonnes(), tailleCellule_), "Jeu de la vie",
               sf::Style::Titlebar | sf::Style::Close),
      cases_(sf::PrimitiveType::Triangles),
      delaiMs_(std::clamp(delaiMs, DELAI_MIN, DELAI_MAX)),
      iterationsMax_(iterationsMax)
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

bool InterfaceSFML::simulationTerminee() const
{
    return jeu_.estStable() || jeu_.iteration() >= iterationsMax_;
}

void InterfaceSFML::gererEvenements()
{
    while (const std::optional evenement = fenetre_.pollEvent())
    {
        if (evenement->is<sf::Event::Closed>())
            fenetre_.close();
        else if (const auto *touche = evenement->getIf<sf::Event::KeyPressed>())
            gererTouche(touche->code);
        else if (const auto *clic = evenement->getIf<sf::Event::MouseButtonPressed>())
            gererClic(clic->button, clic->position);
    }
}

void InterfaceSFML::gererTouche(sf::Keyboard::Key touche)
{
    using Key = sf::Keyboard::Key;
    switch (touche)
    {
    case Key::Escape:
        fenetre_.close();
        break;
    case Key::Space:
        enPause_ = !enPause_;
        break;
    case Key::Right:
        if (enPause_ && !simulationTerminee())
            jeu_.iterer();
        break;
    case Key::Up:
    case Key::Add:
    case Key::Equal:
        changerDelai(1.0 / 1.5); // plus rapide
        break;
    case Key::Down:
    case Key::Subtract:
    case Key::Hyphen:
        changerDelai(1.5); // plus lent
        break;
    case Key::Tab:
        outil_ = (outil_ + 1) % (Motif::catalogue().size() + 1);
        break;
    case Key::T:
        jeu_.setTorique(!jeu_.grille().estTorique());
        break;
    case Key::Delete:
    case Key::E:
        jeu_.vider();
        break;
    default:
        break;
    }
}

void InterfaceSFML::gererClic(sf::Mouse::Button bouton, sf::Vector2i position)
{
    const int colonne = static_cast<int>(static_cast<float>(position.x) / tailleCellule_);
    const int ligne = static_cast<int>(static_cast<float>(position.y) / tailleCellule_);
    if (!jeu_.grille().contient(ligne, colonne))
        return;

    if (bouton == sf::Mouse::Button::Right)
        jeu_.basculerObstacle(ligne, colonne);
    else if (bouton == sf::Mouse::Button::Left)
    {
        if (outil_ == 0)
            jeu_.basculerCellule(ligne, colonne);
        else
            jeu_.placerMotif(Motif::catalogue()[outil_ - 1], ligne, colonne);
    }
}

void InterfaceSFML::avancerSiNecessaire()
{
    if (enPause_ || simulationTerminee())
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

// Toutes les cellules visibles sont envoyées en un seul appel à la carte graphique
// (2 triangles par cellule) : beaucoup plus rapide qu'un RectangleShape par cellule.
void InterfaceSFML::dessiner()
{
    const Grille &grille = jeu_.grille();
    const float marge = tailleCellule_ >= 4.f ? 1.f : 0.f;
    const float cote = tailleCellule_ - marge;

    cases_.clear();
    for (int l = 0; l < grille.lignes(); ++l)
    {
        for (int c = 0; c < grille.colonnes(); ++c)
        {
            const Cellule &cellule = grille.cellule(l, c);
            sf::Color couleur;
            if (cellule.estObstacle())
                couleur = cellule.estVivante() ? COULEUR_OBSTACLE_VIVANT : COULEUR_OBSTACLE_MORT;
            else if (cellule.estVivante())
                couleur = COULEUR_VIVANTE;
            else
                continue; // les cellules mortes ont la couleur du fond

            const float x = static_cast<float>(c) * tailleCellule_;
            const float y = static_cast<float>(l) * tailleCellule_;
            const sf::Vector2f a{x, y}, b{x + cote, y}, d{x, y + cote}, e{x + cote, y + cote};
            for (const sf::Vector2f &point : {a, b, d, b, e, d})
                cases_.append(sf::Vertex{point, couleur});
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
    else if (jeu_.iteration() >= iterationsMax_)
        etat = " | TERMINÉ : " + std::to_string(iterationsMax_) + " itérations";
    else if (enPause_)
        etat = " | PAUSE";

    const std::string outil = outil_ == 0 ? "Cellule" : Motif::catalogue()[outil_ - 1].nom();
    const std::string titre = "Jeu de la vie | itération " + std::to_string(jeu_.iteration()) + " | " +
                              std::to_string(delaiMs_) + " ms | outil : " + outil +
                              (jeu_.grille().estTorique() ? " | torique" : "") + etat;
    if (titre != titre_)
    {
        titre_ = titre;
        fenetre_.setTitle(sf::String::fromUtf8(titre_.begin(), titre_.end()));
    }
}
