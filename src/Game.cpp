#include "Game.hpp"
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <sstream>
#include <iostream>
#include <algorithm>

// ── Layout constants 
static const int   WIN_W         = 900;
static const int   WIN_H         = 600;
static const float MATCH_W       = 18.f;
static const float MATCH_H       = 90.f;
static const float MATCH_SCALE   = 0.22f;   // zoom du sprite (mode full stylé)
static const int   MATCHES_PER_ROW = 8;
static const float AREA_LEFT     = 80.f;
static const float AREA_TOP      = 120.f;
static const float MATCH_GAP_X   = 70.f;
static const float MATCH_GAP_Y   = 130.f;

// ── Constructor
Game::Game()
    : m_window(sf::VideoMode(WIN_W, WIN_H), "Jeu de Nim",
               sf::Style::Titlebar | sf::Style::Close)
{
    m_window.setFramerateLimit(60);
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    // ── Font (la vibe du texte) ──────────────────────────────────────────
    if (!m_font.loadFromFile("assets/font.ttf")) {
       
    }

    // ── Texture des allumettes (le skin) ──────────────────────────────────
    if (!m_matchTex.loadFromFile("assets/match.png")) {
        // Si le PNG manque, on fait une texture inventé
        sf::Image img;
        img.create(40, 180, sf::Color::Transparent);
        // Bout bois (brun)
        for (int y = 30; y < 180; ++y)
            for (int x = 12; x < 28; ++x)
                img.setPixel(x, y, sf::Color(139, 90, 43));
        // Head rouge/orange (ça pop visuellement)
        for (int y = 0; y < 34; ++y)
            for (int x = 8; x < 32; ++x) {
                float cx = 20.f, cy = 17.f;
                float dx = x - cx, dy = y - cy;
                if (dx*dx/(12.f*12.f) + dy*dy/(17.f*17.f) <= 1.f)
                    img.setPixel(x, y, y < 10 ? sf::Color(255,80,0) : sf::Color(200,40,0));
            }
        m_matchTex.loadFromImage(img);
        m_matchTex.setSmooth(true);
    }

    // ── Buttons
    float btnY  = WIN_H - 100.f;
    float btnW  = 160.f, btnH = 50.f;
    float gap   = 30.f;
    float totalW = 3 * btnW + 2 * gap;
    float startX = (WIN_W - totalW) / 2.f;

    auto makeBtn = [&](const std::string& lbl, float x, int take) {
        m_buttons.push_back(std::make_unique<Button>(
            lbl, sf::Vector2f(x, btnY), sf::Vector2f(btnW, btnH),
            m_font, [this, take]() { playerTake(take); }));
    };
    makeBtn("Prendre 1", startX,              1);
    makeBtn("Prendre 2", startX + btnW + gap, 2);
    makeBtn("Prendre 3", startX + 2*(btnW+gap), 3);

    m_restartBtn = std::make_unique<Button>(
        "Rejouer", sf::Vector2f(WIN_W/2.f - 80.f, WIN_H/2.f + 80.f),
        sf::Vector2f(160.f, 46.f), m_font, [this]() { resetGame(); });

    initMatches();

    m_message    = "C'est votre tour !";
    m_subMessage = "Prenez 1, 2 ou 3 allumettes.";
}

// ── Layout des allumettes (le plateau) 
void Game::initMatches() {
    m_matches.clear();
    m_fallingMatches.clear();
    m_matchesLeft = m_totalMatches;

    for (int i = 0; i < m_totalMatches; ++i) {
        Match m;
        m.sprite.setTexture(m_matchTex);
        // Center origin : le point au milieu, bg
        sf::FloatRect lb = m.sprite.getLocalBounds();
        m.sprite.setOrigin(lb.width / 2.f, lb.height / 2.f);

        // Scale au format voulu (tkt ça va pop)
        float scaleX = 28.f / lb.width;
        float scaleY = 100.f / lb.height;
        m.sprite.setScale(scaleX, scaleY);

        int col = i % MATCHES_PER_ROW;
        int row = i / MATCHES_PER_ROW;
        float x = AREA_LEFT + col * MATCH_GAP_X + 30.f;
        float y = AREA_TOP  + row * MATCH_GAP_Y + 50.f;
        m.sprite.setPosition(x, y);
        m.state = MatchState::IDLE;
        m.alpha = 255.f;
        m_matches.push_back(m);
    }
}

// ── Reset (remise à zéro, go again) 
void Game::resetGame() {
    m_phase      = GamePhase::PLAYER_TURN;
    m_message    = "C'est votre tour !";
    m_subMessage = "Prenez 1, 2 ou 3 allumettes.";
    m_msgAlpha   = 0.f;
    m_aiTimer    = 0.f;
    initMatches();
    for (auto& b : m_buttons) b->setEnabled(true);
}

// ── Action du joueur (toi tu moves) 
void Game::playerTake(int n) {
    if (m_phase != GamePhase::PLAYER_TURN) return;
    if (n > m_matchesLeft) return;

    takeMatches(n, false);
    m_message    = "Vous avez pris " + std::to_string(n) + " allumette(s).";
    m_subMessage = "L'IA réfléchit...";

    for (auto& b : m_buttons) b->setEnabled(false);

    if (m_matchesLeft == 0) {
        // T’as pris la dernière -> tu gagne
        m_message    = "Vous avez gagne !";
        m_subMessage = "L'IA ne peut plus jouer.";
        m_phase      = GamePhase::GAME_OVER;
        return;
    }

    m_phase    = GamePhase::AI_THINKING;
    m_aiTimer  = 0.f;
    m_aiTaking = m_ai.getBestMove(m_matchesLeft);
}

// ── AI turn 
void Game::aiTurn() {
    takeMatches(m_aiTaking, true);
    m_message    = "L'IA prend " + std::to_string(m_aiTaking) + " allumette(s).";

    if (m_matchesLeft == 0) {
        m_message    = "L'IA a gagnee !";
        m_subMessage = "Vous ne pouvez plus jouer.";
        m_phase      = GamePhase::GAME_OVER;
        return;
    }

    m_subMessage = "C'est votre tour !";
    m_phase      = GamePhase::ANIMATING;
}

//  Take n matches (trigger animation) 
void Game::takeMatches(int n, bool /*byAI*/) {
    int taken = 0;
    for (int i = (int)m_matches.size() - 1; i >= 0 && taken < n; --i) {
        if (m_matches[i].state == MatchState::IDLE) {
            m_matches[i].startFalling();
            ++taken;
        }
    }
    m_matchesLeft -= n;
}

//  Main loop 
void Game::run() {
    sf::Clock clock;
    while (m_window.isOpen()) {
        float dt = clock.restart().asSeconds();
        processEvents();
        update(dt);
        render();
    }
}

void Game::processEvents() {
    sf::Event ev;
    while (m_window.pollEvent(ev)) {
        if (ev.type == sf::Event::Closed) m_window.close();

        for (auto& b : m_buttons) b->handleEvent(ev, m_window);

        if (m_phase == GamePhase::GAME_OVER)
            m_restartBtn->handleEvent(ev, m_window);
    }
}

void Game::update(float dt) {
    // Update des animations des allumettes (go go)
    bool anyFalling = false;
    for (auto& m : m_matches) {
        m.update(dt);
        if (m.state == MatchState::FALLING) anyFalling = true;
    }

    // On enlève les allumettes OUT de la liste active
    m_matches.erase(std::remove_if(m_matches.begin(), m_matches.end(),
        [](const Match& m) { return m.state == MatchState::GONE; }), m_matches.end());

    // Button hover animation
    for (auto& b : m_buttons) b->update(dt);
    m_restartBtn->update(dt);

    // Background particles (flammes en fond, vibes)
    if (std::rand() % 3 == 0) spawnParticle();
    updateParticles(dt);

    // Message fade in
    if (m_msgAlpha < 255.f) m_msgAlpha = std::min(255.f, m_msgAlpha + 400.f * dt);

    // Phase transitions
    switch (m_phase) {
    case GamePhase::AI_THINKING:
        m_aiTimer += dt;
        if (m_aiTimer >= m_aiDelay) {
            aiTurn();
        }
        break;

    case GamePhase::ANIMATING:
        if (!anyFalling) {
            // Fin des animations → tour du joueur (toi)
            m_phase = GamePhase::PLAYER_TURN;
            for (auto& b : m_buttons) {
                int take = (&b - &m_buttons[0]) + 1;
                b->setEnabled(take <= m_matchesLeft);
            }
            m_msgAlpha = 0.f;
        }
        break;

    default: break;
    }
}

//  Background flame particles 
void Game::spawnParticle() {
    Particle p;
    p.pos  = { (float)(std::rand() % WIN_W), (float)WIN_H + 10.f };
    p.vel  = { (float)(std::rand() % 60 - 30), -(float)(std::rand() % 80 + 40) };
    p.maxLife = p.life = 0.8f + (std::rand() % 100) / 200.f;
    p.size = 3.f + (std::rand() % 6);
    p.color = sf::Color(255, std::rand() % 100 + 80, 0, 180);
    m_particles.push_back(p);
}

void Game::updateParticles(float dt) {
    for (auto& p : m_particles) {
        p.life -= dt;
        p.pos  += p.vel * dt;
        p.vel.y -= 20.f * dt;
        float t = p.life / p.maxLife;
        p.color.a = static_cast<sf::Uint8>(t * 120);
        p.color.g = static_cast<sf::Uint8>(t * 160);
    }
    m_particles.erase(std::remove_if(m_particles.begin(), m_particles.end(),
        [](const Particle& p) { return p.life <= 0; }), m_particles.end());
}

//  Render 
void Game::render() {
    m_window.clear(sf::Color(18, 10, 5));
    drawBackground();

    // Dessin des allumettes restantes (encore là, respect)
    for (auto& m : m_matches)
        m_window.draw(m.sprite);

    // Buttons
    if (m_phase != GamePhase::GAME_OVER) {
        for (auto& b : m_buttons) b->draw(m_window);
    }

    drawHUD();
    drawMessage();

    if (m_phase == GamePhase::GAME_OVER)
        m_restartBtn->draw(m_window);

    m_window.display();
}

void Game::drawBackground() {
    // Dark wood-table gradient via rectangles
    for (int i = 0; i < WIN_H; i += 4) {
        sf::RectangleShape line(sf::Vector2f(WIN_W, 4));
        line.setPosition(0, i);
        float t = (float)i / WIN_H;
        sf::Uint8 r = static_cast<sf::Uint8>(18 + t * 20);
        sf::Uint8 g = static_cast<sf::Uint8>(10 + t * 8);
        sf::Uint8 b = static_cast<sf::Uint8>(5 + t * 5);
        line.setFillColor(sf::Color(r, g, b));
        m_window.draw(line);
    }

    // Flame particles
    for (auto& p : m_particles) {
        sf::CircleShape c(p.size);
        c.setFillColor(p.color);
        c.setPosition(p.pos);
        m_window.draw(c);
    }

    // Title bar
    sf::RectangleShape bar(sf::Vector2f(WIN_W, 56.f));
    bar.setFillColor(sf::Color(35, 18, 5, 220));
    bar.setOutlineThickness(1.f);
    bar.setOutlineColor(sf::Color(180, 120, 30, 150));
    m_window.draw(bar);

    // Title text
    sf::Text title("JEU DE NIM", m_font, 22);
    title.setFillColor(sf::Color(220, 170, 60));
    sf::FloatRect tb = title.getLocalBounds();
    title.setOrigin(tb.left + tb.width / 2.f, tb.top + tb.height / 2.f);
    title.setPosition(WIN_W / 2.f, 28.f);
    m_window.draw(title);

    // Counter area background
    sf::RectangleShape counterBg(sf::Vector2f(200.f, 50.f));
    counterBg.setPosition(WIN_W - 215.f, 8.f);
    counterBg.setFillColor(sf::Color(50, 28, 8, 200));
    counterBg.setOutlineThickness(1.f);
    counterBg.setOutlineColor(sf::Color(180, 120, 30));
    m_window.draw(counterBg);
}

void Game::drawHUD() {
    // Compteur d’allumettes (le HUD)
    std::string cnt = "Allumettes : " + std::to_string(m_matchesLeft);
    sf::Text countText(cnt, m_font, 18);
    countText.setFillColor(sf::Color(255, 210, 100));
    countText.setPosition(WIN_W - 210.f, 16.f);
    m_window.draw(countText);

    // Barre de réflexion de l’IA 
    if (m_phase == GamePhase::AI_THINKING) {
        float pct = m_aiTimer / m_aiDelay;
        sf::RectangleShape barBg(sf::Vector2f(200.f, 8.f));
        barBg.setPosition(WIN_W / 2.f - 100.f, WIN_H - 130.f);
        barBg.setFillColor(sf::Color(40, 40, 40));
        m_window.draw(barBg);

        sf::RectangleShape barFill(sf::Vector2f(200.f * pct, 8.f));
        barFill.setPosition(WIN_W / 2.f - 100.f, WIN_H - 130.f);
        barFill.setFillColor(sf::Color(255, 140, 0));
        m_window.draw(barFill);
    }
}

void Game::drawMessage() {
    // Message principal
    sf::Text msg(m_message, m_font, 24);
    msg.setFillColor(sf::Color(255, 220, 140, static_cast<sf::Uint8>(m_msgAlpha)));
    sf::FloatRect mb = msg.getLocalBounds();
    msg.setOrigin(mb.left + mb.width / 2.f, mb.top + mb.height / 2.f);

    float msgY = (m_phase == GamePhase::GAME_OVER) ? WIN_H / 2.f - 20.f : WIN_H - 155.f;
    msg.setPosition(WIN_W / 2.f, msgY);
    m_window.draw(msg);

    // Message secondaire (le side quest)
    sf::Text sub(m_subMessage, m_font, 16);
    sub.setFillColor(sf::Color(180, 150, 100, static_cast<sf::Uint8>(m_msgAlpha * 0.8f)));
    sf::FloatRect sb = sub.getLocalBounds();
    sub.setOrigin(sb.left + sb.width / 2.f, sb.top + sb.height / 2.f);
    sub.setPosition(WIN_W / 2.f, msgY + 32.f);
    m_window.draw(sub);

    // Game over overlay
    if (m_phase == GamePhase::GAME_OVER) {
        sf::RectangleShape overlay(sf::Vector2f(WIN_W, WIN_H));
        overlay.setFillColor(sf::Color(0, 0, 0, 140));
        m_window.draw(overlay);

        sf::Text over(m_message, m_font, 36);
        bool won = m_message.find("gagné") != std::string::npos && m_message.find("IA") == std::string::npos;
        over.setFillColor(won ? sf::Color(100, 255, 120) : sf::Color(255, 80, 60));
        sf::FloatRect ob = over.getLocalBounds();
        over.setOrigin(ob.left + ob.width / 2.f, ob.top + ob.height / 2.f);
        over.setPosition(WIN_W / 2.f, WIN_H / 2.f - 20.f);
        m_window.draw(over);

        sf::Text sub2(m_subMessage, m_font, 20);
        sub2.setFillColor(sf::Color(200, 180, 140));
        sf::FloatRect s2b = sub2.getLocalBounds();
        sub2.setOrigin(s2b.left + s2b.width / 2.f, s2b.top + s2b.height / 2.f);
        sub2.setPosition(WIN_W / 2.f, WIN_H / 2.f + 30.f);
        m_window.draw(sub2);
    }
}
