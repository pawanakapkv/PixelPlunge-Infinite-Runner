#pragma once 
#include "UIComponent.h"
#include "SFML/Graphics.hpp"
#include <string>

class Slider:public UIComponent{
    public:
        Slider(float x, float y, float width,std::string labelText);
        void draw(sf::RenderWindow& window);
        void handleEvent(const sf::Event& event, float mX,float mY);
        void setPosition(float x, float y) override;
        float getValue();
    private:
        sf::RectangleShape m_track;
        sf::RectangleShape m_knob;
        sf::Font m_font;
        sf::Text m_text;

        float m_value;
        bool m_isDragging;
};
