#pragma once
#include <SFML/Graphics.hpp>

// We can still keep your UI components included for later!
#include "Panel.h"
#include "HBox.h"
#include "VBox.h"
#include "Button.h"

class Window {
public:
    Window();
    ~Window();

    void run();

private:
    void processEvents();
    void update();
    void render();

private:
    sf::RenderWindow m_window;

    // --- GAME RENDERING ---
    // The physical world blocks
    std::vector<sf::RectangleShape> m_landBlocks;
    std::vector<sf::RectangleShape> m_oceanBlocks;
    std::vector<sf::RectangleShape> m_cloudPixels;
    
    std::vector<sf::RectangleShape> m_grassPixels;

    
    // The Player (Pixel Art Array)
    std::vector<sf::RectangleShape> m_playerPixels;
    
    // Helper to generate the pixel character
    void createPixelCharacter(float startX, float startY);

    // The Camera
    sf::View m_camera;

    // Pixel Art UI
    int m_distanceMeters;
    int m_currentLevel;
    int m_nextLevelThreshold;
    bool m_isLevelTransition;
    float m_transitionTimer;
    int m_completedLevel;
    
    bool m_isDead;
    float m_deathTimer;
    
    bool m_isWaitingToStart;
    float m_flashTimer;
    bool m_showFlashText;
    
    void drawPixelChar(char c, float startX, float startY, float pixelSize, sf::Color color);
    void drawPixelString(const std::string& text, float startX, float startY, float pixelSize, sf::Color color);

    // Player Physics
    float m_playerVelocityY;
    int m_jumpCount;
    int m_maxJumps;
    bool m_spaceWasPressed;
    float m_gravity;
    float m_jumpStrength;

    // Infinite World Generation
    float m_lastGeneratedX;
    void generateWorldChunks(float startX, float endX);
    void cleanUpOldChunks(float playerX);
};