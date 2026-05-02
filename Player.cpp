#include "Player.h"
#include <cmath>
#include <algorithm>

namespace
{
constexpr float PLAYER_START_X       = 120.f;
constexpr float PLAYER_RUN_ORIGIN_Y  = 838.f;
constexpr float PLAYER_DEAD_ORIGIN_Y = 804.f;
} // namespace

// ── Constructeur ─────────────────────────────────────────────────────────────
Player::Player(const std::vector<sf::Texture>& runFrames,
               const sf::Texture&              deadTex)
    : runFrames_(runFrames), deadTex_(deadTex), sprite_(runFrames[0])
{
    scaleBase_ = PLAYER_H / static_cast<float>(runFrames_[0].getSize().y);
    sprite_.setScale({ scaleBase_, scaleBase_ });
    reset();
}

// ── Reset ─────────────────────────────────────────────────────────────────────
void Player::reset()
{
    sprite_.setScale({ scaleBase_, scaleBase_ });

    velY_        = 0.f;
    speed_       = BASE_SPEED;
    slowTimer_   = 0.f;
    onGround_    = true;
    jumpQueued_  = false;
    dead_        = false;
    crouching_   = false;
    facingRight_ = true;
    animFrame_   = 0;
    animTimer_   = 0.f;
    moving_      = false;

    setTextureFrame(runFrames_[0], PLAYER_RUN_ORIGIN_Y);
    setRoadPose(PLAYER_START_X);
}

// ── handleInput ───────────────────────────────────────────────────────────────
void Player::handleInput(float dt)
{
    if (dead_) return;

    moving_ = false;

    // Déplacement horizontal — vitesse (concept : touche clavier vitesse)
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D))
    {
        sprite_.move({ speed_ * dt, 0.f });
        facingRight_ = true;
        moving_      = true;
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A))
    {
        sprite_.move({ -speed_ * dt, 0.f });
        facingRight_ = false;
        moving_      = true;
    }

    // Se baisser — Bas, S, ou Ctrl gauche (concept : touche se baisser)
    bool wantCrouch = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down)   ||
                      sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)       ||
                      sf::Keyboard::isKeyPressed(sf::Keyboard::Key::LControl);
    crouch(wantCrouch && onGround_);

    updateFacing();
    clampToWorld();
}

// ── applyPhysics ─────────────────────────────────────────────────────────────
void Player::applyPhysics(float dt)
{
    if (jumpQueued_ && onGround_ && !dead_ && !crouching_)
    {
        velY_       = JUMP_FORCE;
        onGround_   = false;
        jumpQueued_ = false;
    }
    else
    {
        jumpQueued_ = false;
    }

    velY_ += GRAVITY * dt;
    sprite_.move({ 0.f, velY_ * dt });

    float groundFeet = GROUND_Y;
    if (sprite_.getPosition().y >= groundFeet)
    {
        sprite_.setPosition({ sprite_.getPosition().x, groundFeet });
        velY_     = 0.f;
        onGround_ = true;
    }
}

// ── animate ───────────────────────────────────────────────────────────────────
void Player::animate(float dt)
{
    if (dead_) return;

    if (moving_ || !onGround_)
    {
        animTimer_ += dt;
        float fps = (speed_ < BASE_SPEED) ? 0.10f : 0.06f;
        if (animTimer_ >= fps)
        {
            animFrame_ = (animFrame_ + 1) % 10;
            sprite_.setTexture(runFrames_[animFrame_]);
            animTimer_ = 0.f;
        }
    }
}

// ── Actions ───────────────────────────────────────────────────────────────────
void Player::queueJump()
{
    if (!crouching_) jumpQueued_ = true;
}

void Player::crouch(bool active)
{
    if (crouching_ == active) return;
    crouching_ = active;

    if (crouching_)
    {
        // Se baisser : échelle verticale réduite de moitié
        sprite_.setScale({
            facingRight_ ? -scaleBase_ : scaleBase_,
            scaleBase_ * 0.55f
        });
    }
    else
    {
        sprite_.setScale({
            facingRight_ ? -scaleBase_ : scaleBase_,
            scaleBase_
        });
    }
}

void Player::applySlow()
{
    speed_     = BASE_SPEED * SLOW_FACTOR;
    slowTimer_ = SLOW_DURATION;
}

void Player::updateSlow(float dt)
{
    if (slowTimer_ > 0.f)
    {
        slowTimer_ -= dt;
        if (slowTimer_ <= 0.f)
        {
            slowTimer_ = 0.f;
            speed_     = BASE_SPEED;
        }
    }
}

void Player::die()
{
    dead_      = true;
    crouching_ = false;
    sprite_.setScale({ facingRight_ ? -scaleBase_ : scaleBase_, scaleBase_ });
    setTextureFrame(deadTex_, PLAYER_DEAD_ORIGIN_Y);
}

// ── Hitbox ────────────────────────────────────────────────────────────────────
sf::FloatRect Player::hitbox() const
{
    sf::FloatRect r = sprite_.getGlobalBounds();
    r.left   += r.width  * 0.20f;
    r.top    += r.height * 0.10f;
    r.width  *= 0.60f;
    r.height *= crouching_ ? 0.60f : 0.85f;   // hitbox réduite en position basse
    return r;
}

sf::Vector2f Player::position() const
{
    sf::FloatRect bounds = sprite_.getGlobalBounds();
    return sf::Vector2f(bounds.left, bounds.top);
}

// ── Draw ──────────────────────────────────────────────────────────────────────
void Player::draw(sf::RenderTarget& target) const
{
    target.draw(sprite_);
}

// ── Helpers privés ────────────────────────────────────────────────────────────
void Player::setRoadPose(float leftX)
{
    sf::FloatRect bounds = sprite_.getGlobalBounds();
    sprite_.setPosition(leftX + bounds.width * 0.5f, GROUND_Y);
}

void Player::setTextureFrame(const sf::Texture& texture, float originY)
{
    sprite_.setTexture(texture, true);
    sprite_.setOrigin({
        static_cast<float>(texture.getSize().x) * 0.5f,
        originY
    });
    updateFacing();
}

void Player::updateFacing()
{
    float sx = std::abs(scaleBase_);
    float sy = crouching_ ? sx * 0.55f : sx;
    sprite_.setScale({ facingRight_ ? -sx : sx, sy });
}

void Player::clampToWorld()
{
    sf::FloatRect bounds = sprite_.getGlobalBounds();

    if (bounds.left < 0.f)
        sprite_.move(-bounds.left, 0.f);

    bounds = sprite_.getGlobalBounds();
    float overflow = bounds.left + bounds.width - WORLD_W;
    if (overflow > 0.f)
        sprite_.move(-overflow, 0.f);
}
