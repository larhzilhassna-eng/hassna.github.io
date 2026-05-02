#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <deque>
#include <vector>
#include <string>

// Loads and owns every texture, font, sound and music in the game.
// All textures are stored in a stable deque-like bank so that
// sf::Sprite references stay valid after further loads.
class AssetManager
{
public:
    AssetManager();

    // ── Textures ──────────────────────────────────────
    sf::Texture& loadTexture(const std::string& path);

    // Pre-loaded named textures
    sf::Texture* bg           = nullptr;
    sf::Texture* grandma      = nullptr;
    sf::Texture* grandmaHouse = nullptr;
    sf::Texture* car          = nullptr;
    sf::Texture* trash        = nullptr;
    sf::Texture* heart        = nullptr;
    sf::Texture* bag          = nullptr;
    sf::Texture* playerDead   = nullptr;

    std::vector<sf::Texture> playerRun;   // 10 frames
    std::vector<sf::Texture> bird;        // 2 frames

    // ── Font ──────────────────────────────────────────
    sf::Font font;

    // ── Sounds ────────────────────────────────────────
    sf::SoundBuffer sbJump, sbHitCar, sbHitSoft, sbWin, sbOver, sbSlow;
    sf::Sound sndJump, sndHitCar, sndHitSoft, sndWin, sndOver, sndSlow;

    // ── Music ─────────────────────────────────────────
    sf::Music menuMusic;
    sf::Music gameMusic;

    // Load everything from disk
    void loadAll();

private:
    std::deque<sf::Texture> bank_;   // stable storage

    sf::Texture& makeFallback(sf::Color col = sf::Color::Magenta,
                              unsigned w = 64, unsigned h = 64);
};
