#include "HUD.h"
#include <sstream>
#include <iomanip>
#include <algorithm>

HUD::HUD(const AssetManager& assets)
    : assets_(assets)
    , heartSprite_(*assets_.heart)
    , bagSprite_(*assets_.bag)
{
    heartSprite_.setScale({
        32.f / assets_.heart->getSize().x,
        32.f / assets_.heart->getSize().y
    });

    bagSprite_.setScale({
        36.f / assets_.bag->getSize().x,
        36.f / assets_.bag->getSize().y
    });
}

sf::Text HUD::makeText(const std::string& s, unsigned sz, sf::Color c) const
{
    sf::Text t(s, assets_.font, sz);
    t.setFillColor(c);
    t.setOutlineColor(sf::Color::Black);
    t.setOutlineThickness(2.f);
    return t;
}

void HUD::draw(sf::RenderTarget& target,
               float timeLeft,
               int   lives,
               float slowTimer) const
{
    // ── Barre de temps ───────────────────────────────
    sf::RectangleShape barBg({ WIN_W - 40.f, 14.f });
    barBg.setPosition({ 20.f, 14.f });
    barBg.setFillColor(sf::Color(0, 0, 0, 120));
    barBg.setOutlineColor(sf::Color(255, 255, 255, 60));
    barBg.setOutlineThickness(1.f);
    target.draw(barBg);

    float ratio = std::max(0.f, timeLeft / GAME_TIME);
    sf::Color barCol = ratio > 0.5f  ? sf::Color(50, 220, 80)
                     : ratio > 0.25f ? sf::Color(240, 200, 30)
                                     : sf::Color(240, 50, 50);

    sf::RectangleShape bar({ (WIN_W - 40.f) * ratio, 14.f });
    bar.setPosition({ 20.f, 14.f });
    bar.setFillColor(barCol);
    target.draw(bar);

    // Texte chrono
    std::ostringstream ss;
    ss << std::fixed << std::setprecision(1) << timeLeft << "s";
    sf::Text timerTxt = makeText(ss.str(), 28, sf::Color::White);
    timerTxt.setPosition({ 20.f, 32.f });
    target.draw(timerTxt);

    // ── Vies (cœurs) ────────────────────────────────
    sf::Sprite h = heartSprite_;
    for (int i = 0; i < lives; ++i)
    {
        h.setPosition({ WIN_W - 44.f - i * 38.f, 14.f });
        target.draw(h);
    }

    // ── Indicateur ralenti ───────────────────────────
    if (slowTimer > 0.f)
    {
        std::string msg = "Slow-MO! (" +
            std::to_string(static_cast<int>(slowTimer) + 1) + "s)";
        sf::Text slowTxt = makeText(msg, 20, sf::Color(255, 200, 50));

        sf::FloatRect r = slowTxt.getLocalBounds();
        slowTxt.setOrigin({ r.left + r.width / 2.f, r.top });
        slowTxt.setPosition({ WIN_W / 2.f, 32.f });
        target.draw(slowTxt);
    }

    // ── Icône sacoche médicaments ────────────────────
    sf::Sprite b = bagSprite_;
    b.setPosition({ 22.f, WIN_H - 50.f });
    target.draw(b);

    sf::Text bagLbl = makeText("Medicine", 16, sf::Color(200, 255, 200));
    bagLbl.setPosition({ 62.f, WIN_H - 44.f });
    target.draw(bagLbl);

    // ── Rappel contrôles (coin bas droit) ────────────
    sf::Text ctrlTxt = makeText(
        "Up/SPACE=Jump  Down/S=Duck ESC=Pause",
        13, sf::Color(160, 160, 180, 200));
    sf::FloatRect cr = ctrlTxt.getLocalBounds();
    ctrlTxt.setOrigin({ cr.left + cr.width, cr.top });
    ctrlTxt.setPosition({ WIN_W - 10.f, WIN_H - 22.f });
    target.draw(ctrlTxt);
}
