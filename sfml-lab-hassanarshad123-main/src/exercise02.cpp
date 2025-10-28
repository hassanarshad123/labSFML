#include <SFML/Graphics.hpp>

int main()
{
    // Create window
    sf::RenderWindow window(sf::VideoMode(400, 300), "STOP Sign");

    // Colors
    sf::Color backgroundColor = sf::Color::Cyan;
    sf::Color borderColor = sf::Color::Red;
    sf::Color postColor = sf::Color::Black;
    sf::Color textColor = sf::Color::Black;

    // Circle (STOP border)
    float radius = 80.f;
    float borderThickness = 20.f;

    sf::CircleShape circle(radius);
    circle.setFillColor(sf::Color::White);
    circle.setOutlineColor(borderColor);
    circle.setOutlineThickness(borderThickness);

    circle.setPosition(200 - radius, 40); // horizontally centered

    // Post (rectangle)
    sf::RectangleShape post(sf::Vector2f(30.f, 200.f));
    post.setFillColor(postColor);
    post.setPosition(185, 120); 

    // Text ("STOP")
    sf::Font font;
    font.loadFromFile("Arial.ttf");
    sf::Text text("STOP", font, 50);
    text.setFillColor(textColor);

    // Center the text inside the circle
    sf::FloatRect textRect = text.getLocalBounds();
    text.setOrigin(textRect.left + textRect.width / 2.0f,textRect.top + textRect.height / 2.0f);
    text.setPosition(200, 120); // same as circle center

    // Main loop
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        window.clear(backgroundColor);
        window.draw(post);
        window.draw(circle);
        window.draw(text);
        window.display();
    }

    return 0;
}
