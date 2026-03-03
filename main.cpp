#include <algorithm>
#include <cmath>
#include <cstdint>
#include <optional>
#include <SFML/Graphics.hpp>
#include "RayTracer.h"
#include "Scene.h"

namespace
{
const sf::Color White(255, 255, 255);
const sf::Color Blue(80, 80, 255);
const sf::Color Red(255, 80, 80);
const sf::Color Yellow(255, 255, 90);
const sf::Color Purple(255, 90, 255);
const sf::Color Orange(255, 150, 70);
const sf::Color Green(80, 200, 55);

sf::Vector2f add(const sf::Vector2f& a, const sf::Vector2f& b)
{
    return sf::Vector2f(a.x + b.x, a.y + b.y);
}

sf::Vector2f sub(const sf::Vector2f& a, const sf::Vector2f& b)
{
    return sf::Vector2f(a.x - b.x, a.y - b.y);
}

sf::Vector2f mul(const sf::Vector2f& v, float scalar)
{
    return sf::Vector2f(v.x * scalar, v.y * scalar);
}

float dot(const sf::Vector2f& a, const sf::Vector2f& b)
{
    return a.x * b.x + a.y * b.y;
}

float length(const sf::Vector2f& v)
{
    return std::sqrt(dot(v, v));
}

sf::Vector2f normalize(const sf::Vector2f& v)
{
    const float len = length(v);
    if (len <= 1e-8f)
    {
        return sf::Vector2f(0.0f, 0.0f);
    }
    return sf::Vector2f(v.x / len, v.y / len);
}

sf::Vector2f reflect(const sf::Vector2f& direction, const sf::Vector2f& normal)
{
    return sub(direction, mul(normal, 2.0f * dot(direction, normal)));
}

sf::Color blendHalf(const sf::Color& leftColor, const sf::Color& rightColor)
{
    return sf::Color(
        static_cast<std::uint8_t>((static_cast<int>(leftColor.r) + static_cast<int>(rightColor.r)) / 2),
        static_cast<std::uint8_t>((static_cast<int>(leftColor.g) + static_cast<int>(rightColor.g)) / 2),
        static_cast<std::uint8_t>((static_cast<int>(leftColor.b) + static_cast<int>(rightColor.b)) / 2),
        255
    );
}

std::uint8_t alphaFromDistance(float distance, float decayFactor)
{
    const float alpha = 255.0f * std::exp(-decayFactor * distance);
    const float clampedAlpha = std::clamp(alpha, 0.0f, 255.0f);
    return static_cast<std::uint8_t>(clampedAlpha);
}

sf::Color colorWithAlpha(const sf::Color& color, std::uint8_t alpha)
{
    return sf::Color(color.r, color.g, color.b, alpha);
}

sf::Color objectColorFromHit
(
    const rt::Scene& scene, 
    const rt::HitResult& hit, 
    std::size_t customWallCount
)
{
    if (hit.hitType == 0)
    {
        return Red;
    }

    if (hit.hitType == 1)
    {
        if (hit.hitObjectIndex >= 0 && static_cast<std::size_t>(hit.hitObjectIndex) < customWallCount)
        {
            return Yellow;
        }
        return Blue;
    }

    (void)scene;
    return White;
}

sf::Vector2f hitNormalFromScene
(
    const rt::Scene& scene, 
    const rt::HitResult& hit, 
    const sf::Vector2f& incomingDirection
)
{
    if (hit.hitType == 0)
    {
        if (hit.hitObjectIndex >= 0 && static_cast<std::size_t>(hit.hitObjectIndex) < scene.circles().size())
        {
            const rt::CircleObject& circle = scene.circles()[static_cast<std::size_t>(hit.hitObjectIndex)];
            sf::Vector2f normal = normalize(sub(hit.point, circle.center));
            if (dot(normal, incomingDirection) > 0.0f)
            {
                normal = mul(normal, -1.0f);
            }
            return normal;
        }
    }
    else if (hit.hitType == 1)
    {
        if (hit.hitObjectIndex >= 0 && static_cast<std::size_t>(hit.hitObjectIndex) < scene.walls().size())
        {
            const rt::SegmentWall& wall = scene.walls()[static_cast<std::size_t>(hit.hitObjectIndex)];
            sf::Vector2f wallDirection = sub(wall.p2, wall.p1);
            sf::Vector2f normal = normalize(sf::Vector2f(-wallDirection.y, wallDirection.x));
            if (dot(normal, incomingDirection) > 0.0f)
            {
                normal = mul(normal, -1.0f);
            }
            return normal;
        }
    }

    return sf::Vector2f(0.0f, 0.0f);
}
}  // namespace

int main()
{
    const unsigned int windowWidth = 1280;
    const unsigned int windowHeight = 720;
    sf::RenderWindow window(sf::VideoMode(sf::Vector2u(windowWidth, windowHeight)), "2D Ray Tracing");
    window.setFramerateLimit(60);

    rt::Scene scene;
    scene.addCircle({sf::Vector2f(420.0f, 360.0f), 95.0f});
    scene.addCircle({sf::Vector2f(860.0f, 290.0f), 80.0f});

    scene.addWall({sf::Vector2f(230.0f, 140.0f), sf::Vector2f(1080.0f, 170.0f)});
    scene.addWall({sf::Vector2f(250.0f, 620.0f), sf::Vector2f(1030.0f, 560.0f)});
    scene.addWall({sf::Vector2f(150.0f, 230.0f), sf::Vector2f(270.0f, 540.0f)});
    scene.addWall({sf::Vector2f(1100.0f, 230.0f), sf::Vector2f(990.0f, 560.0f)});

    const std::size_t customWallCount = scene.walls().size();
    scene.addBoundaryWalls(static_cast<float>(windowWidth), static_cast<float>(windowHeight));

    rt::RayTracer rayTracer;
    rayTracer.setMode(rt::ComputeMode::SingleThread);
    rayTracer.setNumRays(3600);

    sf::Vector2f lightPosition(640.0f, 360.0f);
    constexpr int maxReflections = 2;
    constexpr float rayOffset = 0.1f;
    constexpr float twoPi = 6.2831853071795864769f;
    constexpr float lineThickness = 5.0f;
    constexpr float alphaDecayFactor = 0.0060f;
    constexpr float reflectionAlphaFactor = 0.7f;

    while (window.isOpen())
    {
        while (const std::optional<sf::Event> event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }

            if (const sf::Event::KeyPressed* keyPressed = event->getIf<sf::Event::KeyPressed>())
            {
                if (keyPressed->code == sf::Keyboard::Key::Escape)
                {
                    window.close();
                }
            }
        }

        const sf::Vector2i mousePixel = sf::Mouse::getPosition(window);
        lightPosition = window.mapPixelToCoords(mousePixel);

        const std::vector<rt::HitResult>& primaryHits = rayTracer.castRays(scene, lightPosition);
        std::vector<sf::RectangleShape> raySegments;

        const std::size_t rayCount = rayTracer.numRays();
        const float rayCountFloat = static_cast<float>(rayCount);
        for (std::size_t i = 0; i < rayCount; ++i)
        {
            const float angle = twoPi * static_cast<float>(i) / rayCountFloat;
            sf::Vector2f currentDirection(std::cos(angle), std::sin(angle));
            sf::Vector2f currentOrigin = lightPosition;
            sf::Color currentColor = White;
            float cumulativeDistance = 0.0f;

            rt::HitResult hit = primaryHits[i];
            for (int bounceIndex = 0; bounceIndex <= maxReflections; ++bounceIndex)
            {
                if (!hit.hit)
                {
                    break;
                }

                const sf::Color objectColor = objectColorFromHit(scene, hit, customWallCount);
                if (bounceIndex == 0)
                {
                    currentColor = objectColor;
                }
                else
                {
                    currentColor = blendHalf(currentColor, objectColor);
                }

                const float segmentDistance = length(sub(hit.point, currentOrigin));
                const std::uint8_t startAlpha = alphaFromDistance(cumulativeDistance, alphaDecayFactor);
                const std::uint8_t endAlpha = alphaFromDistance(cumulativeDistance + segmentDistance, alphaDecayFactor);
                const std::uint8_t averageAlpha = static_cast<std::uint8_t>(
                    (static_cast<int>(startAlpha) + static_cast<int>(endAlpha)) / 2
                );
                const float bounceAlphaScale = std::pow(reflectionAlphaFactor, static_cast<float>(bounceIndex));
                const std::uint8_t reflectedAlpha = static_cast<std::uint8_t>(
                    std::clamp(
                        static_cast<float>(averageAlpha) * bounceAlphaScale,
                        0.0f,
                        255.0f
                    )
                );
                const sf::Color segmentColor = colorWithAlpha(currentColor, reflectedAlpha);
                const sf::Vector2f segment = sub(hit.point, currentOrigin);
                const float segmentLengthForDraw = length(segment);
                if (segmentLengthForDraw > 1e-6f)
                {
                    const float angleRadians = std::atan2(segment.y, segment.x);
                    const float angleDegrees = angleRadians * 57.29577951308232f;

                    sf::RectangleShape segmentShape(sf::Vector2f(segmentLengthForDraw, lineThickness));
                    segmentShape.setFillColor(segmentColor);
                    segmentShape.setOrigin(sf::Vector2f(0.0f, lineThickness * 0.5f));
                    segmentShape.setPosition(currentOrigin);
                    segmentShape.setRotation(sf::degrees(angleDegrees));
                    raySegments.push_back(segmentShape);
                }
                cumulativeDistance += segmentDistance;

                if (bounceIndex == maxReflections)
                {
                    break;
                }

                const sf::Vector2f normal = hitNormalFromScene(scene, hit, currentDirection);
                if (length(normal) <= 1e-8f)
                {
                    break;
                }

                currentDirection = normalize(reflect(currentDirection, normal));
                currentOrigin = add(hit.point, mul(currentDirection, rayOffset));
                hit = scene.closestIntersection({currentOrigin, currentDirection});
            }
        }

        window.clear(sf::Color(20, 20, 20));

        for (std::size_t wallIndex = 0; wallIndex < scene.walls().size(); ++wallIndex)
        {
            const rt::SegmentWall& wall = scene.walls()[wallIndex];
            const bool isCustomWall = wallIndex < customWallCount;
            const sf::Color wallColor = isCustomWall ? Yellow : Blue;
            const sf::Vector2f wallSegment = sub(wall.p2, wall.p1);
            const float wallLength = length(wallSegment);
            if (wallLength > 1e-6f)
            {
                const float angleRadians = std::atan2(wallSegment.y, wallSegment.x);
                const float angleDegrees = angleRadians * 57.29577951308232f;

                sf::RectangleShape wallShape(sf::Vector2f(wallLength, lineThickness));
                wallShape.setFillColor(wallColor);
                wallShape.setOrigin(sf::Vector2f(0.0f, lineThickness * 0.5f));
                wallShape.setPosition(wall.p1);
                wallShape.setRotation(sf::degrees(angleDegrees));
                window.draw(wallShape);
            }
        }

        for (const rt::CircleObject& circle : scene.circles())
        {
            sf::CircleShape circleShape(circle.radius);
            circleShape.setFillColor(Red);
            circleShape.setOutlineColor(Red);
            circleShape.setOutlineThickness(0.0f);
            circleShape.setPosition(sf::Vector2f(circle.center.x - circle.radius, circle.center.y - circle.radius));
            window.draw(circleShape);
        }

        sf::CircleShape lightShape(4.0f);
        lightShape.setFillColor(White);
        lightShape.setPosition(sf::Vector2f(lightPosition.x - 4.0f, lightPosition.y - 4.0f));
        for (const sf::RectangleShape& raySegmentShape : raySegments)
        {
            window.draw(raySegmentShape);
        }
        window.draw(lightShape);
        window.display();
    }

    (void)Purple;
    (void)Orange;
    (void)Green;
    return 0;
}
