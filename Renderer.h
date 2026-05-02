#pragma once
#include <SFML/Graphics.hpp>
#include "AssetManager.h"
#include "GameState.h"
#include "Constants.h"

// Dessine tous les écrans UI : menu, à propos, pause, game-over, victoire, countdown
class Renderer
{
public:
    explicit Renderer(const AssetManager& assets);

    void drawMenu(sf::RenderTarget& target,
                  const sf::Vector2f& mousePos) const;

    void drawAbout(sf::RenderTarget& target,
                   const sf::Vector2f& mousePos) const;

    void drawCountdown(sf::RenderTarget& target, float timer) const;

    void drawPause(sf::RenderTarget& target) const;

    void drawGameOver(sf::RenderTarget& target) const;

    void drawWin(sf::RenderTarget& target, float timeLeft) const;

    // Détection survol boutons menu
    bool overPlay (const sf::Vector2f& mp) const;
    bool overAbout(const sf::Vector2f& mp) const;
    bool overQuit (const sf::Vector2f& mp) const;
    bool overBack (const sf::Vector2f& mp) const;

private:
    const AssetManager& assets_;

    sf::RectangleShape playBtn_;
    sf::RectangleShape aboutBtn_;
    sf::RectangleShape quitBtn_;
    sf::RectangleShape backBtn_;  // bouton "Retour" de l'écran À propos

    sf::Text makeText(const std::string& s, unsigned sz, sf::Color c) const;
    void     centerX (sf::Text& t, float y) const;

    void drawBtn(sf::RenderTarget& target,
                 sf::RectangleShape btn,
                 const std::string& label,
                 unsigned sz,
                 const sf::Vector2f& mousePos) const;
};
