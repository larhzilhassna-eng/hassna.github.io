#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <cmath>
#include <cstdlib>
#include <string>
#include <stdexcept>

// ─────────────────────────────────────────────────────────────────────────────
// ObstacleType enum — correspond aux obstacles du cahier des charges
// ─────────────────────────────────────────────────────────────────────────────
enum class ObstacleType
{
    BARBELE,    // barbelés  → défaite totale (perd une vie)
    EXPLOSION,  // explosion → défaite totale (perd une vie)
    DRONE,      // drone     → défaite partielle (ralentit)
    SERPENT     // serpent   → défaite partielle (ralentit)
};

// ─────────────────────────────────────────────────────────────────────────────
// Exception spécialisée pour les obstacles
// Concept C++ : Exceptions
// ─────────────────────────────────────────────────────────────────────────────
class ObstacleException : public std::runtime_error
{
public:
    explicit ObstacleException(const std::string& msg)
        : std::runtime_error("ObstacleException: " + msg) {}
};

// ─────────────────────────────────────────────────────────────────────────────
// Classe de base abstraite — tous les obstacles héritent de cette classe
// Concept C++ : Classes/Objets, Héritage, Polymorphisme
// ─────────────────────────────────────────────────────────────────────────────
class ObstacleBase
{
public:
    // Constructeur / Destructeur (concept C++)
    explicit ObstacleBase(const sf::Texture& texture, ObstacleType t)
        : sprite_(texture), type_(t), dead_(false), speedX_(300.f)
    {}

    virtual ~ObstacleBase() = default;

    // ── Interface polymorphique (méthodes virtuelles pures) ──
    virtual void update(float dt, const std::vector<sf::Texture>& frames) = 0;
    virtual sf::FloatRect getHitbox() const;

    // ── Surcharge d'opérateur (concept C++) ──
    // Deux obstacles sont "égaux" s'ils ont le même type et la même position X
    bool operator==(const ObstacleBase& other) const
    {
        return type_ == other.type_ &&
               static_cast<int>(sprite_.getPosition().x) ==
               static_cast<int>(other.sprite_.getPosition().x);
    }

    bool operator!=(const ObstacleBase& other) const { return !(*this == other); }

    // ── Accesseurs ──
    ObstacleType  getType()  const { return type_; }
    bool          isDead()   const { return dead_; }
    void          kill()           { dead_ = true; }
    sf::Sprite&   getSprite()      { return sprite_; }
    const sf::Sprite& getSprite() const { return sprite_; }
    float         getSpeedX() const { return speedX_; }
    void          setSpeedX(float s) { speedX_ = s; }

    // Vérifie que le sprite est valide (exception si texture invalide)
    void validate() const
    {
        if (sprite_.getTexture() == nullptr)
            throw ObstacleException("Sprite sans texture valide.");
    }

    void draw(sf::RenderTarget& target) const { target.draw(sprite_); }

protected:
    sf::Sprite   sprite_;
    ObstacleType type_;
    bool         dead_;
    float        speedX_;
    float        animTimer_ = 0.f;
    int          frame_     = 0;
};

// ─────────────────────────────────────────────────────────────────────────────
// Template utilitaire : calcule le score de vitesse selon le type
// Concept C++ : Templates
// ─────────────────────────────────────────────────────────────────────────────
template<typename T>
T obstacleSpeedBonus(ObstacleType type, T baseSpeed)
{
    switch (type)
    {
    case ObstacleType::DRONE:    return baseSpeed + static_cast<T>(60);
    case ObstacleType::SERPENT:  return baseSpeed + static_cast<T>(0);
    case ObstacleType::BARBELE:  return baseSpeed + static_cast<T>(0);
    case ObstacleType::EXPLOSION:return baseSpeed + static_cast<T>(0);
    default: return baseSpeed;
    }
}

// ─────────────────────────────────────────────────────────────────────────────
// Barbelés — obstacle au sol, défaite totale
// ─────────────────────────────────────────────────────────────────────────────
class ObstacleBarbele : public ObstacleBase
{
public:
    explicit ObstacleBarbele(const sf::Texture& tex)
        : ObstacleBase(tex, ObstacleType::BARBELE)
    { speedX_ = 0.f; }

    void update(float dt, const std::vector<sf::Texture>& /*frames*/) override
    {
        // Immobile, pas d'animation
        (void)dt;
    }
};

// ─────────────────────────────────────────────────────────────────────────────
// Explosion — obstacle au sol qui avance, défaite totale
// ─────────────────────────────────────────────────────────────────────────────
class ObstacleExplosion : public ObstacleBase
{
public:
    explicit ObstacleExplosion(const sf::Texture& tex)
        : ObstacleBase(tex, ObstacleType::EXPLOSION)
    { speedX_ = 360.f; }

    void update(float dt, const std::vector<sf::Texture>& /*frames*/) override
    {
        // Tremblement visuel
        animTimer_ += dt;
        if (animTimer_ >= 0.08f)
        {
            float jitter = (rand() % 6) - 3.f;
            sprite_.move({ 0.f, jitter });
            animTimer_ = 0.f;
        }
    }
};

// ─────────────────────────────────────────────────────────────────────────────
// Drone — obstacle en l'air, défaite partielle (ralentissement)
// ─────────────────────────────────────────────────────────────────────────────
class ObstacleDrone : public ObstacleBase
{
public:
    explicit ObstacleDrone(const sf::Texture& tex)
        : ObstacleBase(tex, ObstacleType::DRONE)
        , baseY_(0.f), ampY_(22.f), phaseY_(0.f)
    { speedX_ = obstacleSpeedBonus<float>(ObstacleType::DRONE, 260.f); }

    void setBaseY(float y) { baseY_ = y; sprite_.setPosition({ sprite_.getPosition().x, y }); }

    void update(float dt, const std::vector<sf::Texture>& frames) override
    {
        // Animation ailes (utilise les frames bird)
        animTimer_ += dt;
        if (animTimer_ >= 0.10f && frames.size() >= 2)
        {
            frame_ = 1 - frame_;
            sprite_.setTexture(frames[frame_]);
            animTimer_ = 0.f;
        }
        // Bobbing sinusoïdal
        phaseY_ += dt * 3.2f;
        sprite_.setPosition({ sprite_.getPosition().x,
                               baseY_ + std::sin(phaseY_) * ampY_ });
    }

private:
    float baseY_, ampY_, phaseY_;
};

// ─────────────────────────────────────────────────────────────────────────────
// Serpent — obstacle au sol lent, défaite partielle (ralentissement)
// ─────────────────────────────────────────────────────────────────────────────
class ObstacleSerpent : public ObstacleBase
{
public:
    explicit ObstacleSerpent(const sf::Texture& tex)
        : ObstacleBase(tex, ObstacleType::SERPENT)
        , waveTimer_(0.f)
    { speedX_ = 0.f; }

    void update(float dt, const std::vector<sf::Texture>& /*frames*/) override
    {
        // Ondulation verticale légère pour simuler le serpent
        waveTimer_ += dt * 4.f;
        float dy = std::sin(waveTimer_) * 0.5f;
        sprite_.move({ 0.f, dy });
    }

private:
    float waveTimer_;
};

// ─────────────────────────────────────────────────────────────────────────────
// Implémentation inline de getHitbox (boîte réduite pour fairness)
// ─────────────────────────────────────────────────────────────────────────────
inline sf::FloatRect ObstacleBase::getHitbox() const
{
    sf::FloatRect r = sprite_.getGlobalBounds();
    r.left   += r.width  * 0.12f;
    r.top    += r.height * 0.12f;
    r.width  *= 0.76f;
    r.height *= 0.76f;
    return r;
}
