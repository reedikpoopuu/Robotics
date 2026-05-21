#include <iostream>
#include <memory>
#include <algorithm>
#include <vector>

// ==========================================
// 1. HARDWARE INTERFACES (HAL)
// ==========================================

struct LightReadings {
    double left_percentage;  // 0.0 (dark) to 1.0 (blinding light)
    double right_percentage;
};

class ILightSensor {
public:
    virtual ~ILightSensor() = default;
    virtual LightReadings ReadLightLevels() = 0;
};

class IMotorDriver {
public:
    virtual ~IMotorDriver() = default;
    // Accepts velocities ranging from -1.0 (full reverse) to 1.0 (full forward)
    virtual void SetSpeeds(double left_speed, double right_speed) = 0;
    virtual void Stop() = 0;
};

// ==========================================
// 2. THE CONTROLLER (Pure Math / Logic)
// ==========================================

class PhotophobicController {
private:
    double base_speed_;
    double sensitivity_;

public:
    PhotophobicController(double base_speed = 0.3, double sensitivity = 0.5)
        : base_speed_(base_speed), sensitivity_(sensitivity) {}

    // Braitenberg Vehicle Type 2a Cross-wiring Calculation
    std::pair<double, double> ComputeMotorOutputs(const LightReadings& readings) const {
        // Bright light on left excites left wheel, pushing it away to the right
        double left_output  = base_speed_ + (readings.left_percentage * sensitivity_);
        double right_output = base_speed_ + (readings.right_percentage * sensitivity_);

        // Clamp outputs strictly between safety bounds [-1.0, 1.0]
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
    std::unique_ptr<ILightSensor> sensor_hardware_;
    std::unique_ptr<IMotorDriver> motor_hardware_;
    PhotophobicController controller_;

public:
    // Dependency Injection via constructor
    Robot(std::unique_ptr<ILightSensor> sensor, 
          std::unique_ptr<IMotorDriver> motors, 
          PhotophobicController controller)
        : sensor_hardware_(std::move(sensor)), 
          motor_hardware_(std::move(motors)), 
          controller_(controller) {}

    void Update() {
        // Step 1: Gather raw perceptions
        LightReadings readings = sensor_hardware_->ReadLightLevels();

        // Step 2: Feed perceptions into the brain to generate targets
        auto [left_speed, right_speed] = controller_.ComputeMotorOutputs(readings);

        // Step 3: Actuate physical hardware
        motor_hardware_->SetSpeeds(left_speed, right_speed);
    }

    void Shutdown() {
        motor_hardware_->Stop();
        std::cout << "[Robot System]: Shutdown complete." << std::endl;
    }
};

// ==========================================
// 4. CONCRETE HARDWARE IMPLEMENTATIONS
// ==========================================
// For this example, we mock the hardware so it compiles and runs on a standard PC.
// On a real robot, these would read I2C/SPI pins or communicate with microcontrollers.

class MockHardwareSensor : public ILightSensor {
public:
    LightReadings ReadLightLevels() override {
        // Simulating a strong light source creeping in from the left side
        return LightReadings{ 0.85, 0.20 }; 
    }
};

class MockHardwareMotors : public IMotorDriver {
public:
    void SetSpeeds(double left_speed, double right_speed) override {
        std::cout << "[Hardware Motors] Executing PWM Command -> Left: " 
                  << left_speed << " | Right: " << right_speed << std::endl;
    }
    void Stop() override {
        std::cout << "[Hardware Motors] Direct braking initiated. Velocity: 0" << std::endl;
    }
};

// ==========================================
// 5. EXECUTION ENTRY POINT
// ==========================================

int main() {
    std::cout << "Initializing Autonomous Navigation Framework..." << std::endl;

    // Instantiate concrete hardware wrappers
    auto sensor = std::make_unique<MockHardwareSensor>();
    auto motors = std::make_unique<MockHardwareMotors>();
    
    // Configure behavior settings 
    PhotophobicController brain(0.2, 0.6); // Base cruise speed, turning sensitivity

    // Build the master robot agent
    Robot my_robot(std::move(sensor), std::move(motors), brain);

    // Simulate an execution execution loop (In real application, this runs infinitely)
    std::cout << "\nEntering autonomous navigation loop..." << std::endl;
    for (int tick = 0; tick < 3; ++tick) {
        my_robot.Update();
    }

    std::cout << "\nGoal reached or obstacle encountered." << std::endl;
    my_robot.Shutdown();
    return 0;
}