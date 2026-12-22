#pragma once

namespace Enceladus
{
    class Renderer;
    class World;
    class Texture;

    class RenderSystem
    {
    public:
        static void RenderBackground(Renderer& renderer, const Texture* texture, float width, float height);

        static void RenderEntitySprites(const World& world, Renderer& renderer);
    };
}