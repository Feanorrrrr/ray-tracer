#include "Geometry.h"
#include <cmath>

namespace rt
{
namespace
{
float dot(const sf::Vector2f& a, const sf::Vector2f& b)
{
    return a.x * b.x + a.y * b.y;
}

float cross(const sf::Vector2f& a, const sf::Vector2f& b)
{
    return a.x * b.y - a.y * b.x;
}

sf::Vector2f sub(const sf::Vector2f& a, const sf::Vector2f& b)
{
    return {a.x - b.x, a.y - b.y};
}

sf::Vector2f add(const sf::Vector2f& a, const sf::Vector2f& b)
{
    return {a.x + b.x, a.y + b.y};
}

sf::Vector2f mul(const sf::Vector2f& v, float s)
{
    return {v.x * s, v.y * s};
}
}  // namespace

HitResult intersectRayCircle(
    const Ray& ray,
    const sf::Vector2f& circleCenter,
    float radius,
    float epsilon
)
{
    const sf::Vector2f oc = sub(ray.origin, circleCenter);
    const float a = dot(ray.direction, ray.direction);
    const float b = 2.0f * dot(oc, ray.direction);
    const float c = dot(oc, oc) - radius * radius;

    HitResult result;
    if (a <= 1e-8f)
    {
        return result;
    }

    const float discriminant = b * b - 4.0f * a * c;
    if (discriminant < 0.0f)
    {
        return result;
    }

    const float sqrtDiscriminant = std::sqrt(discriminant);
    const float invTwoA = 1.0f / (2.0f * a);
    const float t1 = (-b - sqrtDiscriminant) * invTwoA;
    const float t2 = (-b + sqrtDiscriminant) * invTwoA;

    float t = -1.0f;
    if (t1 > epsilon && t2 > epsilon)
    {
        t = (t1 < t2) ? t1 : t2;
    }
    else if (t1 > epsilon)
    {
        t = t1;
    }
    else if (t2 > epsilon)
    {
        t = t2;
    }

    if (t <= epsilon)
    {
        return result;
    }

    result.hit = true;
    result.distance = t;
    result.point = add(ray.origin, mul(ray.direction, t));
    return result;
}

HitResult intersectRaySegment(
    const Ray& ray,
    const sf::Vector2f& p1,
    const sf::Vector2f& p2,
    float epsilon
)
{
    const sf::Vector2f s = sub(p2, p1);
    const float denom = cross(ray.direction, s);

    HitResult result;
    if (std::fabs(denom) <= 1e-8f)
    {
        return result;
    }

    const sf::Vector2f diff = sub(p1, ray.origin);
    const float t = cross(diff, s) / denom;
    const float u = cross(diff, ray.direction) / denom;
    const float uTolerance = 1e-6f;

    if (t > epsilon && u >= -uTolerance && u <= 1.0f + uTolerance)
    {
        result.hit = true;
        result.distance = t;
        result.point = add(ray.origin, mul(ray.direction, t));
    }

    return result;
}
}  // namespace rt
