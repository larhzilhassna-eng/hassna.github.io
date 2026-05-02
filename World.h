#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "AssetManager.h"
#include "Constants.h"

struct Cloud
{
    sf::RectangleShape shape;
    float              speed = 20.f;
};

class World
{
public:
    explicit World(const AssetManager& assets);

    void update(float dt);
    void draw(sf::RenderTarget& target) const;

    // Returns true when player overlaps grandma
    bool playerReachedGrandma(const sf::FloatRect& playerBox) const;

    void drawDistanceLabel(sf::RenderTarget& target,
                           float playerX,
                           const sf::Font& font) const;

private:
    sf::Sprite background_;
    sf::Sprite grandma_;
    sf::Sprite grandmaHouse_;

    std::vector<Cloud> clouds_;

    void buildClouds();
};
