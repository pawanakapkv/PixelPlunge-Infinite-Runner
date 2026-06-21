#include "ScrollView.h"
#include <iostream>

ScrollView::ScrollView(float x, float y, float width, float height)
    : UIComponent(x, y, width, height), m_currentY(y), m_scrollOffsetY(0.0f)
{
    m_background.setPosition(m_x, m_y);
    m_background.setSize(sf::Vector2f(m_width, m_height));
    m_background.setFillColor(sf::Color(30, 30, 35));
    m_background.setOutlineThickness(2);
    m_background.setOutlineColor(sf::Color(100, 100, 100));
}

void ScrollView::addUIComponent(UIComponent* component) {
    // Stack them exactly like a VBox
    component->setPosition(m_x + 10, m_currentY + 10); 
    m_currentY += component->getHeight() + 10;
    m_children.push_back(component);
}

void ScrollView::handleEvent(const sf::Event& event, float mX, float mY) {
    // 1. Listen for the Mouse Wheel!
    if (event.type == sf::Event::MouseWheelScrolled) {
        // Only scroll if the mouse is hovering over our specific ScrollView box
        if (isPointInside(mX, mY)) {
            // event.mouseWheelScroll.delta is usually 1 (up) or -1 (down)
            // Multiply by 20 so it scrolls 20 pixels per click
            m_scrollOffsetY -= event.mouseWheelScroll.delta * 20.0f;
            
            // Prevent scrolling up past the top of the list!
            if (m_scrollOffsetY < 0.0f) m_scrollOffsetY = 0.0f;
        }
    }

    // 2. Pass events to children (Offsetting the mouse Y by our scroll amount so they click accurately!)
    for (auto* child : m_children) {
        child->handleEvent(event, mX, mY + m_scrollOffsetY);
    }
}

void ScrollView::draw(sf::RenderWindow& window) {
    // Draw the background box normally
    window.draw(m_background);

    // ==========================================
    // THE CAMERA MAGIC
    // ==========================================
    
    // 1. Save the game's default camera so we don't ruin the rest of the screen
    sf::View oldView = window.getView();

    // 2. Create our custom Camera Lens. 
    // We shift the 'Center' Y coordinate down based on our mouse wheel!
    sf::View scrollView(sf::FloatRect(m_x, m_y + m_scrollOffsetY, m_width, m_height));

    // 3. The Math: Convert our pixel coordinates to Percentages for SFML
    // Get the actual size of the OS window
    float winW = window.getSize().x;
    float winH = window.getSize().y;

    // Calculate the percentage ratios (0.0 to 1.0)
    float vpX = m_x / winW;
    float vpY = m_y / winH;
    float vpW = m_width / winW;
    float vpH = m_height / winH;

    // Tell the camera to ONLY render inside this percentage of the monitor
    scrollView.setViewport(sf::FloatRect(vpX, vpY, vpW, vpH));

    // 4. ACTIVATE THE CAMERA
    window.setView(scrollView);

    // 5. Draw all the children! 
    // Anything outside the vpW / vpH box is instantly deleted by the GPU (Clipping)
    for (auto* child : m_children) {
        child->draw(window);
    }

    // 6. Restore the original camera so the rest of your game draws normally
    window.setView(oldView);
}