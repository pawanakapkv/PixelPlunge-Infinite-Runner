#include "Dropdown.h"
#include "UIComponent.h"
#include <iostream>
Dropdown::Dropdown(float x,float y, float width,float height,std::string defaultText,std::vector<std::string> options):UIComponent(x,y,width,height){
        
        m_idleColor = sf::Color(70, 70, 70);
        m_hoverColor = sf::Color(100, 100, 100);

        m_rect.setPosition(x,y);
        m_rect.setSize(sf::Vector2f(width,height));
        m_rect.setFillColor(m_idleColor);
        m_rect.setOutlineThickness(1);
        m_rect.setOutlineColor(sf::Color::White);

        if(!m_font.loadFromFile("C:/Windows/Fonts/arial.ttf")){
            std::cout <<"Warning: Could not load font!"<<std::endl;
        }
        
        m_text.setFont(m_font);
        m_text.setString(defaultText);
        m_text.setCharacterSize(18);
        m_text.setFillColor(sf::Color::White);
        m_text.setPosition(m_x + 10, m_y + 10);
}
void Dropdown::handleEvent(const sf::Event& event,float mX,float mY){
    if(event.type==sf::Event::MouseButtonPressed && event.mouseButton.button==sf::Mouse::Left){
        if(m_isOpen){
            for (size_t i = 0; i < m_options.size(); i++) {
                float optionY=m_y+m_height+(i*m_height);
                if(mX>=m_x && mX<=m_x+m_width && mY>=optionY && mY<=optionY+m_height){
                    m_selectedIndex=i;
                    m_text.setString(m_options[i]);
                    m_isOpen=false;
                    break;
                }
            }
            m_isOpen=false;
        }else{
            if(m_isHovered){
                m_isOpen=true;
            }
        }
    }
}
void Dropdown::draw(sf::RenderWindow& window){
    //carefully examine the z-index;
    window.draw(m_rect);
    window.draw(m_text);
    if(m_isOpen){
        for(size_t i=0;i<m_options.size();i++){
            float optionY = m_y+(i+1)*m_height;
            sf::RectangleShape optionRect;
            optionRect.setSize(sf::Vector2f(m_width,m_height));
            optionRect.setPosition(m_x,optionY);
            float mX = (float)sf::Mouse::getPosition(window).x;
            float mY = (float)sf::Mouse::getPosition(window).y;
            if (mX >= m_x && mX <= m_x + m_width && mY >= optionY && mY <= optionY + m_height) {
                optionRect.setFillColor(m_hoverColor);
            } else {
                optionRect.setFillColor(m_idleColor);
            }

            sf::Text optionText;
            optionText.setFont(m_font);
            optionText.setString(m_options[i]);
            optionText.setCharacterSize(16);
            optionText.setFillColor(sf::Color::White);
            optionText.setPosition(m_x + 10, optionY + 10);

            window.draw(optionRect);
            window.draw(optionText);
        }
    }
}
std::string Dropdown::getSelectedOption(){
    return m_options[m_selectedIndex];
}