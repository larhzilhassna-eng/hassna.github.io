#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>
#include "Obstacle.h"
#include "AssetManager.h"

// Agrégation : ObstacleManager contient des obstacles via pointeurs (concept C++)
// Concept C++ : Agrégation, Pointeurs/Références, STL (vector, unique_ptr)
class ObstacleManager
{
public:
    explicit ObstacleManager(const AssetManager& assets);

    // Met à jour et anime tous les obstacles
    void update(float dt, float playerX, float elapsed);

    // Dessine tous les obstacles
    void draw(sf::RenderTarget& target) const;

    // Vérification de collision — retourne true si choc, type dans outType
    // Supprime l'obstacle touché
    bool checkCollision(const sf::FloatRect& playerBox,
                        ObstacleType& outType);

    void clear();

private:
    const AssetManager& assets_;  // Référence (concept C++ : Références)

    // STL : vector de unique_ptr vers base polymorphique
    std::vector<std::unique_ptr<ObstacleBase>> obstacles_;

    float spawnTimer_    = 0.f;
    float spawnInterval_ = 1.5f;

    void spawnOne(float playerX, float elapsed);
};
