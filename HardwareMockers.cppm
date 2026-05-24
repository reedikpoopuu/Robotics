module;
export module HardwareMockers;

#include <iostream>
#include <memory>
#include <algorithm>
#include <vector>

import Sensors;

class MockLightSensor : public ILightSensor {
public:
    // Simulates a constant bright light coming from the left side
    LightReadings ReadLightLevels() override { 
        return LightReadings{ 0.90, 0.15 }; 
    }
};

class MockUltrasonicSensor : public IDistanceSensor {
private:
    double current_simulated_distance_ = 45.0;
public:
    // Simulates the robot drifting closer to an obstacle over time
    double ReadDistanceCm() override {
        current_simulated_distance_ -= 10.0;
        return current_simulated_distance_;
    }
};

class MockMotors : public IMotorDriver {
public:
    void SetSpeeds(double left, double right) override {
        std::cout << "  [Motors Execution]: Applied Speed -> Left: " << left << " | Right: " << right << std::endl;
    }
    void Stop() override { 
        std::cout << "  [Motors Execution]: Hard brake applied." << std::endl; 
    }
};