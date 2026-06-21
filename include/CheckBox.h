#pragma once
#include "UIComponent.h"
#include <SFML/Graphics.hpp>

class CheckBox:public UIComponent{
public:
    CheckBox(float x,float y,float size,std::string labelText);
    void draw(sf::RenderWindow& window);
    void handleEvent(const sf::Event& event,float mX,float mY);
    void setPosition(float x, float y) override;
    bool isChecked();
private:
    sf::RectangleShape m_outerBox;
    sf::RectangleShape m_innerBox;
    sf::Font m_font;
    sf::Text m_text;
    bool m_isChecked;
};