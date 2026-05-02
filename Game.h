#pragma once
#include <SFML/Graphics.hpp>
#include <memory>
#include "Constants.h"
#include "GameState.h"
#include "AssetManager.h"
#include "Player.h"
#include "ObstacleManager.h"
#include "World.h"
#include "HUD.h"
#include "Renderer.h"
#include "Particle.h"
#include "Popup.h"
#include "ScreenShake.h"

// ─────────────────────────────────────────────────────────────────────────────
// Classe Game — Agrégation de tous les systèmes (concept C++ : Agrégation)
// Utilise unique_ptr pour gérer la durée de vie des systèmes
// ─────────────────────────────────────────────────────────────────────────────
class Game
{
public:
    // Constructeur / Destructeur (concept C++)
    Game();
    ~Game() = default;

    void run();

private:
    // ── Fenêtre & vues ────────────────────────────────
    sf::RenderWindow window_;
    sf::View         gameView_;
    sf::View         uiView_;
    sf::Clock        clock_;

    // ── Systèmes (Agrégation via unique_ptr) ──────────
    AssetManager    assets_;
    std::unique_ptr<Player>          player_;
    std::unique_ptr<ObstacleManager> obstacles_;
    std::unique_ptr<World>           world_;
    std::unique_ptr<HUD>             hud_;
    std::unique_ptr<Renderer>        renderer_;

    // ── Effets visuels (STL : vector) ─────────────────
    std::vector<Particle> particles_;
    std::vector<Popup>    popups_;
    ScreenShake           shake_;

    // ── Variables de jeu ──────────────────────────────
    GameState state_          = GameState::MENU;
    float     timeLeft_       = GAME_TIME;
    int       lives_          = LIVES;
    float     countdownTimer_ = 3.f;
    bool      playerDead_     = false;
    float     deadTimer_      = 0.f;
    float     elapsed_        = 0.f;

    // ── Méthodes privées ──────────────────────────────
    void processEvents();
    void update(float dt);
    void render();

    void resetGame();
    void startGame();
    void goToAbout();
    void goToMenu();

    // Choc fatal (barbelés, explosion) → perte d'une vie
    void onFatalHit();
    // Choc partiel (drone, serpent) → ralentissement
    void onSoftHit();
    void onWin();
    void onGameOver();

    void updateCamera();

    void handleMenuClick(const sf::Vector2f& mp);
    void handleAboutClick(const sf::Vector2f& mp);
    void handleKeyPressed(sf::Keyboard::Key key);
};
