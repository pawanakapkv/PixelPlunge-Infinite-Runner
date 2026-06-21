#pragma once
#include "UIComponent.h"
#include <SFML/Graphics.hpp>

class ProgressBar : public UIComponent{
    private:
        sf::RectangleShape m_background;
        sf::RectangleShape m_foreground;
        float progress;
    public:
        ProgressBar(float x, float y, float width, float height);
        void draw(sf::RenderWindow& window);
        void handleEvent(const sf::Event& event,float mX,float mY);
        void setPosition(float x, float y) override;
        void setProgress(float progress);
};