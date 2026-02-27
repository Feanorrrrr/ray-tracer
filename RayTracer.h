#pragma once

#include <cstddef>
#include <vector>

#include <SFML/System/Vector2.hpp>

#include "Geometry.h"
#include "Scene.h"

namespace rt {

enum class ComputeMode {
    SingleThread = 1,
    StdThread = 2,
    OpenMP = 3
};

class RayTracer {
public:
    RayTracer() = default;

    void setMode(ComputeMode mode);
    void setNumThreads(std::size_t numThreads);
    void setNumRays(std::size_t numRays);

    ComputeMode mode() const;
    std::size_t numThreads() const;
    std::size_t numRays() const;

    const std::vector<HitResult>& castRays(
        const Scene& scene,
        const sf::Vector2f& lightPos
    );

private:
    ComputeMode mode_ = ComputeMode::SingleThread;
    std::size_t numThreads_ = 1;
    std::size_t numRays_ = 10800;
    std::vector<HitResult> results_;
};

}  // namespace rt
