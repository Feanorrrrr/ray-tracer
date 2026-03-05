#include "RayTracer.h"
#include <algorithm>
#include <cmath>
#include <thread>
#include <omp.h>

namespace rt
{
void RayTracer::setMode(ComputeMode mode)
{
    mode_ = mode;
}

void RayTracer::setNumThreads(std::size_t numThreads)
{
    numThreads_ = std::max<std::size_t>(1, numThreads);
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
    results_.resize(numRays_);
    if (numRays_ == 0)
    {
        return results_;
    }

    constexpr float twoPi = 6.2831853071795864769f;
    const float numRaysFloat = static_cast<float>(numRays_);
    const std::size_t effectiveThreadCount = std::max<std::size_t>(1, std::min(numThreads_, numRays_));

    auto castRayRange = [&](std::size_t startIndex, std::size_t endIndex)
    {
        for (std::size_t rayIndex = startIndex; rayIndex < endIndex; ++rayIndex)
        {
            const float angle = twoPi * static_cast<float>(rayIndex) / numRaysFloat;
            const sf::Vector2f direction(std::cos(angle), std::sin(angle));
            const Ray ray{lightPos, direction};
            results_[rayIndex] = scene.closestIntersection(ray);
        }
    };

    if (mode_ == ComputeMode::SingleThread)
    {
        castRayRange(0, numRays_);
        return results_;
    }

    if (mode_ == ComputeMode::StdThread)
    {
        std::vector<std::thread> workers;
        workers.reserve(effectiveThreadCount);

        const std::size_t baseChunkSize = numRays_ / effectiveThreadCount;
        const std::size_t remainderCount = numRays_ % effectiveThreadCount;
        std::size_t currentStart = 0;

        for (std::size_t workerIndex = 0; workerIndex < effectiveThreadCount; ++workerIndex)
        {
            const std::size_t extra = (workerIndex < remainderCount) ? 1 : 0;
            const std::size_t currentEnd = currentStart + baseChunkSize + extra;
            workers.emplace_back(castRayRange, currentStart, currentEnd);
            currentStart = currentEnd;
        }

        for (std::thread& worker : workers)
        {
            worker.join();
        }

        return results_;
    }

    if (mode_ == ComputeMode::OpenMP)
    {
        omp_set_num_threads(static_cast<int>(effectiveThreadCount));
        #pragma omp parallel for schedule(static)
        for (int rayIndex = 0; rayIndex < static_cast<int>(numRays_); ++rayIndex)
        {
            const float angle = twoPi * static_cast<float>(rayIndex) / numRaysFloat;
            const sf::Vector2f direction(std::cos(angle), std::sin(angle));
            const Ray ray{lightPos, direction};
            results_[static_cast<std::size_t>(rayIndex)] = scene.closestIntersection(ray);
        }

        return results_;
    }

    castRayRange(0, numRays_);
    return results_;
}
}  // namespace rt

