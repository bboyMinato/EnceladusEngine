#include "pch.h"
#include "AnimationSystem.h"
#include <AnimationComponent.h>
#include <World.h>
#include <cmath>
#include <cstdint>

namespace Enceladus
{
    std::expected<void, std::string> AnimationSystem::Update(World& world, Entity entity, float deltaTime)
    {
        auto* animation = world.GetComponent<AnimationComponent>(entity);
        if (!animation)
        {
            return {}; // Static entity.
        }

        if (animation->frameCount == 0 ||
            animation->currentFrame >= animation->frameCount ||
            !std::isfinite(animation->frameDuration) ||
            animation->frameDuration <= 0.0f ||
            !std::isfinite(animation->elapsedTime) ||
            animation->elapsedTime < 0.0f ||
            !std::isfinite(deltaTime) || deltaTime < 0.0f)
        {
            return std::unexpected("Invalid animation timing or frame state.");
        }

        const double duration = animation->frameDuration;
        const double total = static_cast<double>(animation->elapsedTime) + deltaTime;
        const double framesElapsed = std::floor(total / duration);

        const auto steps = static_cast<std::uint32_t>(std::fmod(framesElapsed, static_cast<double>(animation->frameCount)));

        animation->currentFrame = static_cast<std::uint32_t>(
            (std::uint64_t{ animation->currentFrame } + steps) %
            animation->frameCount);

        animation->elapsedTime = static_cast<float>(std::fmod(total, duration));

        return {};
    }
}