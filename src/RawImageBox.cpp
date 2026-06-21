#include "RawImageBox.h"
#include <iostream>

RawImageBox::RawImageBox(float x,float y,float width,float height,std::string imagePath):UIComponent(x,y,width,height){
m_hasImage=false;
if(m_texture.loadFromFile(imagePath)){
    m_hasImage=true;

    // 1. Tell the GPU we are drawing a 4-sided shape (A Quad)
    m_vertices.setPrimitiveType(sf::Quads);
    m_vertices.resize(4);

    float imgWidth = m_texture.getSize().x;
    float imgHeight = m_texture.getSize().y;
    // 2. Build Corner 1: Top-Left
    m_vertices[0].position = sf::Vector2f(m_x, m_y); // Monitor Position
    m_vertices[0].texCoords = sf::Vector2f(0, 0);    // Image Pixel (0,0)

    // 3. Build Corner 2: Top-Right
        m_vertices[1].position = sf::Vector2f(m_x + m_width, m_y);
        m_vertices[1].texCoords = sf::Vector2f(imgWidth, 0);

        // 4. Build Corner 3: Bottom-Right
        m_vertices[2].position = sf::Vector2f(m_x + m_width, m_y + m_height);
        m_vertices[2].texCoords = sf::Vector2f(imgWidth, imgHeight);

        // 5. Build Corner 4: Bottom-Left
        m_vertices[3].position = sf::Vector2f(m_x, m_y + m_height);
        m_vertices[3].texCoords = sf::Vector2f(0, imgHeight);
        
    } else {
        std::cout << "Engine Error: Could not load image!" << std::endl;
    }
}
void RawImageBox::handleEvent(const sf::Event& event, float mX, float mY){
    
}
void RawImageBox::draw(sf::RenderWindow &window){
    if(m_hasImage){
        window.draw(m_vertices,&m_texture);
    }
}

void RawImageBox::setPosition(float x, float y) {
    float deltaX = x - m_x;
    float deltaY = y - m_y;
    UIComponent::setPosition(x, y);
    if (m_hasImage) {
        for (int i = 0; i < 4; i++) {
            m_vertices[i].position.x += deltaX;
            m_vertices[i].position.y += deltaY;
        }
    }
}
