#pragma once
#include <SFML/Graphics.hpp>

enum class MatchState {
    IDLE,
    FALLING,   // chute
    GONE
};

struct Match {
    sf::Sprite sprite;
    sf::Vector2f targetPos;
    sf::Vector2f velocity;
    float rotation = 0.f;
    float rotSpeed = 0.f;
    float alpha = 255.f;
    MatchState state = MatchState::IDLE;

    void update(float dt);
    void startFalling();
    bool isDone() const { return state == MatchState::GONE; } // t’es OUT
};
