#include "Geometry.h"

namespace rt {

HitResult intersectRayCircle(
    const Ray& ray,
    const sf::Vector2f& circleCenter,
    float radius,
    float epsilon
) {
    (void)ray;
    (void)circleCenter;
    (void)radius;
    (void)epsilon;
    // TODO: implement ray-circle intersection.
    return {};
}

HitResult intersectRaySegment(
    const Ray& ray,
    const sf::Vector2f& p1,
    const sf::Vector2f& p2,
    float epsilon
) {
    (void)ray;
    (void)p1;
    (void)p2;
    (void)epsilon;
    // TODO: implement ray-segment intersection.
    return {};
}

}  // namespace rt
