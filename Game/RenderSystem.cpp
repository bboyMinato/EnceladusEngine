#include "pch.h"
#include "RenderSystem.h"
#include <AnimationComponent.h>
#include <Renderer.h>
#include <SpriteComponent.h>
#include <Texture.h>
#include <TransformComponent.h>
#include <World.h>
#include <cstdint>

namespace Enceladus
{
    void RenderSystem::RenderBackground(Renderer& renderer, const Texture* texture, float width, float height)
    {
        if (!texture)
        {
            return;
        }

        renderer.RenderTextureCover(*texture, 0.0f, 0.0f, width, height);
    }

    void RenderSystem::RenderEntitySprites(const World& world, Renderer& renderer)
    {
        world.ForEach<TransformComponent, SpriteComponent>(
            [&](Entity entity, const TransformComponent& transform,
                const SpriteComponent& sprite)
            {
                if (!sprite.texture)
                {
                    return;
                }

                const auto* animation = world.GetComponent<AnimationComponent>(entity);

                if (!animation)
                {
                    renderer.RenderTexture(
                        *sprite.texture,
                        transform.position.x,
                        transform.position.y,
                        sprite.width,
                        sprite.height);

                    return;
                }

                const std::uint64_t frame = std::uint64_t{ animation->firstFrame } + animation->currentFrame;

                const Rect source
                {
                    static_cast<float>((frame % animation->columns) * std::uint64_t{ animation->frameWidth }),
                    static_cast<float>((frame / animation->columns) * static_cast<double>(animation->frameHeight)),
                    static_cast<float>(animation->frameWidth),
                    static_cast<float>(animation->frameHeight)
                };

                const Rect destination
                {
                    transform.position.x, 
                    transform.position.y,
                    sprite.width, 
                    sprite.height
                };

                renderer.RenderTexture(*sprite.texture, source, destination);            
            });
    }
}