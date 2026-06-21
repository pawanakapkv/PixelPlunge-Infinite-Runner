#pragma once
#include "UIComponent.h"
#include <vector>
class VBox: public UIComponent{
    public:
        VBox(float x, float y, float spacing);
        void addUIComponent(UIComponent  *component);
        void draw(sf::RenderWindow& window);
        void handleEvent(const sf::Event &event, float mX,float mY);
        void setPosition(float x, float y) override;
    private:
        std::vector<UIComponent*> m_children;
        float m_spacing;
        float m_currentY;
};