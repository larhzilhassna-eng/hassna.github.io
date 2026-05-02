#include "AssetManager.h"
#include <iostream>
#include <vector>
#include <string>
#include <fstream>      // pour vérifier l'existence des fichiers
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>

namespace
{
bool fileExists(const std::string& path)
{
    std::ifstream f(path.c_str());
    return f.good();
}

std::string findAssetPath(const std::string& relativePath)
{
    const std::vector<std::string> bases = {
        "",          // dossier courant
        "..",        // parent
        "../..",
        "../../.."
    };

    for (const auto& base : bases)
    {
        std::string candidate;
        if (base.empty())
            candidate = relativePath;
        else
            candidate = base + "/" + relativePath;

        if (fileExists(candidate))
            return candidate;
    }
    return relativePath;
}
}

// ── Constructeur ──────────────────────────────────────────
AssetManager::AssetManager()
    : sndJump(sbJump)
    , sndHitCar(sbHitCar)
    , sndHitSoft(sbHitSoft)
    , sndWin(sbWin)
    , sndOver(sbOver)
    , sndSlow(sbSlow)
{
    // bank_ est un deque, pas besoin de reserve
}

// ── Helpers privés ────────────────────────────────────────
sf::Texture& AssetManager::makeFallback(sf::Color col, unsigned w, unsigned h)
{
    bank_.emplace_back();
    sf::Image img;
    img.create(w, h, col);
    if (!bank_.back().loadFromImage(img))
        std::cerr << "[AssetManager] Could not create fallback texture\n";
    return bank_.back();
}

sf::Texture& AssetManager::loadTexture(const std::string& path)
{
    bank_.emplace_back();
    if (!bank_.back().loadFromFile(path))
    {
        std::cerr << "[AssetManager] Could not load: " << path
                  << "  -- using magenta fallback\n";
        sf::Image img;
        img.create(64, 64, sf::Color::Magenta);
        if (!bank_.back().loadFromImage(img))
            std::cerr << "[AssetManager] Could not create magenta fallback texture\n";
    }
    bank_.back().setSmooth(true);
    return bank_.back();
}

// ── loadAll ───────────────────────────────────────────────
void AssetManager::loadAll()
{
    // ── Font ──────────────────────────────────────────────
    if (!font.loadFromFile(findAssetPath("assets/fonts/main.ttf")))
    {
        std::cerr << "[AssetManager] main.ttf not found, trying system font\n";
        if (!font.loadFromFile(findAssetPath("/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf")))
            std::cerr << "[AssetManager] Could not load fallback font\n";
    }

    // ── Static sprites ────────────────────────────────────
    bg           = &loadTexture(findAssetPath("assets/sprites/bg_city.png"));
    grandma      = &loadTexture(findAssetPath("assets/sprites/grandma.png"));
    grandmaHouse = &loadTexture(findAssetPath("assets/sprites/grandma_shouse.png"));
    car          = &loadTexture(findAssetPath("assets/sprites/car.png"));
    trash        = &loadTexture(findAssetPath("assets/sprites/trash.png"));
    heart        = &loadTexture(findAssetPath("assets/sprites/heart.png"));
    bag          = &loadTexture(findAssetPath("assets/sprites/bag.png"));
    playerDead   = &loadTexture(findAssetPath("assets/sprites/player_dead.png"));

    // ── Player run frames (10) ────────────────────────────
    playerRun.resize(10);
    for (int i = 0; i < 10; ++i)
    {
        std::string path = findAssetPath("assets/sprites/player_run" + std::to_string(i+1) + ".png");
        if (!playerRun[i].loadFromFile(path))
        {
            sf::Image img;
            img.create(64, 128, sf::Color(100, 180, 255));
            if (!playerRun[i].loadFromImage(img))
                std::cerr << "[AssetManager] Could not build fallback player frame\n";
        }
        playerRun[i].setSmooth(true);
    }

    // ── Bird frames (2) ───────────────────────────────────
    bird.resize(2);
    for (int i = 0; i < 2; ++i)
    {
        std::string path = findAssetPath("assets/sprites/bird" + std::to_string(i+1) + ".png");
        if (!bird[i].loadFromFile(path))
        {
            sf::Image img;
            img.create(48, 32, sf::Color(255, 200, 50));
            if (!bird[i].loadFromImage(img))
                std::cerr << "[AssetManager] Could not build fallback bird frame\n";
        }
        bird[i].setSmooth(true);
    }

    // ── Sound buffers ─────────────────────────────────────
    auto loadBuf = [](sf::SoundBuffer& buf, const std::string& path)
    {
        if (!buf.loadFromFile(path))
            std::cerr << "[AssetManager] Missing sound: " << path << "\n";
    };

    loadBuf(sbJump,    findAssetPath("assets/sounds/sfx_jump.ogg"));
    loadBuf(sbHitCar,  findAssetPath("assets/sounds/sfx_hit_car.wav"));
    loadBuf(sbHitSoft, findAssetPath("assets/sounds/sfx_hit_soft.ogg"));
    loadBuf(sbWin,     findAssetPath("assets/sounds/sfx_win.wav"));
    loadBuf(sbOver,    findAssetPath("assets/sounds/sfx_gameover.wav"));
    loadBuf(sbSlow,    findAssetPath("assets/sounds/sfx_slowdown.ogg"));

    sndJump   .setBuffer(sbJump);
    sndHitCar .setBuffer(sbHitCar);
    sndHitSoft.setBuffer(sbHitSoft);
    sndWin    .setBuffer(sbWin);
    sndOver   .setBuffer(sbOver);
    sndSlow   .setBuffer(sbSlow);

    // ── Music ─────────────────────────────────────────────
    if (!menuMusic.openFromFile(findAssetPath("assets/sounds/music_menu.ogg")))
        std::cerr << "[AssetManager] Missing: music_menu.ogg\n";
    if (!gameMusic.openFromFile(findAssetPath("assets/sounds/music_game.ogg")))
        std::cerr << "[AssetManager] Missing: music_game.ogg\n";

    menuMusic.setLoop(true);  menuMusic.setVolume(60.f);
    gameMusic.setLoop(true);  gameMusic.setVolume(55.f);
}