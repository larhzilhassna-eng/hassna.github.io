#include "ObstacleManager.h"
#include "Constants.h"
#include <cstdlib>
#include <cmath>
#include <algorithm>

ObstacleManager::ObstacleManager(const AssetManager& assets)
    : assets_(assets)
{}

void ObstacleManager::update(float dt, float playerX, float elapsed)
{
    spawnInterval_ = std::max(0.7f, 1.5f - elapsed * 0.02f);

    spawnTimer_ += dt;
    if (spawnTimer_ >= spawnInterval_)
    {
        spawnTimer_ = 0.f;
        // Peut lever une ObstacleException — propagée vers Game (concept C++ : Exceptions)
        spawnOne(playerX, elapsed);
    }

    for (auto& o : obstacles_)
    {
        // Polymorphisme : appel virtuel — chaque sous-classe a son update()
        o->update(dt, assets_.bird);

        // Déplacement horizontal
        o->getSprite().move({ -o->getSpeedX() * dt, 0.f });

        // Suppression si trop loin derrière
        sf::FloatRect bounds = o->getSprite().getGlobalBounds();
        if (bounds.left + bounds.width < playerX - WIN_W - 100.f)
            o->kill();
    }

    // STL : erase-remove idiom
    obstacles_.erase(
        std::remove_if(obstacles_.begin(), obstacles_.end(),
            [](const std::unique_ptr<ObstacleBase>& o){ return o->isDead(); }),
        obstacles_.end());
}

void ObstacleManager::draw(sf::RenderTarget& target) const
{
    for (const auto& o : obstacles_)
        o->draw(target);
}

bool ObstacleManager::checkCollision(const sf::FloatRect& playerBox,
                                     ObstacleType& outType)
{
    for (auto& o : obstacles_)
    {
        if (o->isDead()) continue;

        // Polymorphisme : getHitbox() est virtual (implémentée dans ObstacleBase)
        if (playerBox.intersects(o->getHitbox()))
        {
            outType = o->getType();
            o->kill();
            return true;
        }
    }
    return false;
}

void ObstacleManager::clear()
{
    obstacles_.clear();
    spawnTimer_    = 0.f;
    spawnInterval_ = 1.5f;
}

void ObstacleManager::spawnOne(float playerX, float /*elapsed*/)
{
    int r = std::rand() % 4;  // 4 types d'obstacles
    float spawnX = playerX + WIN_W + 50.f;

    try
    {
        if (r == 0)   // BARBELÉS — au sol, immobile, défaite totale
        {
            auto o = std::make_unique<ObstacleBarbele>(*assets_.trash);
            o->validate();  // lève ObstacleException si texture invalide
            float sc = 65.f / static_cast<float>(assets_.trash->getSize().y);
            o->getSprite().setScale({ sc * 1.4f, sc });
            o->getSprite().setOrigin({
                static_cast<float>(assets_.trash->getSize().x) * 0.5f,
                static_cast<float>(assets_.trash->getSize().y)
            });
            o->getSprite().setPosition({ spawnX, GROUND_Y });
            // Teinte rouge pour différencier des ordures
            o->getSprite().setColor(sf::Color(255, 100, 100));
            obstacles_.push_back(std::move(o));
        }
        else if (r == 1)   // EXPLOSION — au sol, rapide, défaite totale
        {
            auto o = std::make_unique<ObstacleExplosion>(*assets_.car);
            o->validate();
            float sc = 80.f / static_cast<float>(assets_.car->getSize().y);
            o->getSprite().setScale({ sc, sc });
            o->getSprite().setOrigin({
                static_cast<float>(assets_.car->getSize().x) * 0.5f,
                static_cast<float>(assets_.car->getSize().y) * 0.7f
            });
            o->getSprite().setPosition({ spawnX, GROUND_Y });
            o->getSprite().setColor(sf::Color(255, 140, 0));
            o->setSpeedX(340.f + std::rand() % 80);
            obstacles_.push_back(std::move(o));
        }
        else if (r == 2)   // DRONE — en l'air, rapide, défaite partielle
        {
            auto o = std::make_unique<ObstacleDrone>(assets_.bird[0]);
            o->validate();
            float sc = 54.f / static_cast<float>(assets_.bird[0].getSize().x);
            o->getSprite().setScale({ sc, sc });
            float baseY = GROUND_Y - 175.f - static_cast<float>(std::rand() % 90);
            o->setBaseY(baseY);
            o->getSprite().setPosition({ spawnX, baseY });
            // Teinte bleu métallique pour les drones
            o->getSprite().setColor(sf::Color(100, 180, 255));
            o->setSpeedX(obstacleSpeedBonus<float>(ObstacleType::DRONE, 260.f)
                         + std::rand() % 80);
            obstacles_.push_back(std::move(o));
        }
        else   // SERPENT — au sol lent, défaite partielle
        {
            auto o = std::make_unique<ObstacleSerpent>(*assets_.trash);
            o->validate();
            float sc = 55.f / static_cast<float>(assets_.trash->getSize().y);
            o->getSprite().setScale({ sc * 0.9f, sc });
            o->getSprite().setOrigin({
                static_cast<float>(assets_.trash->getSize().x) * 0.5f,
                static_cast<float>(assets_.trash->getSize().y)
            });
            o->getSprite().setPosition({ spawnX, GROUND_Y });
            // Teinte verte pour le serpent
            o->getSprite().setColor(sf::Color(80, 220, 80));
            obstacles_.push_back(std::move(o));
        }
    }
    catch (const ObstacleException& e)
    {
        // Concept C++ : gestion d'exceptions — on ne plante pas le jeu
        // si une texture est invalide, on ignore simplement le spawn
        (void)e;
    }
}
