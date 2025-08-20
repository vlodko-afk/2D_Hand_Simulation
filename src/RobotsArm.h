#pragma once
#include <vector>
#include <SFML/Graphics.hpp>
#include <math.h>
#include <iostream>
#include "IKSolver.h"

class RobotArm {
private:
    std::vector<float> linkLengths;
    std::vector<float> jointAngles;
    sf::Vector2f basePosition;
    sf::Vector2f prevTarget;
    static constexpr float EPSILON = 1e-6f;
    float targetTheta1, targetTheta2;

public:
    RobotArm(const std::vector<float>& links, const sf::Vector2f& base)
        : linkLengths(links), basePosition(base)
    {
        jointAngles.resize(links.size(), 0.f); 
    }
    sf::Vector2f getBasePosition() const{
        return basePosition;
    }
    const std::vector<float>& getLinkLengths() const{
        return linkLengths;
    }
    const std::vector<float>& getJointAngles() const{
        return jointAngles;
    }

    bool vectorsEqual(const sf::Vector2f& a, const sf::Vector2f& b) const {
        return std::abs(a.x - b.x) < EPSILON && std::abs(a.y - b.y) < EPSILON;
    }
    std::vector<sf::Vector2f> getJointPositions() const{
        std::vector<sf::Vector2f> answer;
        sf::Vector2f pos = basePosition;
        float totalAngle = 0.f;
        for (size_t i = 0; i < linkLengths.size(); ++i){
            totalAngle += jointAngles[i];
            pos.x += linkLengths[i] * cos(totalAngle);
            pos.y += linkLengths[i] * sin(totalAngle);
            answer.push_back(pos);
        }
        return answer;
    }

    sf::Vector2f getEndEffectorPosition() const {
        auto positions = getJointPositions();
        return positions.empty() ? basePosition : positions.back();
    }
    bool solveInverseKinematics(const sf::Vector2f& target, float& theta1, float& theta2) {
        if (!isTargetReachable(target)) {
            return false;
        }
        
        if (vectorsEqual(prevTarget, target)) {
            return true;
        }
        
        if (linkLengths.size() < 2) {
            return false;
        }
        
        float l1 = linkLengths[0]; 
        float l2 = linkLengths[1]; 
        
        if (IKSolver::solveIK2DOF(l1, l2, basePosition, target, theta1, theta2)) {
            prevTarget = target;
            return true;
        }
        
        return false;
    }
    bool isTargetReachable(const sf::Vector2f& target) const {
        float dx = target.x - basePosition.x;
        float dy = target.y - basePosition.y;
        float targetDistance = std::sqrt(dx * dx + dy * dy);

        // Calculate maximum reach (sum of all link lengths)
        float maxReach = 0.f;
        for (float length : linkLengths) {
            maxReach += length;
        }

        // Calculate minimum reach (absolute difference of link lengths)
        float minReach = 0.f;
        if (!linkLengths.empty()) {
            minReach = std::abs(linkLengths[0]);
            for (size_t i = 1; i < linkLengths.size(); ++i) {
                minReach = std::abs(minReach - linkLengths[i]);
            }
        }

        return (targetDistance >= minReach - EPSILON && targetDistance <= maxReach + EPSILON);
    }

    void updateAngles(float deltaTime, sf::Vector2f target){
        float interpolationSpeed = 2.0f; 
        
        if (solveInverseKinematics(target, targetTheta1, targetTheta2)) {

            float lerpFactor = interpolationSpeed * deltaTime;
            lerpFactor = std::min(lerpFactor, 1.0f);
            jointAngles[0] += (targetTheta1 - jointAngles[0]) * lerpFactor;
            jointAngles[1] += (targetTheta2 - jointAngles[1]) * lerpFactor;
        }
    }

};