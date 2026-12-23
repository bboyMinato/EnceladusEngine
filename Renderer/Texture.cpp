#include "pch.h"
#include "Texture.h"
#include "Renderer.h"
#include <SDL3_image/SDL_image.h>

namespace Enceladus
{
	Texture::~Texture()
	{
		SDL_DestroyTexture(m_texture);
	}

    std::expected<TextureSize, std::string> Texture::GetSize() const
    {
        TextureSize size{};

        if (!SDL_GetTextureSize(m_texture, &size.width, &size.height))
        {
            return std::unexpected(
                "Failed to get texture size: " + std::string(SDL_GetError()));
        }

        return size;
    }
}