#pragma once

#include <cstdint>

namespace Enceladus
{
    struct AnimationComponent
    {
        std::uint32_t frameWidth{ 1 };
        std::uint32_t frameHeight{ 1 };
        std::uint32_t columns{ 1 };

        std::uint32_t firstFrame{ 0 };
        std::uint32_t frameCount{ 1 };
        std::uint32_t currentFrame{ 0 }; // Relative to firstFrame.

        float frameDuration{ 0.1f };
        float elapsedTime{ 0.0f };
    };
}