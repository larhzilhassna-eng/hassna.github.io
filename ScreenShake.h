#pragma once
#include <SFML/Graphics.hpp>
#include <cstdlib>

struct ScreenShake
{
    float duration = 0.f;
    float strength = 0.f;

    void trigger(float dur, float str)
    {
        duration = dur;
        strength = str;
    }

    void update(float dt)
    {
        if (duration > 0.f)
            duration -= dt;
    }

    sf::Vector2f offset() const
    {
        if (duration <= 0.f) return { 0.f, 0.f };
        return {
            (std::rand() % 200 - 100) / 100.f * strength,
            (std::rand() % 200 - 100) / 100.f * strength
        };
    }

    bool active() const { return duration > 0.f; }
};
