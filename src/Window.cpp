#include "Window.h"
#include <iostream>

Window::Window() : m_window(sf::VideoMode(1024, 768), "2D Custom Platformer Engine") {
    m_window.setFramerateLimit(60);

    m_currentLevel = 1;
    m_nextLevelThreshold = 1000;
    m_isLevelTransition = false;
    m_transitionTimer = 0.0f;
    m_completedLevel = 1;
    m_isDead = false;
    m_deathTimer = 0.0f;
    m_isWaitingToStart = true;
    m_flashTimer = 0.0f;
    m_showFlashText = true;
    
    // Generate initial world
    generateWorldChunks(-1000.0f, 3000.0f);

    // Draw the pixel art character standing on the ground
    // Character is ~10 blocks tall. Each block is 5x5 pixels. So 50 pixels tall.
    createPixelCharacter(100.0f, 618.0f);

    m_distanceMeters = 0;
    m_playerVelocityY = 0.0f;
    m_jumpCount = 0;
    m_maxJumps = 2; // Double jump!
    m_spaceWasPressed = false;
    m_gravity = 0.6f;
    m_jumpStrength = -12.0f;
}

void Window::generateWorldChunks(float startX, float endX) {
    float currentX = startX;
    int consecutiveOceans = 0;

    while (currentX < endX) {
        float chunkWidth = 150.0f; 
        bool isOcean = false;

        // Give the player a safe starting area before randomly placing oceans
        if (currentX > 800.0f) {
            if (rand() % 100 < 30 && consecutiveOceans < 2) { 
                // 30% chance for ocean, max 2 oceans in a row (so it's not impossible to jump!)
                isOcean = true;
            }
        }

        // Generate Clouds randomly across the sky
        if (rand() % 100 < 25) { 
            float cloudY = 50.0f + (rand() % 250); 
            
            sf::RectangleShape cCenter(sf::Vector2f(80.0f, 40.0f));
            cCenter.setPosition(currentX, cloudY);
            cCenter.setFillColor(sf::Color(255, 255, 255, 200)); // slightly transparent white
            
            sf::RectangleShape cTop(sf::Vector2f(50.0f, 30.0f));
            cTop.setPosition(currentX + 15.0f, cloudY - 20.0f);
            cTop.setFillColor(sf::Color(255, 255, 255, 200));
            
            sf::RectangleShape cLeft(sf::Vector2f(30.0f, 25.0f));
            cLeft.setPosition(currentX - 20.0f, cloudY + 15.0f);
            cLeft.setFillColor(sf::Color(255, 255, 255, 200));
            
            sf::RectangleShape cRight(sf::Vector2f(30.0f, 25.0f));
            cRight.setPosition(currentX + 70.0f, cloudY + 10.0f);
            cRight.setFillColor(sf::Color(255, 255, 255, 200));

            m_cloudPixels.push_back(cCenter);
            m_cloudPixels.push_back(cTop);
            m_cloudPixels.push_back(cLeft);
            m_cloudPixels.push_back(cRight);
        }

        if (isOcean) {
            consecutiveOceans++;
            // Generate Ocean Surface using 10x10 pixels
            for (float py = 0; py < 30.0f; py += 10.0f) {
                for (float px = 0; px < chunkWidth; px += 10.0f) {
                    sf::RectangleShape pixel(sf::Vector2f(10.0f, 10.0f));
                    pixel.setPosition(currentX + px, 668.0f + py);
                    // Slight random color variation for "water ripples"
                    int bOffset = rand() % 40;
                    pixel.setFillColor(sf::Color(0, 100 + bOffset, 190 + (bOffset/2)));
                    m_oceanBlocks.push_back(pixel);
                }
            }
            // Deep ocean base to touch the bottom of the screen safely!
            sf::RectangleShape deepOcean(sf::Vector2f(chunkWidth, 1500.0f));
            deepOcean.setPosition(currentX, 668.0f + 30.0f);
            deepOcean.setFillColor(sf::Color(0, 70, 140)); // Deep dark blue
            m_oceanBlocks.push_back(deepOcean);
            
        } else {
            consecutiveOceans = 0;
            // Generate Land Surface using 10x10 pixels
            for (float py = 0; py < 30.0f; py += 10.0f) {
                for (float px = 0; px < chunkWidth; px += 10.0f) {
                    sf::RectangleShape pixel(sf::Vector2f(10.0f, 10.0f));
                    pixel.setPosition(currentX + px, 668.0f + py);
                    // Slight random color variation for "dirt texture"
                    int rOffset = rand() % 25;
                    pixel.setFillColor(sf::Color(178 - rOffset, 34 + rOffset/2, 34));
                    m_landBlocks.push_back(pixel);
                }
            }
            // Deep earth base to touch the bottom of the screen!
            sf::RectangleShape deepEarth(sf::Vector2f(chunkWidth, 1500.0f));
            deepEarth.setPosition(currentX, 668.0f + 30.0f);
            deepEarth.setFillColor(sf::Color(100, 20, 20)); // Dark deep earth color
            m_landBlocks.push_back(deepEarth);

            // Generate Bushes ONLY on land chunks
            if (rand() % 100 < 40) {
                sf::RectangleShape bushCenter(sf::Vector2f(40.0f, 25.0f));
                bushCenter.setPosition(currentX + 50.0f, 668.0f - 25.0f); 
                bushCenter.setFillColor(sf::Color(34, 139, 34));

                sf::RectangleShape bushLeft(sf::Vector2f(20.0f, 15.0f));
                bushLeft.setPosition(currentX + 40.0f, 668.0f - 15.0f);
                bushLeft.setFillColor(sf::Color(34, 139, 34));

                sf::RectangleShape bushRight(sf::Vector2f(20.0f, 15.0f));
                bushRight.setPosition(currentX + 80.0f, 668.0f - 15.0f);
                bushRight.setFillColor(sf::Color(34, 139, 34));

                m_grassPixels.push_back(bushCenter);
                m_grassPixels.push_back(bushLeft);
                m_grassPixels.push_back(bushRight);
            }
        }
        currentX += chunkWidth;
    }
    m_lastGeneratedX = currentX;
}

void Window::cleanUpOldChunks(float playerX) {
    // Remove blocks that are more than 2000 pixels behind the player to save RAM
    float cullX = playerX - 2000.0f;
    
    m_landBlocks.erase(std::remove_if(m_landBlocks.begin(), m_landBlocks.end(), 
        [cullX](const sf::RectangleShape& r) { return r.getPosition().x < cullX; }), m_landBlocks.end());
        
    m_oceanBlocks.erase(std::remove_if(m_oceanBlocks.begin(), m_oceanBlocks.end(), 
        [cullX](const sf::RectangleShape& r) { return r.getPosition().x < cullX; }), m_oceanBlocks.end());
        
    m_grassPixels.erase(std::remove_if(m_grassPixels.begin(), m_grassPixels.end(), 
        [cullX](const sf::RectangleShape& r) { return r.getPosition().x < cullX; }), m_grassPixels.end());
        
    m_cloudPixels.erase(std::remove_if(m_cloudPixels.begin(), m_cloudPixels.end(), 
        [cullX](const sf::RectangleShape& r) { return r.getPosition().x < cullX; }), m_cloudPixels.end());
}

Window::~Window() {
}

void Window::createPixelCharacter(float startX, float startY) {
    // A simple 10x10 grid string array representing a little alien/jumper!
    // 0 = Empty, 1 = Body (Green), 2 = Eye (White), 3 = Pupil (Black)
    std::string sprite[10] = {
        "0011111100",
        "0111111110",
        "1122112211",
        "1132113211",
        "1111111111",
        "0111111110",
        "0011111100",
        "0110000110",
        "1100000011",
        "1100000011"
    };

    float pixelSize = 5.0f; // Each "pixel" in the art is a 5x5 rectangle

    for (int y = 0; y < 10; ++y) {
        for (int x = 0; x < 10; ++x) {
            char pixel = sprite[y][x];
            if (pixel != '0') {
                sf::RectangleShape rect(sf::Vector2f(pixelSize, pixelSize));
                rect.setPosition(startX + (x * pixelSize), startY + (y * pixelSize));
                
                if (pixel == '1') rect.setFillColor(sf::Color::Green);
                else if (pixel == '2') rect.setFillColor(sf::Color::White);
                else if (pixel == '3') rect.setFillColor(sf::Color::Black);

                m_playerPixels.push_back(rect);
            }
        }
    }
}

void Window::drawPixelChar(char c, float startX, float startY, float pixelSize, sf::Color color) {
    std::string pattern = "";
    if (c == '0') pattern = "111101101101111";
    else if (c == '1') pattern = "010110010010111";
    else if (c == '2') pattern = "111001111100111";
    else if (c == '3') pattern = "111001111001111";
    else if (c == '4') pattern = "101101111001001";
    else if (c == '5') pattern = "111100111001111";
    else if (c == '6') pattern = "111100111101111";
    else if (c == '7') pattern = "111001001010010";
    else if (c == '8') pattern = "111101111101111";
    else if (c == '9') pattern = "111101111001111";
    else if (c == 'L') pattern = "100100100100111";
    else if (c == 'E') pattern = "111100111100111";
    else if (c == 'V') pattern = "101101101101010";
    else if (c == 'C') pattern = "011100100100011";
    else if (c == 'O') pattern = "010101101101010";
    else if (c == 'M') pattern = "101111101101101"; 
    else if (c == 'P') pattern = "110101110100100";
    else if (c == 'T') pattern = "111010010010010";
    else if (c == 'D') pattern = "110101101101110";
    else if (c == 'G') pattern = "011100101101011";
    else if (c == 'A') pattern = "010101111101101";
    else if (c == 'R') pattern = "110101110101101";
    else if (c == 'S') pattern = "011100010001110";
    else if (c == ' ') pattern = "000000000000000";
    
    if (pattern.empty()) return;
    
    for (int y = 0; y < 5; ++y) {
        for (int x = 0; x < 3; ++x) {
            if (pattern[y * 3 + x] == '1') {
                sf::RectangleShape rect(sf::Vector2f(pixelSize, pixelSize));
                rect.setPosition(startX + (x * pixelSize), startY + (y * pixelSize));
                rect.setFillColor(color);
                m_window.draw(rect);
            }
        }
    }
}

void Window::drawPixelString(const std::string& text, float startX, float startY, float pixelSize, sf::Color color) {
    float currentX = startX;
    for (char c : text) {
        drawPixelChar(c, currentX, startY, pixelSize, color);
        currentX += pixelSize * 4.0f; // Width of char + 1 space
    }
}

void Window::run() {
    while (m_window.isOpen()) {
        processEvents();
        update();
        render();
    }
}

void Window::processEvents() {
    sf::Event event;
    while (m_window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            m_window.close();
        }
    }
}

void Window::update() {
    float moveSpeed = 5.0f;
    float deltaX = 0.0f;

    // Check if the Right or Left arrow keys are held down
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right) || sf::Keyboard::isKeyPressed(sf::Keyboard::D)) {
        deltaX = moveSpeed;
    } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left) || sf::Keyboard::isKeyPressed(sf::Keyboard::A)) {
        deltaX = -moveSpeed;
    }

    // Ground Collision & Bounds calculation (Calculate this BEFORE jumping to prevent jumping from the abyss)
    float minX = 999999.0f, maxX = -999999.0f, maxY = -999999.0f, minY = 999999.0f;
    for (auto& p : m_playerPixels) {
        sf::FloatRect pb = p.getGlobalBounds();
        if (pb.left < minX) minX = pb.left;
        if (pb.left + pb.width > maxX) maxX = pb.left + pb.width;
        if (pb.top < minY) minY = pb.top;
        if (pb.top + pb.height > maxY) maxY = pb.top + pb.height;
    }

    // Jump input
    bool spaceIsPressed = sf::Keyboard::isKeyPressed(sf::Keyboard::Space);
    // Only allow jumping if they are above or ON the surface (maxY <= 675.0f)
    // If they fall past the edge into the ocean, jumping is disabled!
    if (spaceIsPressed && !m_spaceWasPressed && maxY <= 675.0f) {
        m_playerVelocityY = m_jumpStrength;
        m_jumpCount++;
    }
    m_spaceWasPressed = spaceIsPressed;

    // Apply gravity
    m_playerVelocityY += m_gravity;

    // Move all player pixels (X from keys, Y from gravity/jump)
    for (auto& p : m_playerPixels) {
        p.move(deltaX, m_playerVelocityY);
    }

    float playerX = 0.0f;
    if (!m_playerPixels.empty()) {
        playerX = m_playerPixels[0].getPosition().x;
    }

    // Recalculate bounds AFTER movement for accurate ground collision!
    minX = 999999.0f; maxX = -999999.0f; maxY = -999999.0f; minY = 999999.0f;
    for (auto& p : m_playerPixels) {
        sf::FloatRect pb = p.getGlobalBounds();
        if (pb.left < minX) minX = pb.left;
        if (pb.left + pb.width > maxX) maxX = pb.left + pb.width;
        if (pb.top < minY) minY = pb.top;
        if (pb.top + pb.height > maxY) maxY = pb.top + pb.height;
    }

        // Ground Collision & Bounds calculation
        if (m_playerVelocityY >= 0.0f) { // Falling or on ground
            sf::FloatRect playerBottom(minX, maxY - 5.0f, maxX - minX, 5.0f);
            bool onLand = false;
            
            for (auto& land : m_landBlocks) {
                // Optimization: only check blocks near the player
                if (land.getPosition().x > minX - 20.0f && land.getPosition().x < maxX + 20.0f) {
                    if (land.getGlobalBounds().intersects(playerBottom)) {
                        onLand = true;
                        break;
                    }
                }
            }

            // Only snap to the surface if the player's feet are actually near the top of the surface!
            // If maxY is deep (e.g. 750), they hit a wall from the side and shouldn't teleport up!
            if (onLand && maxY >= 668.0f && maxY <= 680.0f + m_playerVelocityY) { 
                float offset = 668.0f - maxY;
                for (auto& p : m_playerPixels) {
                    p.move(0.0f, offset);
                }
                m_jumpCount = 0;
                m_playerVelocityY = 0.0f;
            } else if (maxY > 668.0f) {
                // Falling in ocean! (Either not touching land, or touching a wall deep underwater)
                if (m_jumpCount == 0) m_jumpCount = 1; // Consume first jump if falling off ledge
            }
        }

        if (m_isLevelTransition) {
        m_transitionTimer -= 1.0f / 60.0f;
        if (m_transitionTimer <= 0.0f) {
            m_isLevelTransition = false;
        }
    }

    if (m_isWaitingToStart) {
        m_flashTimer += 1.0f / 60.0f;
        if (m_flashTimer >= 0.5f) {
            m_showFlashText = !m_showFlashText;
            m_flashTimer = 0.0f;
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space)) {
            // Do the actual reset once the player presses Space!
            float resetXOffset = 100.0f - m_playerPixels[0].getPosition().x; 
            float resetYOffset = 618.0f - m_playerPixels[0].getPosition().y; 
            for (auto& p : m_playerPixels) {
                p.move(resetXOffset, resetYOffset);
            }
            m_playerVelocityY = 0.0f;
            m_jumpCount = 0;
            m_distanceMeters = 0;
            
            // Reset difficulty
            m_currentLevel = 1;
            m_nextLevelThreshold = 1000;
            m_gravity = 0.6f;
            m_jumpStrength = -12.0f;
            m_isLevelTransition = false;
            m_isDead = false;
            m_isWaitingToStart = false;
            m_spaceWasPressed = true; // Prevent immediate jump
            
            // Regenerate world
            m_landBlocks.clear();
            m_oceanBlocks.clear();
            m_grassPixels.clear();
            m_cloudPixels.clear();
            generateWorldChunks(-1000.0f, 3000.0f);
        }
        return; // Don't process input or movement!
    }

    if (m_isDead) {
        m_deathTimer -= 1.0f / 60.0f;
        if (m_deathTimer <= 0.0f) {
            m_isWaitingToStart = true; // Switch to waiting state!
        }
        return; // Don't process input or movement while the Game Over screen is showing!
    }

        // Game Over - Trigger Death State if fallen off screen
        if (maxY > 1200.0f && !m_isDead) {
            m_isDead = true;
            m_deathTimer = 2.0f; // Show Game Over for 2 seconds
        }

    // --- CAMERA LOGIC ---
    if (!m_playerPixels.empty()) {
        playerX = m_playerPixels[0].getPosition().x;

        // If the player runs past the center of the screen, the camera follows them!
        if (playerX > 512.0f) {
            m_camera.setCenter(playerX, m_camera.getCenter().y);
        } else {
            m_camera.setCenter(512.0f, m_camera.getCenter().y); // Snap back to the left edge
        }

        // Generate infinite world chunks as player runs
        if (playerX > m_lastGeneratedX - 1500.0f) {
            generateWorldChunks(m_lastGeneratedX, m_lastGeneratedX + 2000.0f);
        }
        
        // Clean up old chunks to prevent RAM from filling up indefinitely
        cleanUpOldChunks(playerX);

        // Update the distance counter
        m_distanceMeters = static_cast<int>((playerX - 100.0f) / 10.0f);
        if (m_distanceMeters < 0) m_distanceMeters = 0;
        
        // Infinite Level Scaling (Powers of 2)
        if (m_distanceMeters >= m_nextLevelThreshold) {
            m_completedLevel = m_currentLevel;
            m_isLevelTransition = true;
            m_transitionTimer = 3.0f; // Pause for 3 seconds!

            m_currentLevel++;
            m_nextLevelThreshold = 1000 * (1 << (m_currentLevel - 1));
            
            // Keep jump strength constant, but increase gravity!
            m_jumpStrength = -12.0f;
            
            // Gravity starts at 0.6f, and increases by 0.3f each level!
            // Level 1: 0.6f
            // Level 2: 0.9f
            // Level 3: 1.2f
            m_gravity = 0.6f + (m_currentLevel - 1) * 0.3f;
        }
    }
}

void Window::render() {
    // 1. Clear the screen with a Sky Blue color!
    m_window.clear(sf::Color(135, 206, 235)); // Sky blue

    // Apply the camera view BEFORE drawing objects
    m_window.setView(m_camera);

    // 1.5 Draw Clouds (background layer)
    for (auto& cloud : m_cloudPixels) {
        m_window.draw(cloud);
    }

    // 2. Draw the Land and Ocean blocks!
    for (auto& land : m_landBlocks) {
        m_window.draw(land);
    }
    for (auto& ocean : m_oceanBlocks) {
        m_window.draw(ocean);
    }

    // 3. Draw the Grass
    for (auto& grass : m_grassPixels) {
        m_window.draw(grass);
    }

    // 4. Draw the Pixel Art Player
    for (auto& pixel : m_playerPixels) {
        m_window.draw(pixel);
    }

    // --- UI RENDERING ---
    // Switch back to the default view so UI doesn't scroll with the camera!
    m_window.setView(m_window.getDefaultView());
    
    // Draw the score in pure pixel art! (Left side)
    drawPixelString(std::to_string(m_distanceMeters), 20.0f, 20.0f, 6.0f, sf::Color::White);
    
    // Draw the Level on the right side!
    drawPixelString("LVL " + std::to_string(m_currentLevel), 820.0f, 20.0f, 6.0f, sf::Color::Yellow);

    if (m_isLevelTransition) {
        // Draw big text but NO dark background, so gameplay is fully visible
        std::string msg = "LEVEL " + std::to_string(m_completedLevel) + " COMPLETED";
        float pixelSize = 10.0f; // Massive text!
        float width = msg.length() * (4.0f * pixelSize);
        float startX = (1024.0f - width) / 2.0f; // Center horizontally
        drawPixelString(msg, startX, 200.0f, pixelSize, sf::Color::Yellow);
    }

    if (m_isWaitingToStart) {
        // Darken the screen
        sf::RectangleShape overlay(sf::Vector2f(1024.0f, 768.0f));
        overlay.setFillColor(sf::Color(0, 0, 0, 150)); 
        m_window.draw(overlay);

        if (m_showFlashText) {
            std::string msg = "START";
            float pixelSize = 12.0f; // Giant text!
            float width = msg.length() * (4.0f * pixelSize);
            float startX = (1024.0f - width) / 2.0f; // Center horizontally
            drawPixelString(msg, startX, 350.0f, pixelSize, sf::Color::Green);
        }
    } else if (m_isDead) {
        // Darken the screen with RED
        sf::RectangleShape overlay(sf::Vector2f(1024.0f, 768.0f));
        overlay.setFillColor(sf::Color(150, 0, 0, 150)); // Transparent red
        m_window.draw(overlay);

        // Draw big GAME OVER text
        std::string msg = "GAME OVER";
        float pixelSize = 12.0f; // Giant text!
        float width = msg.length() * (4.0f * pixelSize);
        float startX = (1024.0f - width) / 2.0f; // Center horizontally
        drawPixelString(msg, startX, 350.0f, pixelSize, sf::Color::White);
    }

    // 5. Display it!
    m_window.display();
}