#include "RobotsArm.h"
#include "Render.cpp"

int main() {
    size_t height = 800, width = 800;
    Renderer render(height, width);
    const std::vector<float> links = {150.f, 70.f};
    sf::Vector2f base = {height / 2.f, width / 2.f};
    RobotArm robot(links, base);
    sf::Clock clock;
    bool targetExists = false;
    auto& window = render.getWindow(); // посилання на вікно Renderer

    sf::Vector2f currentTarget;

    while (window.isOpen()) {
        sf::Event event;
        window.clear(sf::Color::White);
        while (window.pollEvent(event)) {
        if (event.type == sf::Event::Closed)
            window.close();

        
        if (event.type == sf::Event::MouseButtonPressed) {
            if (event.mouseButton.button == sf::Mouse::Left) { 
                currentTarget.x = static_cast<float>(event.mouseButton.x);
                currentTarget.y = static_cast<float>(event.mouseButton.y);
                targetExists = true;
                }
            }
        }
        float deltaTime = clock.restart().asSeconds();
        if (targetExists){
            render.drawTarget(currentTarget);
            robot.updateAngles(deltaTime, currentTarget);
        }
        render.drawUI(robot);
        window.display();
    }
}

