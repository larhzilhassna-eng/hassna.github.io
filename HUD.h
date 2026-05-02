#pragma once
#include <SFML/Graphics.hpp>
#include "AssetManager.h"
#include "Constants.h"

// Draws all in-game HUD elements (timer bar, lives, slow indicator, bag).
class HUD
{
public:
    explicit HUD(const AssetManager& assets);

    void draw(sf::RenderTarget& target,
              float timeLeft,
              int   lives,
              float slowTimer) const;

private:
    const AssetManager& assets_;

    sf::Sprite heartSprite_;
    sf::Sprite bagSprite_;

    // helper
    sf::Text makeText(const std::string& s, unsigned sz, sf::Color c) const;
};
