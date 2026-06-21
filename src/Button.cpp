#include "Button.h"
#include <iostream>

Button::Button(float x, float y, float width, float height, std::string text)
    : UIComponent(x, y, width, height) 
{
    m_idleColor = sf::Color(200, 200, 200);
    m_HoverColor = sf::Color(255, 0, 0);
    m_activeColor = sf::Color(255, 255, 255);

    m_shape.setPosition(m_x, m_y);
    m_shape.setSize(sf::Vector2f(m_width, m_height));
    m_shape.setFillColor(m_idleColor);

    if (!m_font.loadFromFile("C:/Windows/Fonts/arial.ttf")) {
        std::cout << "Warning: Could not load the Arial font!" << std::endl;
    }

    m_text.setFont(m_font);
    m_text.setString(text);
    m_text.setCharacterSize(20);
    m_text.setFillColor(sf::Color(0, 0, 0));
    m_text.setPosition(m_x + 15, m_y + 10);
}

void Button::draw(sf::RenderWindow& window) {
    window.draw(m_shape);
    window.draw(m_text);
}

void Button::setPosition(float x, float y) {
    float deltaX = x - m_x;
    float deltaY = y - m_y;
    UIComponent::setPosition(x, y);
    m_shape.setPosition(m_shape.getPosition().x + deltaX, m_shape.getPosition().y + deltaY);
    m_text.setPosition(m_text.getPosition().x + deltaX, m_text.getPosition().y + deltaY);
}

void Button::setOnClick(std::function<void()> callback) {
    m_onClick = callback;
}
void Button::setText(std::string text) {
    m_text.setString(text);
}
void Button::setColors(sf::Color idle, sf::Color hover, sf::Color active) {
    m_idleColor = idle;
    m_HoverColor = hover;
    m_activeColor = active;
    // Instantly update the shape's current color
    m_shape.setFillColor(m_idleColor); 
}

void Button::setTextColor(sf::Color color) {
    m_text.setFillColor(color);
}

void Button::handleEvent(const sf::Event& event, float mX, float mY) {
    m_isHovered = isPointInside(mX, mY);
    
    // Classic SFML 2.6 Click Check
    if (event.type == sf::Event::MouseButtonPressed) {
        if (event.mouseButton.button == sf::Mouse::Left && m_isHovered) {
            m_shape.setFillColor(m_activeColor); 
            if (m_onClick) {
                m_onClick(); 
            }
        }
    } 
    else if (m_isHovered) {
        m_shape.setFillColor(m_HoverColor);
    } else {
        m_shape.setFillColor(m_idleColor);
    }
}