#include "Renderer.h"
#include <sstream>
#include <iomanip>

// ── Constructeur ─────────────────────────────────────────────────────────────
Renderer::Renderer(const AssetManager& assets)
    : assets_(assets)
{
    // Factory locale pour créer des boutons centrés
    auto makeBtn = [](float y, float h = 58.f) -> sf::RectangleShape {
        sf::RectangleShape btn(sf::Vector2f(300.f, h));
        btn.setOrigin({ 150.f, h / 2.f });
        btn.setPosition({ WIN_W / 2.f, y });
        btn.setFillColor(sf::Color(40, 40, 80, 220));
        btn.setOutlineColor(sf::Color(120, 160, 255));
        btn.setOutlineThickness(2.f);
        return btn;
    };

    playBtn_  = makeBtn(250.f);
    aboutBtn_ = makeBtn(325.f);
    quitBtn_  = makeBtn(400.f);

    // Bouton "Retour" de l'écran À propos
    backBtn_ = sf::RectangleShape(sf::Vector2f(180.f, 48.f));
    backBtn_.setOrigin({ 90.f, 24.f });
    backBtn_.setPosition({ WIN_W / 2.f, WIN_H - 60.f });
    backBtn_.setFillColor(sf::Color(40, 40, 80, 220));
    backBtn_.setOutlineColor(sf::Color(120, 160, 255));
    backBtn_.setOutlineThickness(2.f);
}

// ── Helpers ──────────────────────────────────────────────────────────────────
sf::Text Renderer::makeText(const std::string& s, unsigned sz, sf::Color c) const
{
    sf::Text t(s, assets_.font, sz);
    t.setFillColor(c);
    t.setOutlineColor(sf::Color::Black);
    t.setOutlineThickness(2.f);
    return t;
}

void Renderer::centerX(sf::Text& t, float y) const
{
    sf::FloatRect r = t.getLocalBounds();
    t.setOrigin({ r.left + r.width / 2.f, r.top });
    t.setPosition({ WIN_W / 2.f, y });
}

void Renderer::drawBtn(sf::RenderTarget& target,
                       sf::RectangleShape btn,
                       const std::string& label,
                       unsigned sz,
                       const sf::Vector2f& mousePos) const
{
    bool over = btn.getGlobalBounds().contains(mousePos.x, mousePos.y);
    btn.setFillColor(over ? sf::Color(80, 100, 200, 240) : sf::Color(40, 40, 80, 220));
    btn.setOutlineColor(over ? sf::Color(180, 200, 255) : sf::Color(120, 160, 255));
    target.draw(btn);

    sf::Text t = makeText(label, sz, sf::Color::White);
    sf::FloatRect r = t.getLocalBounds();
    t.setOrigin({ r.left + r.width / 2.f, r.top + r.height / 2.f });
    t.setPosition(btn.getPosition());
    target.draw(t);
}

// ── Détection boutons ────────────────────────────────────────────────────────
bool Renderer::overPlay (const sf::Vector2f& mp) const { return playBtn_.getGlobalBounds().contains(mp.x, mp.y); }
bool Renderer::overAbout(const sf::Vector2f& mp) const { return aboutBtn_.getGlobalBounds().contains(mp.x, mp.y); }
bool Renderer::overQuit (const sf::Vector2f& mp) const { return quitBtn_.getGlobalBounds().contains(mp.x, mp.y); }
bool Renderer::overBack (const sf::Vector2f& mp) const { return backBtn_.getGlobalBounds().contains(mp.x, mp.y); }

// ── drawMenu ─────────────────────────────────────────────────────────────────
void Renderer::drawMenu(sf::RenderTarget& target,
                        const sf::Vector2f& mousePos) const
{
    // Fond sombre
    sf::RectangleShape bg({ WIN_W, WIN_H });
    bg.setFillColor(sf::Color(10, 5, 30, 230));
    target.draw(bg);

    // Titre avec effet glow
    sf::Text title = makeText("LiTTELE BiG HERO ", 64, sf::Color::White);
    title.setOutlineThickness(4.f);
    centerX(title, 80.f);

    sf::Text glow = title;
    glow.setFillColor(sf::Color(80, 130, 255, 80));
    glow.setOutlineThickness(0.f);
    for (int d = -3; d <= 3; ++d) {
        glow.setPosition({ title.getPosition().x + d, title.getPosition().y + d });
        target.draw(glow);
    }
    target.draw(title);

    // Sous-titre
    sf::Text sub = makeText(" Save Grandama ", 20,
                            sf::Color(200, 230, 255));
    centerX(sub, 162.f);
    target.draw(sub);

    // Trois boutons : Jouer, À propos, Quitter
    drawBtn(target, playBtn_,  "PLAY",    30, mousePos);
    drawBtn(target, aboutBtn_, "MENU", 28, mousePos);
    drawBtn(target, quitBtn_,  "QUIT",  30, mousePos);

    // Instructions
    sf::Text inst = makeText(
        "Welcome Hero!",
        16, sf::Color(160, 160, 200));
    centerX(inst, 450.f);
    target.draw(inst);
}

// ── drawAbout ────────────────────────────────────────────────────────────────
void Renderer::drawAbout(sf::RenderTarget& target,
                         const sf::Vector2f& mousePos) const
{
    // Fond sombre
    sf::RectangleShape bg({ WIN_W, WIN_H });
    bg.setFillColor(sf::Color(5, 10, 25, 245));
    target.draw(bg);

    // Titre
    sf::Text title = makeText("_", 38, sf::Color(120, 200, 255));
    centerX(title, 28.f);
    target.draw(title);

    // Séparateur
    sf::RectangleShape sep({ WIN_W - 80.f, 2.f });
    sep.setPosition({ 40.f, 80.f });
    sep.setFillColor(sf::Color(80, 130, 255, 150));
    target.draw(sep);

    // Description du jeu
    const struct { float y; const char* text; sf::Color col; unsigned sz; } lines[] = {
        { 95.f,  "STORY ", sf::Color(255, 220, 80), 22 },
        { 122.f, "Your grandma is very sick.", sf::Color(220,220,220), 17 },
        { 145.f, "she needs her medicine urgenty! You have only 40s ", sf::Color(220,220,220), 17 },

        { 307.f, "CONTROLES", sf::Color(100, 255, 180), 22 },
        { 334.f, "  Right  / D — Move forward", sf::Color(220,220,220), 17 },
        { 357.f, "  lEFT / A — Move back ", sf::Color(220,220,220), 17 },
        { 380.f, "  SPACE / W / UP — Jump", sf::Color(220,220,220), 17 },
        { 403.f, "  DOWN / S / Ctrl — Crouch", sf::Color(220,220,220), 17 },
        { 426.f, "  ESC — pause / Back to menu", sf::Color(220,220,220), 17 },
    };

    for (const auto& l : lines)
    {
        sf::Text t = makeText(l.text, l.sz, l.col);
        if (l.sz >= 20)
            centerX(t, l.y);
        else
            t.setPosition({ 50.f, l.y });
        target.draw(t);
    }

    // Bouton Retour
    drawBtn(target, backBtn_, "< Back", 22, mousePos);
}

// ── drawCountdown ────────────────────────────────────────────────────────────
void Renderer::drawCountdown(sf::RenderTarget& target, float timer) const
{
    int cd = static_cast<int>(timer) + 1;
    std::string s = (cd > 0) ? std::to_string(cd) : "GO!";
    sf::Text t = makeText(s, 90,
        cd > 1 ? sf::Color::White : sf::Color(80, 230, 80));
    centerX(t, WIN_H / 2.f - 60.f);
    target.draw(t);
}

// ── drawPause ────────────────────────────────────────────────────────────────
void Renderer::drawPause(sf::RenderTarget& target) const
{
    sf::RectangleShape dim({ WIN_W, WIN_H });
    dim.setFillColor(sf::Color(0, 0, 0, 140));
    target.draw(dim);

    sf::Text p = makeText("PAUSE", 60, sf::Color::White);
    centerX(p, WIN_H / 2.f - 50.f);
    target.draw(p);

    sf::Text r = makeText("ESC = continue  |  Enter = menu", 24, sf::Color(200, 200, 200));
    centerX(r, WIN_H / 2.f + 20.f);
    target.draw(r);
}

// ── drawGameOver ─────────────────────────────────────────────────────────────
void Renderer::drawGameOver(sf::RenderTarget& target) const
{
    sf::RectangleShape dim({ WIN_W, WIN_H });
    dim.setFillColor(sf::Color(0, 0, 0, 170));
    target.draw(dim);

    sf::Text t1 = makeText("GAME OVER!", 40, sf::Color(220, 60, 60));
    centerX(t1, WIN_H / 2.f - 80.f);
    target.draw(t1);

    sf::Text t2 = makeText("Too Late...", 22,
                            sf::Color(200, 180, 180));
    centerX(t2, WIN_H / 2.f - 20.f);
    target.draw(t2);

    sf::Text t3 = makeText("Enter = Play again  |  Echap = menu",
                            22, sf::Color(200, 200, 200));
    centerX(t3, WIN_H / 2.f + 50.f);
    target.draw(t3);
}

// ── drawWin ──────────────────────────────────────────────────────────────────
void Renderer::drawWin(sf::RenderTarget& target, float timeLeft) const
{
    sf::RectangleShape dim({ WIN_W, WIN_H });
    dim.setFillColor(sf::Color(0, 30, 0, 170));
    target.draw(dim);

    sf::Text t1 = makeText("You Did It !", 38, sf::Color(80, 230, 100));
    centerX(t1, WIN_H / 2.f - 70.f);
    target.draw(t1);

    std::ostringstream ss;
    ss << "Time Left : " << std::fixed << std::setprecision(1) << timeLeft << "s";
    sf::Text t2 = makeText(ss.str(), 26, sf::Color(180, 255, 200));
    centerX(t2, WIN_H / 2.f - 10.f);
    target.draw(t2);

    sf::Text t3 = makeText("Enter = Play again  |  Echap = menu ",
                            22, sf::Color(200, 200, 200));
    centerX(t3, WIN_H / 2.f + 55.f);
    target.draw(t3);
}
