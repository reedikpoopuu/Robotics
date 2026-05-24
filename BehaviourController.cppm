module;

export module BehaviourController;

#include <iostream>
#include <memory>
#include <algorithm>
#include <vector>

export class BehaviorController {
private:
    double base_speed_;
    double light_sensitivity_;
    double safety_threshold_cm_;

public:
    BehaviorController(double base_speed = 0.2, double sensitivity = 0.6, double safety_threshold_cm = 20.0)
        : base_speed_(base_speed), light_sensitivity_(sensitivity), safety_threshold_cm_(safety_threshold_cm) {}

    // Coordinates sensor data and evaluates priority layers
    std::pair<double, double> CoordinateBehaviors(const LightReadings& light, double distance_cm) const {
        
        // --- PRIORITY 1: CRITICAL SAFETY OVERRIDE ---
        // If we are about to hit a wall, ignore the light entirely and spin away.
        if (distance_cm < safety_threshold_cm_) {
            std::cout << "  [Brain]: ! OBSTACLE DETECTED (" << distance_cm << "cm) -> Executing Emergency Pivot!" << std::endl;
            return {-0.4, 0.4}; // Pivot sharply in place (Left back, Right forward)
        }

        // --- PRIORITY 2: NEGATIVE PHOTOTAXIS (True Braitenberg 2a Cross-wiring) ---
        // Right sensor feeds Left motor; Left sensor feeds Right motor.
        // Example: Bright light on the LEFT triggers the RIGHT motor to speed up,
        // swinging the nose of the robot safely away to the RIGHT.
        double left_output  = base_speed_ + (light.right_percentage * light_sensitivity_);
        double right_output = base_speed_ + (light.left_percentage * light_sensitivity_);

        // Clamp outputs strictly between motor performance bounds [-1.0, 1.0]
        left_output  = std::clamp(left_output, -1.0, 1.0);
        right_output = std::clamp(right_output, -1.0, 1.0);

        return {left_output, right_output};
    }
};