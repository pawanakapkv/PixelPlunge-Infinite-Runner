#include "TextInput.h"
#include <iostream>

TextInput::TextInput(float x,float y,float width,float height):UIComponent(x,y,width,height){
    m_box.setPosition(x,y);
    m_box.setSize(sf::Vector2f(width,height));
    m_box.setFillColor(sf::Color::White);
    m_box.setOutlineColor(sf::Color::Black);
    m_box.setOutlineThickness(2);

    if (!m_font.loadFromFile("C:/Windows/Fonts/arial.ttf")) {
        std::cout << "Warning: Could not load the Arial font!" << std::endl;
    }
    m_text.setFont(m_font);
    m_text.setCharacterSize(20);
    m_text.setFillColor(sf::Color::Black);
    m_text.setPosition(m_x + 10, m_y + 5);
    m_isSelected = false;
    
}
void TextInput::draw(sf::RenderWindow & window){
    window.draw(m_box);
    window.draw(m_text);
}
void TextInput::handleEvent(const sf::Event& event,float mX,float mY){
    if(event.type==sf::Event::MouseButtonPressed){
        if(event.mouseButton.button==sf::Mouse::Left){
            m_isSelected=isPointInside(mX,mY);
            if (m_isSelected) {
                m_box.setOutlineColor(sf::Color::Blue);
            } else {
                m_box.setOutlineColor(sf::Color(100, 100, 100));
            }
        }
    }
    if(m_isSelected&&event.type==sf::Event::TextEntered){
        if (event.text.unicode == 8) {
            if (!m_inputString.empty()) m_inputString.pop_back();
        } else {
            m_inputString += (char)event.text.unicode;
        }
        m_text.setString(m_inputString);
    }
 

}
std::string TextInput::getText(){
    return m_inputString;
}