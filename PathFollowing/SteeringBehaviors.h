#ifndef STEERING_BEHAVIORS_H
#define STEERING_BEHAVIORS_H

#include <SFML/Graphics.hpp>
#include <cmath>
#include <algorithm>

// Helper functions for converting between radians and degrees.
inline float radToDeg(float rad) {
    return rad * 180.f / static_cast<float>(M_PI);
}
inline float degToRad(float deg) {
    return deg * static_cast<float>(M_PI) / 180.f;
}

// Kinematic data structure holds an agent's state.
struct Kinematic {
    sf::Vector2f position;
    float orientation;     // In degrees.
    sf::Vector2f velocity;
    float rotation;        // Angular velocity in degrees per second.
};

// SteeringData holds the computed accelerations.
struct SteeringData {
    sf::Vector2f linear;   // Linear acceleration.
    float angular;         // Angular acceleration.
};

// Pure virtual base class for steering behaviors.
class SteeringBehavior {
public:
    // Given a character and target kinematic state, compute the necessary acceleration.
    virtual SteeringData calculateSteering(const Kinematic& character, const Kinematic& target) = 0;
    virtual ~SteeringBehavior() {}
};

// ----- 1. Position Matching -----
// Generates a linear acceleration to move the character toward the target's position.
class PositionMatchingSteering : public SteeringBehavior {
public:
    float maxAcceleration;
    PositionMatchingSteering(float maxAcc = 100.f) : maxAcceleration(maxAcc) {}
    
    SteeringData calculateSteering(const Kinematic& character, const Kinematic& target) override {
        SteeringData steering;
        sf::Vector2f direction = target.position - character.position;
        float distance = std::sqrt(direction.x * direction.x + direction.y * direction.y);
        if (distance > 0) {
            steering.linear = (direction / distance) * maxAcceleration;
        } else {
            steering.linear = sf::Vector2f(0, 0);
        }
        steering.angular = 0;
        return steering;
    }
};

// ----- 2. Orientation Matching -----
// Computes an angular acceleration to match the character's orientation to the target.
class OrientationMatchingSteering : public SteeringBehavior {
public:
    float maxAngularAcceleration;
    OrientationMatchingSteering(float maxAngAcc = 10.f) : maxAngularAcceleration(maxAngAcc) {}
    
    SteeringData calculateSteering(const Kinematic& character, const Kinematic& target) override {
        SteeringData steering;
        float angleDiff = target.orientation - character.orientation;
        // Normalize the angle to the range [-180, 180].
        while(angleDiff > 180.f)  angleDiff -= 360.f;
        while(angleDiff < -180.f) angleDiff += 360.f;
        steering.angular = std::max(-maxAngularAcceleration, std::min(maxAngularAcceleration, angleDiff));
        steering.linear = sf::Vector2f(0, 0);
        return steering;
    }
};

// ----- 3. Velocity Matching -----
// Computes the velocity difference, normalizes it, and then scales by a fixed maxAcceleration.
class VelocityMatchingSteering : public SteeringBehavior {
public:
    float maxAcceleration;  // Fixed magnitude for acceleration.
    VelocityMatchingSteering(float maxAcc = 100.f) : maxAcceleration(maxAcc) {}
    
    SteeringData calculateSteering(const Kinematic& character, const Kinematic& target) override {
        SteeringData steering;
        sf::Vector2f velocityDiff = target.velocity - character.velocity;
        float mag = std::sqrt(velocityDiff.x * velocityDiff.x + velocityDiff.y * velocityDiff.y);
        if (mag > 0) {
            steering.linear = (velocityDiff / mag) * maxAcceleration;
        } else {
            steering.linear = sf::Vector2f(0, 0);
        }
        steering.angular = 0;
        return steering;
    }
};

// ----- 4. Rotation Matching -----
// Generates angular acceleration so that the character's rotation matches the target's rotation.
class RotationMatchingSteering : public SteeringBehavior {
public:
    float maxAngularAcceleration;
    RotationMatchingSteering(float maxAngAcc = 5.f) : maxAngularAcceleration(maxAngAcc) {}
    
    SteeringData calculateSteering(const Kinematic& character, const Kinematic& target) override {
        SteeringData steering;
        float rotationDiff = target.rotation - character.rotation;
        steering.angular = std::max(-maxAngularAcceleration, std::min(maxAngularAcceleration, rotationDiff));
        steering.linear = sf::Vector2f(0, 0);
        return steering;
    }
};

// ----- Extended Steering Behaviors -----
// ArriveSteering: Moves the character to a target position with deceleration.
class ArriveSteering {
public:
    float maxAcceleration;
    float maxSpeed;
    float targetRadius;  // Within this radius, the character is considered to have arrived.
    float slowRadius;    // Inside this radius, deceleration begins.
    float timeToTarget;  // Time over which to achieve the desired velocity.
    
    ArriveSteering(float maxAcc = 600.f, float maxSpd = 200.f,
                   float tRadius = 10.f, float sRadius = 100.f, float ttt = 0.1f)
        : maxAcceleration(maxAcc), maxSpeed(maxSpd),
          targetRadius(tRadius), slowRadius(sRadius), timeToTarget(ttt) {}
    
    // Implements Arrive steering behavior.
    // The target's position is taken from target.position.
    SteeringData calculateSteering(const Kinematic& character, const Kinematic& target) {
        SteeringData steering;
        sf::Vector2f direction = target.position - character.position;
        float distance = std::sqrt(direction.x * direction.x + direction.y * direction.y);
        
        // If within target radius, no acceleration is needed.
        if (distance < targetRadius) {
            steering.linear = sf::Vector2f(0, 0);
            steering.angular = 0;
            return steering;
        }
        
        // Determine desired speed.
        float desiredSpeed = (distance > slowRadius) ? maxSpeed : maxSpeed * (distance / slowRadius);
        sf::Vector2f desiredVelocity = (direction / distance) * desiredSpeed;
        steering.linear = (desiredVelocity - character.velocity) / timeToTarget;
        
        // Clamp acceleration.
        float accMag = std::sqrt(steering.linear.x * steering.linear.x + steering.linear.y * steering.linear.y);
        if (accMag > maxAcceleration) {
            steering.linear = (steering.linear / accMag) * maxAcceleration;
        }
        steering.angular = 0;
        return steering;
    }
};

// AlignSteering: Rotates the character to face a target orientation.
class AlignSteering {
public:
    float maxAngularAcceleration;
    float maxRotation;   // Maximum angular speed.
    float targetAngle;   // Within this angle, consider aligned.
    float slowAngle;     // Within this angle, begin to decelerate rotation.
    float timeToTarget;  // Time over which to achieve the desired rotation.
    
    AlignSteering(float maxAngAcc = 10.f, float maxRot = 90.f,
                  float tAngle = 1.f, float sAngle = 30.f, float ttt = 0.1f)
        : maxAngularAcceleration(maxAngAcc), maxRotation(maxRot),
          targetAngle(tAngle), slowAngle(sAngle), timeToTarget(ttt) {}
    
    // Implements Align steering behavior.
    // The target's orientation is taken from target.orientation.
    SteeringData calculateSteering(const Kinematic& character, const Kinematic& target) {
        SteeringData steering;
        float rotation = target.orientation - character.orientation;
        while(rotation > 180.f) rotation -= 360.f;
        while(rotation < -180.f) rotation += 360.f;
        float rotationSize = std::abs(rotation);
        if (rotationSize < targetAngle) {
            steering.angular = 0;
            steering.linear = sf::Vector2f(0, 0);
            return steering;
        }
        float desiredRotation = (rotationSize > slowAngle) ? maxRotation : maxRotation * (rotationSize / slowAngle);
        desiredRotation *= (rotation < 0 ? -1.f : 1.f);
        steering.angular = (desiredRotation - character.rotation) / timeToTarget;
        if (std::abs(steering.angular) > maxAngularAcceleration)
            steering.angular = (steering.angular > 0 ? maxAngularAcceleration : -maxAngularAcceleration);
        steering.linear = sf::Vector2f(0, 0);
        return steering;
    }
};

#endif // STEERING_BEHAVIORS_H
