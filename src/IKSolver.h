#include "RobotsArm.h"

class IKSolver {
public:
    static bool solveIK2DOF(float l1, float l2, const sf::Vector2f& basePosition, sf::Vector2f target, float& theta1, float& theta2) {
        
        float x = target.x - basePosition.x;
        float y = target.y - basePosition.y;

        float distance = std::sqrt(x * x + y * y);

        
        if (distance > l1 + l2 || distance < std::abs(l1 - l2)) {
            return false; 
        }

        
        float alpha = std::atan2(y, x);

        
        float cosValue = (l1*l1 + distance*distance - l2*l2) / (2 * l1 * distance);
        cosValue = std::clamp(cosValue, -1.0f, 1.0f);
        float beta = std::acos(cosValue);

        
        float gamma = std::acos((l1*l1 + l2*l2 - distance*distance) / (2 * l1 * l2));

        
        theta1 = alpha - beta;
        theta2 = M_PI - gamma;

        return true;
    }
    // static bool solveIK3DOF(/* parameters */);
    // static bool solveIKNumerical(RobotArm& arm, sf::Vector2f target); // Jacobian method
};
