#pragma once
#include "UIComponent.h"
#include <SFML/Graphics.hpp>
#include <vector>
class ScrollView:public UIComponent{
    public:
        ScrollView(float x, float y,float height, float width);
        void addUIComponent(UIComponent* component);
        void draw(sf::RenderWindow &window);
        void handleEvent(const sf::Event& event, float mX,float mY);
    private:
    std::vector<UIComponent*> m_children;
    float m_currentY;      // For stacking items like a VBox
    float m_scrollOffsetY; // How far down the user has scrolled
    
    sf::RectangleShape m_background;


};