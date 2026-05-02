#pragma once
#include <SFML/Graphics.hpp>
#include <vector>

struct Particle
{
    sf::CircleShape shape;
    sf::Vector2f    vel;
    float           life    = 1.f;
    float           maxLife = 1.f;
};

void spawnParticles(std::vector<Particle>& ps,
                    sf::Vector2f pos,
                    sf::Color    col,
                    int          n = 18);

void updateParticles(std::vector<Particle>& ps, float dt);
