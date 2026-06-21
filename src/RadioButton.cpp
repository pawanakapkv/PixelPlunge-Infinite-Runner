#include "RadioButton.h"
#include <iostream>

RadioButton::RadioButton(float x, float y, float itemSpacing, std::vector<std::string> options)
    : UIComponent(x, y, 200, options.size() * itemSpacing), // Total height is calculated automatically!
      m_options(options), 
      m_itemSpacing(itemSpacing), 
      m_selectedIndex(0), // Default to the first option being selected
      m_radius(10.0f) 
{
    m_idleColor = sf::Color(70, 70, 70);
    m_activeColor = sf::Color(0, 255, 170); // Neon Cyan for the selected dot

    if (!m_font.loadFromFile("C:/Windows/Fonts/arial.ttf")) {
        std::cout << "Warning: Could not load font!" << std::endl;
    }
}

void RadioButton::handleEvent(const sf::Event& event, float mX, float mY) {
    if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
        
        // Loop through every option to see which specific one was clicked
        for (size_t i = 0; i < m_options.size(); i++) {
            
            // Calculate the specific Y position of THIS option
            float optionY = m_y + (i * m_itemSpacing);
            
            // Create a clickable bounding box for this specific row (the circle + the text)
            if (mX >= m_x && mX <= m_x + 150 && mY >= optionY && mY <= optionY + (m_radius * 2)) {
                // Mutual Exclusivity: We just update the index, and the draw loop handles the rest!
                m_selectedIndex = i; 
                return; // Stop searching once we find the click
            }
        }
    }
}

void RadioButton::draw(sf::RenderWindow& window) {
    for (size_t i = 0; i < m_options.size(); i++) {
        
        float optionY = m_y + (i * m_itemSpacing);

        // 1. Draw the outer circle ring
        sf::CircleShape outerCircle(m_radius);
        outerCircle.setPosition(m_x, optionY);
        outerCircle.setFillColor(sf::Color::Transparent);
        outerCircle.setOutlineThickness(2);
        outerCircle.setOutlineColor(m_idleColor);

        // 2. Draw the inner dot ONLY if this option is the currently selected one
        if ((int)i == m_selectedIndex) {
            outerCircle.setOutlineColor(m_activeColor); // Highlight the outer ring

            sf::CircleShape innerDot(m_radius * 0.5f); // Half the size
            innerDot.setPosition(m_x + (m_radius * 0.5f), optionY + (m_radius * 0.5f));
            innerDot.setFillColor(m_activeColor);
            window.draw(innerDot);
        }

        // 3. Draw the text label next to the circle
        sf::Text labelText;
        labelText.setFont(m_font);
        labelText.setString(m_options[i]);
        labelText.setCharacterSize(16);
        labelText.setFillColor(sf::Color::White);
        labelText.setPosition(m_x + (m_radius * 3), optionY);

        window.draw(outerCircle);
        window.draw(labelText);
    }
}

std::string RadioButton::getSelectedOption() {
    return m_options[m_selectedIndex];
}

int RadioButton::getSelectedIndex() {
    return m_selectedIndex;
}