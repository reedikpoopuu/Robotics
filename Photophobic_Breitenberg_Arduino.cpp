#include <Arduino.h>

// Pin Definitions
const int LEFT_SENSOR_PIN  = A0;  // Left photoresistor
const int RIGHT_SENSOR_PIN = A1;  // Right photoresistor

const int LEFT_MOTOR_PWM   = 5;   // Speed control left motor (0-255)
const int RIGHT_MOTOR_PWM  = 6;   // Speed control right motor (0-255)

// Tuning Parameters
const int BASE_SPEED       = 80;  // Default speed in complete darkness
const float SENSITIVITY    = 0.5; // How aggressively the robot reacts to light

void setup() {
    // Initialize sensor pins as inputs
    pinMode(LEFT_SENSOR_PIN, INPUT);
    pinMode(RIGHT_SENSOR_PIN, INPUT);
    
    // Initialize motor pins as outputs
    pinMode(LEFT_MOTOR_PWM, OUTPUT);
    pinMode(RIGHT_MOTOR_PWM, OUTPUT);
    
    Serial.begin(9600);
}

void loop() {
    // 1. Read light levels (Values range from 0 to 1023)
    int leftLight  = analogRead(LEFT_SENSOR_PIN);
    int rightLight = analogRead(RIGHT_SENSOR_PIN);

    // 2. Calculate Motor Speeds using Photophobic Logic
    // Bright light on the left increases left motor speed, forcing a right turn away from light.
    int leftMotorSpeed  = BASE_SPEED + (leftLight * SENSITIVITY);
    int rightMotorSpeed = BASE_SPEED + (rightLight * SENSITIVITY);

    // 3. Constrain speeds to valid hardware limits (0 to 255 PWM range)
    leftMotorSpeed  = constrain(leftMotorSpeed, 0, 255);
    rightMotorSpeed = constrain(rightMotorSpeed, 0, 255);

    // 4. Send the signals to the motor controller
    analogWrite(LEFT_MOTOR_PWM, leftMotorSpeed);
    analogWrite(RIGHT_MOTOR_PWM, rightMotorSpeed);

    // Optional: Debugging output to monitor real-time tracking
    Serial.print("Sensors L/R: ");
    Serial.print(leftLight);
    Serial.print(" | ");
    Serial.print(rightLight);
    Serial.print("  ->  Motors L/R: ");
    Serial.print(leftMotorSpeed);
    Serial.print(" | ");
    Serial.println(rightMotorSpeed);

    delay(20); // 50Hz update loop
}