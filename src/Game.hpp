#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <memory>
#include "Button.hpp"
#include "Match.hpp"
#include "AI.hpp"

enum class GamePhase {
    PLAYER_TURN,
    AI_THINKING,
    ANIMATING,
    GAME_OVER
};

class Game {
public:
    Game();
    void run();

private:
    void processEvents();
    void update(float dt);
    void render();

    void initMatches();
    void playerTake(int n);
    void aiTurn();
    void takeMatches(int n, bool byAI);
    void checkGameOver();
    void resetGame();

    void drawBackground();
    void drawHUD();
    void drawMessage();

    sf::RenderWindow m_window;
    sf::Font         m_font;
    sf::Texture      m_matchTex;

    std::vector<Match>          m_matches;
    std::vector<Match>          m_fallingMatches;
    std::vector<std::unique_ptr<Button>> m_buttons;
    std::unique_ptr<Button>     m_restartBtn;

    AI          m_ai;
    int         m_totalMatches = 15;
    int         m_matchesLeft  = 15;
    GamePhase   m_phase        = GamePhase::PLAYER_TURN;
    float       m_aiTimer      = 0.f;
    float       m_aiDelay      = 1.2f; // délai avant que l’IA fasse son move
    int         m_aiTaking     = 0;

    std::string m_message;
    std::string m_subMessage;
    float       m_msgAlpha     = 0.f;

    // Particules de flammes (juste pour le décor)
    struct Particle {
        sf::Vector2f pos, vel;
        float life, maxLife, size;
        sf::Color color;
    };
    std::vector<Particle> m_particles;
    void spawnParticle();
    void updateParticles(float dt);
};
