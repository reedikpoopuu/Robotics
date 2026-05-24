#include <iostream>
#include <memory>
#include <algorithm>
#include <vector>

import BehaviourController;
import Sensors;
import RobotOrchestration;
import HardwareMockers;

// ==========================================
// 1. DATA STRUCTURES & HARDWARE INTERFACES
// ==========================================
// ==========================================
// 2. THE BEHAVIOR CONTROLLER (The Brain)
// ==========================================
// ==========================================
// 3. THE ROBOT ORCHESTRATOR
// ==========================================
// ==========================================
// 4. MOCK HARDWARE FOR LOCAL PC TESTING
// ==========================================
// ==========================================
// 5. MAIN EXECUTION FRAMEWORK
// ==========================================

int main() {
    std::cout << "Initializing Autonomous Vehicle Architecture..." << std::endl;

    // Instantiate concrete mock hardware components
    auto light_hardware    = std::make_unique<MockLightSensor>();
    auto distance_hardware = std::make_unique<MockUltrasonicSensor>();
    auto motor_hardware    = std::make_unique<MockMotors>();
    
    // Configure behavior settings: (Base Speed, Light Tuning Sensitivity, Safety Distance)
    BehaviorController brain(0.2, 0.7, 20.0); 
    
    // Construct the robot entity
    Robot robot(std::move(light_hardware), std::move(distance_hardware), std::move(motor_hardware), brain);

    std::cout << "\nEntering main processing stream..." << std::endl;

    // Run the cycle 4 times to watch the behavior change dynamically
    for (int tick = 1; tick <= 4; ++tick) {
        std::cout << "\n--- Control Loop Tick [" << tick << "] ---" << std::endl;
        robot.Update();
    }

    std::cout << "\nMission runtime limit reached." << std::endl;
    robot.Shutdown();
    return 0;
}