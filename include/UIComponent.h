#ifndef UI_COMPONENT_H
#define UI_COMPONENT_H


#include <SFML/Graphics.hpp>
class UIComponent{
    protected:
        float m_x,m_y;
        float m_width,m_height;
        bool m_isHovered;
        bool m_isActive;
    public:
        UIComponent(float x,float y, float width, float height){
            m_x = x;
            m_y = y;
            m_width = width;
            m_height = height;
            m_isHovered = false;
            m_isActive = false;
        }
        virtual ~UIComponent(){

        }
        
        virtual void draw(sf::RenderWindow & window)=0;
        virtual void handleEvent(const sf::Event &event,float mouseX,float mouseY)=0;
        virtual void setPosition(float x, float y){
            m_x = x;
            m_y = y;
        }
        void setSize(float width,float height){
            m_width = width;
            m_height = height;
        }
        float getHeight(){
            return m_height;
        }
        float getWidth(){
            return m_width;
        }
        // Add the word 'virtual' to the front!

// Make sure you also have getX() and getY() if you don't already!
float getX() const { return m_x; }
float getY() const { return m_y; }
        bool isPointInside(float x,float y){
            return x>=m_x && x<=m_x+m_width && y>=m_y && y<=m_y+m_height;
        }   
};

#endif