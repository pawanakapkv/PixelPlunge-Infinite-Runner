#include "Panel.h"
#include <iostream>

Panel::Panel(float x, float y, float width, float height, std::string title)
    : UIComponent(x, y, width, height), m_isDragging(false)
{
    // 1. Setup the main window background
    m_background.setPosition(m_x, m_y);
    m_background.setSize(sf::Vector2f(m_width, m_height));
    m_background.setFillColor(sf::Color(45, 45, 50));
    m_background.setOutlineThickness(1);
    m_background.setOutlineColor(sf::Color(100, 100, 100));

    // 2. Setup the draggable Title Bar (Top 30 pixels)
    m_titleBar.setPosition(m_x, m_y);
    m_titleBar.setSize(sf::Vector2f(m_width, 30));
    m_titleBar.setFillColor(sf::Color(30, 30, 35));

    if (!m_font.loadFromFile("C:/Windows/Fonts/arial.ttf")) {
        std::cout << "Warning: Could not load font!" << std::endl;
    }

    m_titleText.setFont(m_font);
    m_titleText.setString(title);
    m_titleText.setCharacterSize(16);
    m_titleText.setFillColor(sf::Color::White);
    m_titleText.setPosition(m_x + 10, m_y + 5);
}

void Panel::addUIComponent(UIComponent* component) {
    m_children.push_back(component);
}

void Panel::handleEvent(const sf::Event& event, float mX, float mY) {
    // 1. MOUSE PRESSED: Check if they grabbed the Title Bar
    if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
        if (mX >= m_x && mX <= m_x + m_width && mY >= m_y && mY <= m_y + 30) {
            m_isDragging = true;
            // Remember EXACTLY where on the title bar they clicked
            m_dragOffsetX = mX - m_x; 
            m_dragOffsetY = mY - m_y;
        }
    }

    // 2. MOUSE RELEASED: Stop dragging
    if (event.type == sf::Event::MouseButtonReleased && event.mouseButton.button == sf::Mouse::Left) {
        m_isDragging = false;
    }

    // 3. MOUSE MOVED: Calculate the Delta and shift everything!
    if (event.type == sf::Event::MouseMoved && m_isDragging) {
        // Calculate where the window SHOULD be now
        float newX = mX - m_dragOffsetX;
        float newY = mY - m_dragOffsetY;

        // Calculate the difference (Delta) between the old position and the new position
        float deltaX = newX - m_x;
        float deltaY = newY - m_y;

        // Update the Panel's master coordinates
        m_x = newX;
        m_y = newY;

        // Move the physical graphics
        m_background.setPosition(m_x, m_y);
        m_titleBar.setPosition(m_x, m_y);
        m_titleText.setPosition(m_x + 10, m_y + 5);

        // THE MAGIC: Loop through every child and push them by the exact same Delta!
        for (auto* child : m_children) {
            // NOTE: You will need to make sure UIComponent has a getX() and getY() method!
            child->setPosition(child->getX() + deltaX, child->getY() + deltaY);
        }
    }

    // Pass the event down to the children (so buttons inside the panel still work!)
    for (auto* child : m_children) {
        child->handleEvent(event, mX, mY);
    }
}

void Panel::draw(sf::RenderWindow& window) {
    // Draw the window chassis first
    window.draw(m_background);
    window.draw(m_titleBar);
    window.draw(m_titleText);

    // Draw the components on top of the chassis
    for (auto* child : m_children) {
        child->draw(window);
    }
}