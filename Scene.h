#pragma once

#include <vector>

#include <SFML/System/Vector2.hpp>

#include "Geometry.h"

namespace rt {

struct CircleObject {
    sf::Vector2f center{0.0f, 0.0f};
    float radius = 0.0f;
};

struct SegmentWall {
    sf::Vector2f p1{0.0f, 0.0f};
    sf::Vector2f p2{0.0f, 0.0f};
};

class Scene {
public:
    Scene() = default;

    void clear();
    void addCircle(const CircleObject& circle);
    void addWall(const SegmentWall& wall);
    void addBoundaryWalls(float width, float height);

    HitResult closestIntersection(const Ray& ray) const;

    const std::vector<CircleObject>& circles() const;
    const std::vector<SegmentWall>& walls() const;

private:
    std::vector<CircleObject> circles_;
    std::vector<SegmentWall> walls_;
};

}  // namespace rt
