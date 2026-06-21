#include "ProgressBar.h"
#include <algorithm>


ProgressBar::ProgressBar(float x, float y, float width, float height):UIComponent(x,y,width,height),progress(0){
    m_background.setPosition(m_x, m_y);
    m_background.setSize(sf::Vector2f(m_width, m_height));
    m_background.setFillColor(sf::Color(40, 40, 40));
    m_background.setOutlineThickness(2);
    m_background.setOutlineColor(sf::Color::White);

    // 2. The inner green fill (starts at 100% full)
    m_foreground.setPosition(m_x, m_y);
    m_foreground.setSize(sf::Vector2f(m_width, m_height));
    m_foreground.setFillColor(sf::Color(50, 205, 50));
}
void ProgressBar::handleEvent(const sf::Event& event, float mX, float mY) {
    // Read-only component! We do absolutely nothing when the mouse clicks here.
}

void ProgressBar::draw(sf::RenderWindow& window) {
    window.draw(m_background);
    window.draw(m_foreground);
}

void ProgressBar::setPosition(float x, float y) {
    float deltaX = x - m_x;
    float deltaY = y - m_y;
    UIComponent::setPosition(x, y);
    m_background.setPosition(m_background.getPosition().x + deltaX, m_background.getPosition().y + deltaY);
    m_foreground.setPosition(m_foreground.getPosition().x + deltaX, m_foreground.getPosition().y + deltaY);
}

void ProgressBar::setProgress(float progress) {
    // Clamp the value so the bar never breaks if the game sends negative health
    progress = std::max(0.0f, std::min(progress, 1.0f));

    // The core math: total width multiplied by the percentage
    float newWidth = m_width * progress;
    
    // Update the physical green rectangle
    m_foreground.setSize(sf::Vector2f(newWidth, m_height));
}

