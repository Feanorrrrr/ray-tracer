#include "RayTracer.h"

#include <cmath>

namespace rt
{
void RayTracer::setMode(ComputeMode mode)
{
    mode_ = mode;
}

void RayTracer::setNumThreads(std::size_t numThreads)
{
    numThreads_ = numThreads;
}

void RayTracer::setNumRays(std::size_t numRays)
{
    numRays_ = numRays;
}

ComputeMode RayTracer::mode() const
{
    return mode_;
}

std::size_t RayTracer::numThreads() const
{
    return numThreads_;
}

std::size_t RayTracer::numRays() const
{
    return numRays_;
}

const std::vector<HitResult>& RayTracer::castRays(
    const Scene& scene,
    const sf::Vector2f& lightPos
)
{
    if (mode_ != ComputeMode::SingleThread)
    {
        // TODO: add std::thread and OpenMP implementations.
        results_.clear();
        return results_;
    }

    results_.resize(numRays_);
    if (numRays_ == 0)
    {
        return results_;
    }

    constexpr float twoPi = 6.2831853071795864769f;
    const float numRaysFloat = static_cast<float>(numRays_);

    for (std::size_t i = 0; i < numRays_; ++i)
    {
        const float angle = twoPi * static_cast<float>(i) / numRaysFloat;
        const sf::Vector2f direction(std::cos(angle), std::sin(angle));
        const Ray ray{lightPos, direction};
        results_[i] = scene.closestIntersection(ray);
    }

    return results_;
}

}  // namespace rt
