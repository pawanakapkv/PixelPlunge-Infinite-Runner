#include "HBox.h"

HBox::HBox(float x, float y, float spacing) : UIComponent(x, y, 0, 0) {

    m_spacing=spacing;
    m_currentX=x;
}
void HBox::addUIComponent(UIComponent* component){
    component->setPosition(m_currentX,m_y);
    m_currentX+=component->getWidth()+m_spacing;

    if (component->getHeight() > m_height) {
        m_height = component->getHeight();
    }
    m_width = m_currentX - m_x;

    m_children.push_back(component);
}

void HBox::handleEvent(const sf::Event& event,float mX,float mY){
    for(auto* child:m_children){
        child->handleEvent(event,mX,mY);
    }
}
void HBox::draw(sf::RenderWindow& window){
    for(auto* child:m_children){
        child->draw(window);
    }
}
void HBox::setPosition(float x, float y) {
    float deltaX = x - m_x;
    float deltaY = y - m_y;

    UIComponent::setPosition(x, y);

    // Update the HBox's horizontal bookmark!
    m_currentX += deltaX;

    for (auto* child : m_children) {
        child->setPosition(child->getX() + deltaX, child->getY() + deltaY);
    }
}
