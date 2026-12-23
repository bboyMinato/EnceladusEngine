#include "pch.h"
#include "RenderSystem.h"
#include "Renderer.h"
#include "../Core/World.h"
#include "../Core/TransformComponent.h"
#include "../Core/SpriteComponent.h"
#include "../Renderer/Texture.h"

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
            [&renderer](Entity /*entity*/, const TransformComponent& transform,
                const SpriteComponent& sprite)
            {
                if (sprite.texture)
                {
                    renderer.RenderTexture(
                        *sprite.texture,
                        transform.position.x,
                        transform.position.y,
                        sprite.width,
                        sprite.height);
                }
            });
    }
}