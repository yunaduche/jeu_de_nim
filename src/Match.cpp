#include "Match.hpp"
#include <cstdlib>
#include <cmath>

void Match::startFalling() {
    state = MatchState::FALLING;
    // Drift en mode sideways + vitesse vers le bas (ça fait genre)
    velocity.x = (float)(std::rand() % 200 - 100);
    velocity.y = -(float)(std::rand() % 100 + 50);
    rotSpeed = (float)(std::rand() % 400 - 200);
}

void Match::update(float dt) {
    if (state != MatchState::FALLING) return;

    // Gravité 
    velocity.y += 600.f * dt;

    sf::Vector2f pos = sprite.getPosition();
    pos += velocity * dt;
    sprite.setPosition(pos);

    rotation += rotSpeed * dt;
    sprite.setRotation(rotation);

    // Fade out (ça disparaît vibe)
    alpha -= 300.f * dt;
    if (alpha < 0.f) alpha = 0.f;
    sprite.setColor(sf::Color(255, 255, 255, static_cast<sf::Uint8>(alpha)));

    if (alpha <= 0.f || pos.y > 700.f) {
        state = MatchState::GONE;
    }
}
