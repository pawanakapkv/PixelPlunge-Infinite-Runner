#include "VBox.h"

VBox::VBox(float x, float y, float spacing)
    : UIComponent(x, y, 0, 0), m_spacing(spacing), m_currentY(y) 
{
    // The VBox itself starts with 0 width/height. 
    // It will grow as components are added!
}

void VBox::addUIComponent(UIComponent* component) {
    // 1. Move the component to the automatic coordinates!
    component->setPosition(m_x, m_currentY);

    // 2. Push the Y-tracker down by the height of the item, plus the spacing
    m_currentY += component->getHeight() + m_spacing;

    if (component->getWidth() > m_width) {
        m_width = component->getWidth();
    }
    m_height = m_currentY - m_y;

    // 3. Store the pointer in our array
    m_children.push_back(component);
}

void VBox::handleEvent(const sf::Event& event, float mX, float mY) {
    // Loop through all children and pass the mouse data down to them
    for (auto* child : m_children) {
        child->handleEvent(event, mX, mY);
    }
}
void VBox::setPosition(float x, float y) {
    // 1. Calculate how far we are moving
    float deltaX = x - m_x;
    float deltaY = y - m_y;

    // 2. Update our own internal coordinates
    UIComponent::setPosition(x, y);

    // 3. Update the VBox's bookmark so future items still stack correctly!
    m_currentY += deltaY;

    // 4. THE FIX: Loop through every child and push them by the Delta!
    for (auto* child : m_children) {
        child->setPosition(child->getX() + deltaX, child->getY() + deltaY);
    }
}
void VBox::draw(sf::RenderWindow& window) {
    // Loop through all children and tell them to draw themselves
    for (auto* child : m_children) {
        child->draw(window);
    }
}