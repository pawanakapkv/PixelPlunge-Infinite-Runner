#include "Slider.h"
#include <iostream>

Slider::Slider(float x, float y, float width, std::string labelText)
    : UIComponent(x, y, width, 45), m_value(0.5f), m_isDragging(false) // Starts at 50% (0.5)
{
    if (!m_font.loadFromFile("C:/Windows/Fonts/arial.ttf")) {
        std::cout << "Warning: Could not load font!" << std::endl;
    }
    m_text.setFont(m_font);
    m_text.setString(labelText + ": 50%");
    m_text.setCharacterSize(14);
    m_text.setFillColor(sf::Color::White);
    m_text.setPosition(m_x, m_y); // Position text at the top of the component

    m_track.setSize(sf::Vector2f(width, 5));
    m_track.setPosition(m_x, m_y + 25); 
    m_track.setFillColor(sf::Color(150, 150, 150));

    m_knob.setSize(sf::Vector2f(15, 24));
    m_knob.setFillColor(sf::Color::White);
    
    float initialKnobX = m_x + (m_value * m_width) - (15 / 2.0f);
    m_knob.setPosition(initialKnobX, m_y + 15);
}

void Slider::handleEvent(const sf::Event& event, float mX, float mY) {
    

float knobX = m_knob.getPosition().x;
float knobY = m_knob.getPosition().y;
float knobWidth = m_knob.getSize().x;
float knobHeight = m_knob.getSize().y;

bool mouseOverKnob = (mX >= knobX && mX <= knobX + knobWidth && 
                      mY >= knobY && mY <= knobY + knobHeight);

    if (event.type == sf::Event::MouseButtonPressed) {
        if (event.mouseButton.button == sf::Mouse::Left && mouseOverKnob) {
            m_isDragging = true;
            m_knob.setFillColor(sf::Color(200, 200, 200)); // Turn grey when grabbed
        }
    }

    // Release Click: Stop Dragging
    if (event.type == sf::Event::MouseButtonReleased) {
        if (event.mouseButton.button == sf::Mouse::Left) {
            m_isDragging = false;
            m_knob.setFillColor(sf::Color::White);
        }
    }

    // Active Dragging Logic
    if (m_isDragging == true) {
        // Find where the mouse is relative to the start of the track
        float newKnobX = mX;

        // Constraint: Don't let the knob fly off the left or right edges of the track
        if (newKnobX < m_x) {
            newKnobX = m_x;
        }
        if (newKnobX > m_x + m_width) {
            newKnobX = m_x + m_width;
        }

        // Update physical position of the knob
        m_knob.setPosition(newKnobX - (m_knob.getSize().x / 2.0f), m_knob.getPosition().y);

        // Mathematical Magic: Calculate percentage (0.0 to 1.0)
        m_value = (newKnobX - m_x) / m_width;

        // Dynamic Label Update (Shows the live percentage value!)
        int displayPercent = (int)(m_value * 100);
        m_text.setString(m_text.getString().substring(0, m_text.getString().find(':') + 2) + std::to_string(displayPercent) + "%");
    }
}

void Slider::draw(sf::RenderWindow& window) {
    window.draw(m_track);
    window.draw(m_knob);
    window.draw(m_text);
}

void Slider::setPosition(float x, float y) {
    float deltaX = x - m_x;
    float deltaY = y - m_y;
    UIComponent::setPosition(x, y);
    m_track.setPosition(m_track.getPosition().x + deltaX, m_track.getPosition().y + deltaY);
    m_knob.setPosition(m_knob.getPosition().x + deltaX, m_knob.getPosition().y + deltaY);
    m_text.setPosition(m_text.getPosition().x + deltaX, m_text.getPosition().y + deltaY);
}

float Slider::getValue() {
    return m_value;
}