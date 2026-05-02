#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "Constants.h"

// ─────────────────────────────────────────────────────────────────────────────
// Classe Player — Concept C++ : Classes/Objets, Constructeur/Destructeur
// ─────────────────────────────────────────────────────────────────────────────
class Player
{
public:
    // Constructeur explicite (concept C++ : Constructeur)
    explicit Player(const std::vector<sf::Texture>& runFrames,
                    const sf::Texture&              deadTex);

    // Destructeur (concept C++ : Destructeur)
    ~Player() = default;

    // ── Mise à jour ────────────────────────────────────
    void handleInput(float dt);
    void applyPhysics(float dt);
    void animate(float dt);

    // ── Actions ───────────────────────────────────────
    void queueJump();
    void crouch(bool active);    // se baisser (Bas / S / Ctrl)
    void applySlow();
    void updateSlow(float dt);
    void die();

    // ── Requêtes ──────────────────────────────────────
    sf::FloatRect hitbox()     const;
    sf::Vector2f  position()   const;
    bool          isDead()     const { return dead_; }
    bool          isOnGround() const { return onGround_; }
    bool          isCrouching()const { return crouching_; }
    float         speed()      const { return speed_; }
    float         slowTimer()  const { return slowTimer_; }

    // ── Reset ─────────────────────────────────────────
    void reset();

    // ── Dessin ────────────────────────────────────────
    void draw(sf::RenderTarget& target) const;

    // ── Surcharge opérateur == (concept C++) ──────────
    // Deux joueurs sont "identiques" s'ils partagent la même position
    bool operator==(const Player& other) const
    {
        return position().x == other.position().x &&
               position().y == other.position().y;
    }

private:
    // Références (concept C++ : Pointeurs/Références)
    const std::vector<sf::Texture>& runFrames_;
    const sf::Texture&              deadTex_;

    sf::Sprite sprite_;

    float velY_       = 0.f;
    float speed_      = BASE_SPEED;
    float slowTimer_  = 0.f;
    bool  onGround_   = true;
    bool  jumpQueued_ = false;
    bool  dead_       = false;
    bool  crouching_  = false;
    bool  facingRight_= true;

    // Animation
    int   animFrame_  = 0;
    float animTimer_  = 0.f;
    bool  moving_     = false;

    float scaleBase_  = 1.f;

    void setRoadPose(float leftX);
    void setTextureFrame(const sf::Texture& texture, float originY);
    void updateFacing();
    void clampToWorld();
};
