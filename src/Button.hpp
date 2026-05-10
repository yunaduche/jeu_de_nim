#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <functional>

class Button {
public:
    Button(const std::string& label, sf::Vector2f position, sf::Vector2f size,
           const sf::Font& font, std::function<void()> callback);

    void draw(sf::RenderWindow& window);
    void handleEvent(const sf::Event& event, const sf::RenderWindow& window);
    void setEnabled(bool enabled);
    bool isEnabled() const { return m_enabled; }

    // hoover animation 
    void update(float dt);

private:
    sf::RectangleShape m_rect;
    sf::Text m_text;
    std::function<void()> m_callback;
    bool m_enabled = true;
    bool m_hovered = false;
    float m_hoverAnim = 0.f; // 0..1 (progress du glow)

    sf::Color m_colorNormal    = sf::Color(60, 40, 20);
    sf::Color m_colorHover     = sf::Color(180, 100, 20);
    sf::Color m_colorDisabled  = sf::Color(80, 80, 80);
    sf::Color m_colorText      = sf::Color(255, 220, 140);
    sf::Color m_colorBorder    = sf::Color(220, 160, 60);
};
