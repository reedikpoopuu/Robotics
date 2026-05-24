module;

export module Sensors;

#include <iostream>
#include <memory>
#include <algorithm>
#include <vector>


export struct LightReadings {
    double left_percentage;  // 0.0 (total darkness) to 1.0 (blinding light)
    double right_percentage;
};

export class ILightSensor {
public:
    virtual ~ILightSensor() = default;
    virtual LightReadings ReadLightLevels() = 0;
};

export class IDistanceSensor {
public:
    virtual ~IDistanceSensor() = default;
    virtual double ReadDistanceCm() = 0; // Returns physical distance to closest wall
};

export class IMotorDriver {
public:
    virtual ~IMotorDriver() = default;
    // Accepts velocities ranging from -1.0 (full reverse) to 1.0 (full forward)
    virtual void SetSpeeds(double left_speed, double right_speed) = 0;
    virtual void Stop() = 0;
};