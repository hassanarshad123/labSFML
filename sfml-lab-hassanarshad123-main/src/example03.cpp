#include <SFML/Graphics.hpp>

int main() {
    // Create a video mode object (window size 800x600)
    sf::VideoMode videoMode(800, 600);

    // Create a render window
    sf::RenderWindow window(videoMode, "Move Rectangle with Arrow Keys");

    // Set the frame rate limit to make movement smoother
    window.setFramerateLimit(60);

    // Create a rectangle shape (size 200x60)
    sf::RectangleShape rectangle(sf::Vector2f(200.f, 60.f));

    // Set the rectangle's initial position
    rectangle.setPosition(350.f, 275.f); // Center of the window
    // Set the rectangle's fill color
    rectangle.setFillColor(sf::Color::Blue);

    // Movement speed (pixels per frame)
    float movementSpeed = 10.0f;

    // Main game loop
    while (window.isOpen()) {
        // Event polling (for handling window close, etc.)
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        // Real-time input for moving the rectangle
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up)) {
            rectangle.move(0.f, -movementSpeed);
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down)) {
            rectangle.move(0.f, movementSpeed);
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left)) {
            rectangle.move(-movementSpeed, 0.f);
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) {
            rectangle.move(movementSpeed, 0.f);
        }

        sf::Vector2f pos = rectangle.getPosition();
        sf::Vector2f size = rectangle.getSize();

        if (pos.x + size.x < 0) {
            rectangle.setPosition(800.f, pos.y); // Left to right
        }
        else if (pos.x > 800.f) {
            rectangle.setPosition(-size.x, pos.y); // Right to left
        }

        if (pos.y + size.y < 0) {
            rectangle.setPosition(pos.x, 600.f); // Top to bottom
        }
        else if (pos.y > 600.f) {
            rectangle.setPosition(pos.x, -size.y); // Bottom to top
        }

        // Clear the window
        window.clear();

        // Draw the rectangle
        window.draw(rectangle);

        // Display the rendered frame
        window.display();
    }

    return 0;
}