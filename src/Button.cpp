#include "Button.hpp"
#include <cmath>

Button::Button(const std::string& label, sf::Vector2f position, sf::Vector2f size,
               const sf::Font& font, std::function<void()> callback)
    : m_callback(callback)
{
    m_rect.setPosition(position);
    m_rect.setSize(size);
    m_rect.setFillColor(m_colorNormal);
    m_rect.setOutlineThickness(2.f);
    m_rect.setOutlineColor(m_colorBorder);

    m_text.setFont(font);
    m_text.setString(label);
    m_text.setCharacterSize(20);
    m_text.setFillColor(m_colorText);

    // Centrer le texte (sinon c’est pas clean)
    sf::FloatRect tb = m_text.getLocalBounds();
    m_text.setOrigin(tb.left + tb.width / 2.f, tb.top + tb.height / 2.f);
    m_text.setPosition(position.x + size.x / 2.f, position.y + size.y / 2.f);
}

void Button::setEnabled(bool enabled) {
    m_enabled = enabled;
    m_rect.setFillColor(enabled ? m_colorNormal : m_colorDisabled);
    m_text.setFillColor(enabled ? m_colorText : sf::Color(150, 150, 150));
}

void Button::update(float dt) {
    float target = (m_hovered && m_enabled) ? 1.f : 0.f;
    m_hoverAnim += (target - m_hoverAnim) * std::min(1.f, dt * 8.f);

    sf::Color col;
    col.r = static_cast<sf::Uint8>(m_colorNormal.r + (m_colorHover.r - m_colorNormal.r) * m_hoverAnim);
    col.g = static_cast<sf::Uint8>(m_colorNormal.g + (m_colorHover.g - m_colorNormal.g) * m_hoverAnim);
    col.b = static_cast<sf::Uint8>(m_colorNormal.b + (m_colorHover.b - m_colorNormal.b) * m_hoverAnim);
    col.a = 255;

    if (m_enabled) {
        m_rect.setFillColor(col);
        float scale = 1.f + 0.04f * m_hoverAnim;
        sf::Vector2f center = m_rect.getPosition() + m_rect.getSize() / 2.f;
        sf::Vector2f baseSize(m_rect.getSize().x / scale, m_rect.getSize().y / scale);
        // Mini scale avec l’outline (effet stylé)
        m_rect.setOutlineThickness(2.f + 2.f * m_hoverAnim);
    }
}

void Button::handleEvent(const sf::Event& event, const sf::RenderWindow& window) {
    if (!m_enabled) return;

    sf::Vector2i mousePos = sf::Mouse::getPosition(window);
    m_hovered = m_rect.getGlobalBounds().contains(static_cast<float>(mousePos.x),
                                                    static_cast<float>(mousePos.y));

    if (event.type == sf::Event::MouseButtonPressed &&
        event.mouseButton.button == sf::Mouse::Left && m_hovered) {
        m_callback();
    }
}

void Button::draw(sf::RenderWindow& window) {
    window.draw(m_rect);
    window.draw(m_text);
}
