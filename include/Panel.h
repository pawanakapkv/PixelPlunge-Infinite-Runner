#pragma once
#include "UIComponent.h"
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>

class Panel : public UIComponent {
public:
    Panel(float x, float y, float width, float height, std::string title);
    void addUIComponent(UIComponent* component);
    void handleEvent(const sf::Event& event, float mX, float mY) override;
    void draw(sf::RenderWindow& window) override;

private:
    sf::RectangleShape m_background;
    sf::RectangleShape m_titleBar;
    sf::Font m_font;
    sf::Text m_titleText;
    
    std::vector<UIComponent*> m_children;
    bool m_isDragging;
    float m_dragOffsetX;
    float m_dragOffsetY;
};
