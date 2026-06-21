#ifndef BUTTON_H
#define BUTTON_H

#include "UIComponent.h"
#include <string>
#include <SFML/Graphics.hpp>
#include <functional>
class Button : public UIComponent {
    private:
        sf::RectangleShape m_shape;
        sf::Font m_font; // This MUST be above m_text
        sf::Text m_text;

        sf::Color m_idleColor;
        sf::Color m_activeColor;
        sf::Color m_HoverColor;
        std::function<void()> m_onClick;

        
    public:
        Button(float x, float y, float width, float height, std::string text);
        void setText(std::string text);
        void draw(sf::RenderWindow& window);
        void handleEvent(const sf::Event& event, float mouseX, float mouseY);
        void setPosition(float x, float y) override;
        void setOnClick(std::function<void()> callback);
        void setColors(sf::Color idle, sf::Color hover, sf::Color active);
        void setTextColor(sf::Color color);

    
};

#endif