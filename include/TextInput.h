#pragma once
#include "UIComponent.h"
#include <SFML/Graphics.hpp>
#include <string>

class TextInput:public UIComponent{
    public:
        TextInput(float x,float y,float width,float height);
        void draw(sf::RenderWindow& window);
        void handleEvent(const sf::Event& event, float mX, float My);

        std::string getText();
    private:
        sf::RectangleShape m_box;
        sf::Font m_font;
        sf::Text m_text;

        std::string m_inputString;
        bool m_isSelected;

};