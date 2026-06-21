#pragma once
#include "UIComponent.h"
#include <SFML/Graphics.hpp>
#include <string>

class RawImageBox:public UIComponent{
public:
    RawImageBox(float x,float y,float width,float height, std::string imagePath);

    void draw(sf::RenderWindow& window);
    void handleEvent(const sf:: Event &event,float mX, float mY);
    void setPosition(float x, float y) override;
private:
    sf::Texture m_texture;
    sf::VertexArray m_vertices;

    bool m_hasImage;
};