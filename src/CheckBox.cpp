#include "CheckBox.h"
#include <iostream>
CheckBox::CheckBox(float x,float y,float size,std::string labelText)
:UIComponent(x,y,size,size){
    //configure outer box
    m_outerBox.setPosition(x,y);
    m_outerBox.setSize(sf::Vector2f(size,size));
    m_outerBox.setFillColor(sf::Color::White);
    m_outerBox.setOutlineThickness(2);
    m_outerBox.setOutlineColor(sf::Color::Black);   
    float offset=size*0.2f;
    //configure inner box
    m_innerBox.setPosition(x+offset,y+offset);
    m_innerBox.setSize(sf::Vector2f(size-2*offset,size-2*offset));
    m_innerBox.setFillColor(sf::Color::Black);

    if (!m_font.loadFromFile("C:/Windows/Fonts/arial.ttf")) {
        std::cout << "Warning: Could not load font!" << std::endl;
    }
    m_text.setFont(m_font);
    m_text.setString(labelText);
    m_text.setCharacterSize(18);
    m_text.setFillColor(sf::Color::White);
    m_text.setPosition(m_x + size + 15, m_y);
    m_isHovered=false;
    m_isChecked=false;
}
void CheckBox::handleEvent(const sf::Event& event,float mX,float mY){
    m_isHovered=isPointInside(mX,mY);
    if(event.type==sf::Event::MouseButtonPressed && event.mouseButton.button==sf::Mouse::Left && m_isHovered){
        m_isChecked=!m_isChecked;
    }
}
void CheckBox::draw(sf::RenderWindow& window){
    window.draw(m_outerBox);
    if(m_isChecked){
        window.draw(m_innerBox);
    }
    window.draw(m_text);
}
void CheckBox::setPosition(float x, float y) {
    float deltaX = x - m_x;
    float deltaY = y - m_y;
    UIComponent::setPosition(x, y);
    m_outerBox.setPosition(m_outerBox.getPosition().x + deltaX, m_outerBox.getPosition().y + deltaY);
    m_innerBox.setPosition(m_innerBox.getPosition().x + deltaX, m_innerBox.getPosition().y + deltaY);
    m_text.setPosition(m_text.getPosition().x + deltaX, m_text.getPosition().y + deltaY);
}
bool CheckBox::isChecked(){
    return m_isChecked;
}

    