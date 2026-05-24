module;
export module RobotOrchestration;

#include <iostream>
#include <memory>
#include <algorithm>
#include <vector>

class Robot {
private:
    std::unique_ptr<ILightSensor> light_hardware_;
    std::unique_ptr<IDistanceSensor> distance_hardware_;
    std::unique_ptr<IMotorDriver> motor_hardware_;
    BehaviorController brain_;

public:
    // Dependencies are cleanly injected from the outside
    Robot(std::unique_ptr<ILightSensor> light,
          std::unique_ptr<IDistanceSensor> distance,
          std::unique_ptr<IMotorDriver> motors, 
          BehaviorController brain)
        : light_hardware_(std::move(light)), 
          distance_hardware_(std::move(distance)),
          motor_hardware_(std::move(motors)), 
          brain_(brain) {}

    // Executes a single cycle of the control loop
    void Update() {
        // 1. Perception
        LightReadings light = light_hardware_->ReadLightLevels();
        double distance     = distance_hardware_->ReadDistanceCm();

        // 2. Processing
        auto [left_speed, right_speed] = brain_.CoordinateBehaviors(light, distance);

        // 3. Actuation
        motor_hardware_->SetSpeeds(left_speed, right_speed);
    }

    void Shutdown() {
        motor_hardware_->Stop();
        std::cout << "[Robot Framework]: Safe shutdown finalized." << std::endl;
    }
};