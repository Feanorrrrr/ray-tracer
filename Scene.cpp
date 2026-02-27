#include "Scene.h"

namespace rt {

void Scene::clear() {
    circles_.clear();
    walls_.clear();
}

void Scene::addCircle(const CircleObject& circle) {
    circles_.push_back(circle);
}

void Scene::addWall(const SegmentWall& wall) {
    walls_.push_back(wall);
}

void Scene::addBoundaryWalls(float width, float height) {
    (void)width;
    (void)height;
    // TODO: add four window boundary walls.
}

HitResult Scene::closestIntersection(const Ray& ray) const {
    (void)ray;
    // TODO: test all circles and walls, then return nearest hit.
    return {};
}

const std::vector<CircleObject>& Scene::circles() const {
    return circles_;
}

const std::vector<SegmentWall>& Scene::walls() const {
    return walls_;
}

}  // namespace rt
