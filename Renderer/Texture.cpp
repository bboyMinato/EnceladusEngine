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
}