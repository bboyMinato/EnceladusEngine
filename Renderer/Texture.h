#pragma once
#include <memory>
#include <string>

struct SDL_Window;
struct SDL_Renderer;
struct SDL_Texture;

namespace Enceladus
{
	class Renderer;

	class Texture
	{
	public:
		~Texture();

		Texture(const Texture&) = delete;
		Texture& operator=(const Texture&) = delete;

	private:
		friend class Renderer;

		explicit Texture(SDL_Texture* texture) : m_texture(texture) {}
		
		SDL_Texture* m_texture{ nullptr };
	};
}