#include "RayTracer.h"

namespace rt {

void RayTracer::setMode(ComputeMode mode) {
    mode_ = mode;
}

void RayTracer::setNumThreads(std::size_t numThreads) {
    numThreads_ = numThreads;
}

void RayTracer::setNumRays(std::size_t numRays) {
    numRays_ = numRays;
}

ComputeMode RayTracer::mode() const {
    return mode_;
}

std::size_t RayTracer::numThreads() const {
    return numThreads_;
}

std::size_t RayTracer::numRays() const {
    return numRays_;
}

const std::vector<HitResult>& RayTracer::castRays(
    const Scene& scene,
    const sf::Vector2f& lightPos
) {
    (void)scene;
    (void)lightPos;
    // TODO: dispatch to SingleThread / StdThread / OpenMP ray casting.
    results_.clear();
    return results_;
}

}  // namespace rt
