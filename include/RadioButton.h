#pragma once
#include "UIComponent.h"
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>

class RadioButton : public UIComponent{

    public:
        RadioButton(float x, float y, float itemSpacing,std::vector<std::string> options);
        int getSelectedIndex();
        std::string getSelectedOption();
        void handleEvent(const sf::Event& event, float mX,float mY);
        void draw(sf::RenderWindow& window);

    private:
        std::vector<std::string> m_options;
        float m_itemSpacing;
        int m_selectedIndex;
        float m_radius;

        sf::Font m_font;
        sf::Color m_idleColor;
        sf::Color m_activeColor;

};
