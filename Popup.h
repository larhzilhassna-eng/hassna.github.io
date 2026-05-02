#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <algorithm>
#include <cstdint>

struct Popup
{
    Popup(const sf::Font& font, const std::string& msg, unsigned size)
        : text(msg, font, size)
    {}

    sf::Text     text;
    float        life    = 1.2f;
    float        maxLife = 1.2f;
    sf::Vector2f vel;
};

// Creates a floating text popup at world-space position
inline void addPopup(std::vector<Popup>& popups,
                     const std::string&  msg,
                     sf::Vector2f        pos,
                     const sf::Font&     font,
                     sf::Color           col,
                     unsigned            size = 28)
{
    Popup p(font, msg, size);
    p.text.setFillColor(col);
    p.text.setOutlineColor(sf::Color::Black);
    p.text.setOutlineThickness(2.f);
    p.text.setPosition(pos);
    p.vel     = { static_cast<float>(std::rand() % 60 - 30), -60.f };
    p.life    = 1.2f;
    p.maxLife = 1.2f;
    popups.push_back(p);
}

inline void updatePopups(std::vector<Popup>& popups, float dt)
{
    for (auto& p : popups)
    {
        p.life -= dt;
        p.text.move(p.vel * dt);

        float alpha = std::max(0.f, p.life / p.maxLife);
        sf::Color c = p.text.getFillColor();
        c.a = static_cast<std::uint8_t>(255.f * alpha);
        p.text.setFillColor(c);
    }

    popups.erase(
        std::remove_if(popups.begin(), popups.end(),
            [](const Popup& p){ return p.life <= 0.f; }),
        popups.end());
}
