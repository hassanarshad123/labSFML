#include <SFML/Graphics.hpp>
#include <cmath>

int main()
{
    // Create a window of size 400x300
    sf::RenderWindow window(sf::VideoMode(400, 300), "Paddle Ball Game");

    // Ball setup
    sf::CircleShape ball(20.f);
    ball.setFillColor(sf::Color::White);
    ball.setPosition(190, 150); // initial position
    sf::Vector2f velocity(0.02f, 0.02f); // initial velocity

    // Paddle setup
    sf::RectangleShape paddle(sf::Vector2f(80.f, 15.f));
    paddle.setFillColor(sf::Color::Green);
    paddle.setPosition(160.f, 270.f); // near bottom

    // Font and text for "Press Space Bar to continue"
    sf::Font font;
    if (!font.loadFromFile("Arial.ttf")) {
        return -1; // make sure the font file is available
    }

    sf::Text message("Press Space Bar to continue", font, 20);
    message.setFillColor(sf::Color::Red);
    message.setStyle(sf::Text::Bold);
    sf::FloatRect textRect = message.getLocalBounds();
    message.setOrigin(textRect.left + textRect.width / 2.0f,
                      textRect.top + textRect.height / 2.0f);
    message.setPosition(200, 150);

    bool gamePaused = false;

    // Main game loop
    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        // Paddle movement
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
        {
            if (paddle.getPosition().x > 0)
                paddle.move(-0.3f, 0);
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
        {
            if (paddle.getPosition().x + paddle.getSize().x < 400)
                paddle.move(0.3f, 0);
        }

        // Restart if paused and Space is pressed
        if (gamePaused && sf::Keyboard::isKeyPressed(sf::Keyboard::Space))
        {
            gamePaused = false;
            ball.setPosition(190, 150);
            velocity = sf::Vector2f(0.15f, 0.15f);
        }

        if (!gamePaused)
        {
            // Move the ball
            ball.move(velocity);
            sf::Vector2f pos = ball.getPosition();

            // Bounce off left/right walls
            if (pos.x <= 0 || pos.x + ball.getRadius() * 2 >= 400)
                velocity.x = -velocity.x;

            // Bounce off top
            if (pos.y <= 0)
                velocity.y = -velocity.y;

            // Paddle collision
            if (ball.getGlobalBounds().intersects(paddle.getGlobalBounds()))
                velocity.y = -fabs(velocity.y); // bounce upward

            // Missed paddle → pause game
            if (pos.y + ball.getRadius() * 2 >= 300)
                gamePaused = true;
        }

        // Draw everything
        window.clear(sf::Color::Black);
        window.draw(paddle);
        window.draw(ball);
        if (gamePaused)
            window.draw(message);
        window.display();
    }

    return 0;
}
