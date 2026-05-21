#include <iostream>
#include <memory>
#include <algorithm>
#include <vector>

// ==========================================
// 1. DATA STRUCTURES & HARDWARE INTERFACES
// ==========================================

struct LightReadings {
    double left_percentage;  // 0.0 (total darkness) to 1.0 (blinding light)
    double right_percentage;
};

class ILightSensor {
public:
    virtual ~ILightSensor() = default;
    virtual LightReadings ReadLightLevels() = 0;
};

class IDistanceSensor {
public:
    virtual ~IDistanceSensor() = default;
    virtual double ReadDistanceCm() = 0; // Returns physical distance to closest wall
};

class IMotorDriver {
public:
    virtual ~IMotorDriver() = default;
    // Accepts velocities ranging from -1.0 (full reverse) to 1.0 (full forward)
    virtual void SetSpeeds(double left_speed, double right_speed) = 0;
    virtual void Stop() = 0;
};

// ==========================================
// 2. THE BEHAVIOR CONTROLLER (The Brain)
// ==========================================

class BehaviorController {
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

// ==========================================
// 3. THE ROBOT ORCHESTRATOR
// ==========================================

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

// ==========================================
// 4. MOCK HARDWARE FOR LOCAL PC TESTING
// ==========================================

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