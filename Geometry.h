#pragma once

#include <SFML/System/Vector2.hpp>

namespace rt {

struct Ray {
    sf::Vector2f origin;
    sf::Vector2f direction;  // Expected to be normalized by caller.
};

struct HitResult {
    bool hit = false;
    float distance = 0.0f;
    sf::Vector2f point{0.0f, 0.0f};
    int hitType = -1;
    int hitObjectIndex = -1;
};

// TODO: define category constants/enums for hitType.

// Placeholder API for ray-vs-circle intersection.
HitResult intersectRayCircle(
    const Ray& ray,
    const sf::Vector2f& circleCenter,
    float radius,
    float epsilon = 1e-4f
);

// Placeholder API for ray-vs-segment intersection.
HitResult intersectRaySegment(
    const Ray& ray,
    const sf::Vector2f& p1,
    const sf::Vector2f& p2,
    float epsilon = 1e-4f
);

}  // namespace rt
