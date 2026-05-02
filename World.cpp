#include "World.h"
#include <cstdlib>
#include <sstream>

World::World(const AssetManager& assets)
    : background_(*assets.bg)
    , grandma_(*assets.grandma)
    , grandmaHouse_(*assets.grandmaHouse)
{
    float scX = WORLD_W / static_cast<float>(assets.bg->getSize().x);
    float scY = WIN_H   / static_cast<float>(assets.bg->getSize().y);
    background_.setScale({ scX, scY });
    background_.setPosition({ 0.f, 0.f });

    // Bunker (grandma house) au bout du monde
    float houseH = 200.f;
    float houseScale = houseH / static_cast<float>(assets.grandmaHouse->getSize().y);
    grandmaHouse_.setScale({ houseScale, houseScale });
    grandmaHouse_.setPosition({
        GRANDMA_X - 30.f,
        GROUND_Y - houseH
    });

    // Personnage devant le bunker
    float grandmaH = 90.f;
    float grandmaScale = grandmaH / static_cast<float>(assets.grandma->getSize().y);
    grandma_.setScale({ grandmaScale, grandmaScale });
    grandma_.setPosition({
        GRANDMA_X + 20.f,
        GROUND_Y - grandmaH
    });

    buildClouds();
}

void World::buildClouds()
{
    for (int i = 0; i < 10; ++i)
    {
        Cloud c;
        float w = 90.f + std::rand() % 120;
        float h = 20.f + std::rand() % 18;
        c.shape.setSize({ w, h });
        c.shape.setPosition({
            static_cast<float>(std::rand() % static_cast<int>(WORLD_W)),
            15.f + std::rand() % 70
        });
        c.shape.setFillColor(sf::Color(255, 255, 255, 130 + std::rand() % 80));
        c.speed = 18.f + std::rand() % 25;
        clouds_.push_back(c);
    }
}

void World::update(float dt)
{
    for (auto& c : clouds_)
    {
        c.shape.move({ -c.speed * dt * 0.3f, 0.f });
        if (c.shape.getPosition().x + c.shape.getSize().x < 0.f)
            c.shape.setPosition({ WORLD_W, c.shape.getPosition().y });
    }
}

void World::draw(sf::RenderTarget& target) const
{
    target.draw(background_);

    for (const auto& c : clouds_)
        target.draw(c.shape);

    sf::RectangleShape ground({ WORLD_W, 10.f });
    ground.setPosition({ 0.f, GROUND_Y });
    ground.setFillColor(sf::Color(40, 28, 10, 200));
    target.draw(ground);

    target.draw(grandmaHouse_);
    target.draw(grandma_);
}

bool World::playerReachedGrandma(const sf::FloatRect& playerBox) const
{
    return playerBox.intersects(grandmaHouse_.getGlobalBounds());
}

void World::drawDistanceLabel(sf::RenderTarget& target,
                               float playerX,
                               const sf::Font& font) const
{
    float dist = GRANDMA_X - playerX;
    if (dist <= 10.f) return;

    std::ostringstream ss;
    ss << static_cast<int>(dist) << "m to grandma's home \u2192";

    sf::Text t(ss.str(), font, 20);
    t.setFillColor(sf::Color(180, 255, 180));
    t.setOutlineColor(sf::Color::Black);
    t.setOutlineThickness(2.f);
    t.setPosition({ playerX + 20.f, GROUND_Y - 180.f });
    target.draw(t);
}
