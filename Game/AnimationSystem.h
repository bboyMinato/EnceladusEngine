#pragma once

#include <Entity.h>
#include <expected>
#include <string>

namespace Enceladus
{
    class World;

    class AnimationSystem
    {
    public:
        [[nodiscard]] static std::expected<void, std::string> Update(World& world, Entity entity, float deltaTime);
    };
}