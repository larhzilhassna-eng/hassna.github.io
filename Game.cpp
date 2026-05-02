#include "Game.h"
#include <cstdlib>
#include <ctime>
#include <cmath>
#include <algorithm>

// ── Constructeur ─────────────────────────────────────────────────────────────
Game::Game()
    : window_(sf::VideoMode(static_cast<unsigned>(WIN_W),
                              static_cast<unsigned>(WIN_H)),
              "Medicine Rush", sf::Style::Close)
    , gameView_(sf::FloatRect(0.f, 0.f, WIN_W, WIN_H))
    , uiView_  (sf::FloatRect(0.f, 0.f, WIN_W, WIN_H))
{
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    window_.setFramerateLimit(60);
    window_.setVerticalSyncEnabled(true);

    // Chargement des assets (peut lever des exceptions std internes)
    assets_.loadAll();

    // Agrégation : chaque système reçoit une référence/pointer vers assets_
    player_    = std::make_unique<Player>(assets_.playerRun, *assets_.playerDead);
    obstacles_ = std::make_unique<ObstacleManager>(assets_);
    world_     = std::make_unique<World>(assets_);
    hud_       = std::make_unique<HUD>(assets_);
    renderer_  = std::make_unique<Renderer>(assets_);

    assets_.menuMusic.play();
}

// ── run ──────────────────────────────────────────────────────────────────────
void Game::run()
{
    while (window_.isOpen())
    {
        float dt = clock_.restart().asSeconds();
        dt = std::min(dt, 0.05f);

        processEvents();
        update(dt);
        render();
    }
}

// ── processEvents ─────────────────────────────────────────────────────────────
void Game::processEvents()
{
    sf::Event event;
    while (window_.pollEvent(event))
    {
        if (event.type == sf::Event::Closed)
            window_.close();

        if (event.type == sf::Event::KeyPressed)
            handleKeyPressed(event.key.code);

        if (event.type == sf::Event::MouseButtonPressed &&
            event.mouseButton.button == sf::Mouse::Left)
        {
            sf::Vector2f mp = window_.mapPixelToCoords(
                sf::Mouse::getPosition(window_), uiView_);

            if (state_ == GameState::MENU)
                handleMenuClick(mp);
            else if (state_ == GameState::ABOUT)
                handleAboutClick(mp);
        }
    }
}

void Game::handleKeyPressed(sf::Keyboard::Key key)
{
    using K = sf::Keyboard::Key;

    // Sauter (concept : touche saut)
    if (state_ == GameState::GAME &&
        (key == K::Space || key == K::Up || key == K::W))
    {
        player_->queueJump();
    }

    // Pause / reprise / menu
    if (key == K::Escape)
    {
        if      (state_ == GameState::GAME)      state_ = GameState::PAUSE;
        else if (state_ == GameState::PAUSE)     state_ = GameState::GAME;
        else if (state_ == GameState::ABOUT)     state_ = GameState::MENU;
        else if (state_ == GameState::GAMEOVER ||
                 state_ == GameState::WIN)       goToMenu();
    }

    // Rejouer depuis écrans de fin
    if (key == K::Enter &&
        (state_ == GameState::GAMEOVER || state_ == GameState::WIN))
    {
        startGame();
    }
}

void Game::handleMenuClick(const sf::Vector2f& mp)
{
    if (renderer_->overPlay (mp)) startGame();
    if (renderer_->overAbout(mp)) goToAbout();
    if (renderer_->overQuit (mp)) window_.close();
}

void Game::handleAboutClick(const sf::Vector2f& mp)
{
    if (renderer_->overBack(mp)) state_ = GameState::MENU;
}

// ── update ────────────────────────────────────────────────────────────────────
void Game::update(float dt)
{
    shake_.update(dt);

    if (state_ == GameState::COUNTDOWN)
    {
        countdownTimer_ -= dt;
        if (countdownTimer_ <= 0.f)
            state_ = GameState::GAME;
        return;
    }

    if (state_ == GameState::GAME)
    {
        if (playerDead_)
        {
            player_->applyPhysics(dt);
            deadTimer_ -= dt;
            if (deadTimer_ <= 0.f) onGameOver();
            return;
        }

        timeLeft_ -= dt;
        elapsed_  += dt;
        if (timeLeft_ <= 0.f)
        {
            timeLeft_ = 0.f;
            onGameOver();
            return;
        }

        player_->handleInput(dt);
        player_->applyPhysics(dt);
        player_->updateSlow(dt);
        player_->animate(dt);

        obstacles_->update(dt, player_->position().x, elapsed_);

        // Collision — polymorphisme : le type d'obstacle détermine la réaction
        ObstacleType hitType;
        if (obstacles_->checkCollision(player_->hitbox(), hitType))
        {
            // Défaite totale : barbelés ou explosion
            if (hitType == ObstacleType::BARBELE ||
                hitType == ObstacleType::EXPLOSION)
            {
                onFatalHit();
            }
            else   // Défaite partielle : drone ou serpent
            {
                onSoftHit();
            }
        }

        if (world_->playerReachedGrandma(player_->hitbox()))
            onWin();

        world_->update(dt);
        updateParticles(particles_, dt);
        updatePopups(popups_, dt);
        updateCamera();
    }

    // Mise à jour monde même en menu/pause
    if (state_ == GameState::MENU   ||
        state_ == GameState::ABOUT  ||
        state_ == GameState::PAUSE  ||
        state_ == GameState::GAMEOVER ||
        state_ == GameState::WIN)
    {
        world_->update(dt);
    }
}

// ── render ────────────────────────────────────────────────────────────────────
void Game::render()
{
    window_.clear(sf::Color(30, 20, 50));

    // Couche monde
    window_.setView(gameView_);

    if (state_ != GameState::MENU && state_ != GameState::ABOUT)
    {
        world_->draw(window_);
        world_->drawDistanceLabel(window_, player_->position().x, assets_.font);
        obstacles_->draw(window_);
        player_->draw(window_);

        for (auto& p : particles_) window_.draw(p.shape);
        for (auto& p : popups_)    window_.draw(p.text);
    }

    // Couche UI
    window_.setView(uiView_);

    sf::Vector2f mp = window_.mapPixelToCoords(
        sf::Mouse::getPosition(window_), uiView_);

    switch (state_)
    {
    case GameState::MENU:
        renderer_->drawMenu(window_, mp);
        break;

    case GameState::ABOUT:
        renderer_->drawAbout(window_, mp);
        break;

    case GameState::COUNTDOWN:
        hud_->draw(window_, timeLeft_, lives_, player_->slowTimer());
        renderer_->drawCountdown(window_, countdownTimer_);
        break;

    case GameState::GAME:
        hud_->draw(window_, timeLeft_, lives_, player_->slowTimer());
        break;

    case GameState::PAUSE:
        hud_->draw(window_, timeLeft_, lives_, player_->slowTimer());
        renderer_->drawPause(window_);
        break;

    case GameState::GAMEOVER:
        renderer_->drawGameOver(window_);
        break;

    case GameState::WIN:
        renderer_->drawWin(window_, timeLeft_);
        break;
    }

    window_.display();
}

// ── resetGame ─────────────────────────────────────────────────────────────────
void Game::resetGame()
{
    player_->reset();
    obstacles_->clear();
    particles_.clear();
    popups_.clear();

    timeLeft_       = GAME_TIME;
    lives_          = LIVES;
    elapsed_        = 0.f;
    playerDead_     = false;
    deadTimer_      = 0.f;
    countdownTimer_ = 3.f;

    shake_ = {};
}

void Game::startGame()
{
    assets_.menuMusic.stop();
    assets_.gameMusic.play();
    resetGame();
    state_ = GameState::COUNTDOWN;
}

void Game::goToAbout()
{
    state_ = GameState::ABOUT;
}

void Game::goToMenu()
{
    assets_.gameMusic.stop();
    assets_.menuMusic.play();
    state_ = GameState::MENU;
}

// ── onFatalHit — barbelés ou explosion — perte d'une vie ─────────────────────
void Game::onFatalHit()
{
    assets_.sndHitCar.play();
    lives_--;
    shake_.trigger(0.4f, 12.f);

    // Nom de l'obstacle pour le message (template utilisé en interne)
    const char* obstName = "TOUCHE !";
    addPopup(popups_,
             obstName,
             { player_->position().x, player_->position().y - 20.f },
             assets_.font,
             sf::Color(255, 60, 60), 32);

    spawnParticles(particles_,
                   { player_->position().x + 30.f,
                     player_->position().y + 30.f },
                   sf::Color(255, 80, 50));

    if (lives_ <= 0)
    {
        player_->die();
        playerDead_ = true;
        deadTimer_  = 2.0f;
        assets_.sndOver.play();
    }
}

// ── onSoftHit — drone ou serpent — ralentissement ────────────────────────────
void Game::onSoftHit()
{
    assets_.sndHitSoft.play();
    assets_.sndSlow.play();
    player_->applySlow();
    shake_.trigger(0.15f, 5.f);

    addPopup(popups_,
             "RALENTI !",
             { player_->position().x, player_->position().y - 20.f },
             assets_.font,
             sf::Color(255, 200, 50), 26);

    spawnParticles(particles_,
                   { player_->position().x + 30.f,
                     player_->position().y + 30.f },
                   sf::Color(255, 200, 50));
}

// ── onWin ─────────────────────────────────────────────────────────────────────
void Game::onWin()
{
    assets_.gameMusic.stop();
    assets_.sndWin.play();

    spawnParticles(particles_,
                   { player_->position().x + 20.f,
                     player_->position().y },
                   sf::Color(80, 230, 120), 40);

    state_ = GameState::WIN;
}

// ── onGameOver ────────────────────────────────────────────────────────────────
void Game::onGameOver()
{
    assets_.gameMusic.stop();
    if (!playerDead_) assets_.sndOver.play();

    spawnParticles(particles_,
                   { WIN_W / 2.f, WIN_H / 2.f },
                   sf::Color(200, 50, 50), 30);

    state_ = GameState::GAMEOVER;
}

// ── updateCamera ──────────────────────────────────────────────────────────────
void Game::updateCamera()
{
    float cx = player_->position().x + WIN_W * 0.35f;
    cx = std::max(WIN_W / 2.f, std::min(WORLD_W - WIN_W / 2.f, cx));

    sf::Vector2f shakeOff = shake_.offset();
    gameView_.setCenter({ cx + shakeOff.x, WIN_H / 2.f + shakeOff.y });
}
