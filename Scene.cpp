#include "Scene.h"
#include <limits>

namespace rt
{
void Scene::clear()
{
    circles_.clear();
    walls_.clear();
}

void Scene::addCircle(const CircleObject& circle)
{
    circles_.push_back(circle);
}

void Scene::addWall(const SegmentWall& wall)
{
    walls_.push_back(wall);
}

void Scene::addBoundaryWalls(float width, float height)
{
    walls_.push_back({{0.0f, 0.0f}, {width, 0.0f}});
    walls_.push_back({{width, 0.0f}, {width, height}});
    walls_.push_back({{width, height}, {0.0f, height}});
    walls_.push_back({{0.0f, height}, {0.0f, 0.0f}});
}

HitResult Scene::closestIntersection(const Ray& ray) const
{
    HitResult bestHit;
    bestHit.distance = std::numeric_limits<float>::infinity();

    for (std::size_t i = 0; i < circles_.size(); ++i)
    {
        const auto& circle = circles_[i];
        HitResult hit = intersectRayCircle(ray, circle.center, circle.radius);
        if (hit.hit && hit.distance < bestHit.distance)
        {
            hit.hitType = 0;
            hit.hitObjectIndex = static_cast<int>(i);
            bestHit = hit;
        }
    }

    for (std::size_t i = 0; i < walls_.size(); ++i)
    {
        const auto& wall = walls_[i];
        HitResult hit = intersectRaySegment(ray, wall.p1, wall.p2);
        if (hit.hit && hit.distance < bestHit.distance)
        {
            hit.hitType = 1;
            hit.hitObjectIndex = static_cast<int>(i);
            bestHit = hit;
        }
    }

    if (!bestHit.hit)
    {
        bestHit.distance = 0.0f;
    }
    return bestHit;
}

const std::vector<CircleObject>& Scene::circles() const
{
    return circles_;
}

const std::vector<SegmentWall>& Scene::walls() const
{
    return walls_;
}
}  // namespace rt
