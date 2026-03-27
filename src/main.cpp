#include <SFML/Graphics.hpp>

int main() {
    sf::RenderWindow window(sf::VideoMode(sf::Vector2u{800u, 450u}), "Pixel Sandbox");
    window.setVerticalSyncEnabled(true);

    sf::RectangleShape player({32.f, 32.f});
    player.setPosition({100.f, 100.f});

   
    float speed = 300.f;      
    float jumpSpeed = 650.f;  
    float gravity = 1700.f;   

    sf::Vector2f velocity{0.f, 0.f};
    bool onGround = false;

    sf::Clock clock;

    while (window.isOpen()) {
        float dt = clock.restart().asSeconds();

        while (auto event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }

            if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
                if ((key->code == sf::Keyboard::Key::Space ||
                     key->code == sf::Keyboard::Key::W ||
                     key->code == sf::Keyboard::Key::Up) && onGround) {
                    velocity.y = -jumpSpeed; 
                    onGround = false;
                }
            }
        }

        velocity.x = 0.f;
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) ||
            sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
            velocity.x = -speed;
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) ||
            sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
            velocity.x = speed;
        }

        velocity.y += gravity * dt;

        player.move(velocity * dt);

        sf::Vector2f pos = player.getPosition();
        sf::Vector2f size = player.getSize();
        sf::Vector2u win = window.getSize();

        if (pos.x < 0.f) pos.x = 0.f;
        if (pos.x + size.x > static_cast<float>(win.x)) pos.x = static_cast<float>(win.x) - size.x;

        if (pos.y < 0.f) {
            pos.y = 0.f;
            velocity.y = 0.f;
        }

        if (pos.y + size.y >= static_cast<float>(win.y)) {
            pos.y = static_cast<float>(win.y) - size.y;
            velocity.y = 0.f;
            onGround = true;
        } else {
            onGround = false;
        }

        player.setPosition(pos);

        window.clear();
        window.draw(player);
        window.display();
    }

    return 0;
}