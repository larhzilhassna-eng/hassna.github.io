#include "Particle.h"
#include <cstdlib>
#include <cmath>
#include <algorithm>
#include <cstdint>

void spawnParticles(std::vector<Particle>& ps,
                    sf::Vector2f pos,
                    sf::Color    col,
                    int          n)
{
    for (int i = 0; i < n; ++i)
    {
        Particle p;
        float angle = (std::rand() % 360) * 3.14159f / 180.f;
        float spd   = 60.f + std::rand() % 220;
        p.vel       = { std::cos(angle) * spd, std::sin(angle) * spd };
        p.shape.setRadius(3.f + std::rand() % 5);
        p.shape.setOrigin({ p.shape.getRadius(), p.shape.getRadius() });
        p.shape.setPosition(pos);
        p.shape.setFillColor(col);
        p.life = p.maxLife = 0.6f + (std::rand() % 40) / 100.f;
        ps.push_back(p);
    }
}

void updateParticles(std::vector<Particle>& ps, float dt)
{
    for (auto& p : ps)
    {
        p.life  -= dt;
        p.vel.y += 300.f * dt;
        p.shape.move(p.vel * dt);

        float alpha = std::max(0.f, p.life / p.maxLife);
        sf::Color c = p.shape.getFillColor();
        c.a = static_cast<std::uint8_t>(255 * alpha);
        p.shape.setFillColor(c);
    }

    ps.erase(
        std::remove_if(ps.begin(), ps.end(),
            [](const Particle& p){ return p.life <= 0.f; }),
        ps.end());
}
