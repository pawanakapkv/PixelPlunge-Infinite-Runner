#pragma once
#include "UIComponent.h"
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
class Dropdown:public UIComponent{
    public:
            Dropdown(float x, float y, float width,float height, std::string defaultText,std::vector<std::string> options);
            void draw(sf::RenderWindow& window);
            void handleEvent(const sf::Event& event,float mX,float mY);
            std::string getSelectedOption();
    private:
            sf::RectangleShape m_rect;
            sf::Font m_font;
            sf::Text m_text;
            std::vector<std::string> m_options;
            int m_selectedIndex;
            bool m_isOpen;

            sf::Color m_idleColor;
            sf::Color m_hoverColor;
};
