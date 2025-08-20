#include <SFML/Graphics.hpp>
#include <math.h>
#include <iostream>
#include "RobotsArm.h"

class Renderer {
private:
    sf::RenderWindow window;
    sf::Font font;
    
public:
    Renderer(size_t height, size_t width, std::string name = "test")
        :window(sf::VideoMode(height, width), name){

    }
    void drawRobot(const RobotArm& robot){
        
        sf::Vector2f basePosition = robot.getBasePosition();
        float size_circule = (basePosition.x + basePosition.y) / 90.f;
        
        sf::CircleShape circle(size_circule);   
        circle.setFillColor(sf::Color::Black);
        circle.setOrigin(circle.getRadius(), circle.getRadius());
        circle.setPosition(basePosition);
        window.draw(circle);

        const auto& linkLengths = robot.getLinkLengths();
        const auto& jointAngles = robot.getJointAngles();
        
        float thickness = 6;
        float totalAngle = 0.f;
        
        for (size_t i = 0; i < linkLengths.size(); ++i) {
            totalAngle += jointAngles[i];
            
            sf::RectangleShape link(sf::Vector2f(linkLengths[i], thickness));
            link.setFillColor(sf::Color::Blue);
            link.setOrigin(0.f, thickness / 2.f);
            link.setPosition(basePosition);
            link.setRotation(totalAngle * 180 / M_PI); 
            window.draw(link);

            // position joint
            basePosition.x += linkLengths[i] * cos(totalAngle);
            basePosition.y += linkLengths[i] * sin(totalAngle);

            sf::CircleShape joint(size_circule);
            joint.setFillColor(sf::Color::Green);
            joint.setOrigin(joint.getRadius(), joint.getRadius());
            joint.setPosition(basePosition);
            window.draw(joint);
        }
    }
    void drawWorkspace(const RobotArm& robot){
        drawRobot(robot);
    }
    sf::RenderWindow& getWindow() {
        return window;
    }
    void drawUI(const RobotArm& robot){
        drawWorkspace(robot);
    }
    void drawTarget(sf::Vector2f target){
        float size_circule = 20.f;
        sf::CircleShape circle(size_circule);   
        circle.setFillColor(sf::Color::Black);
        circle.setOrigin(circle.getRadius(), circle.getRadius());
        circle.setPosition(target);
        window.draw(circle);
    }
};
