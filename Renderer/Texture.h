#pragma once
#include <expected>
#include <memory>
#include <string>

struct SDL_Window;
struct SDL_Renderer;
struct SDL_Texture;

namespace Enceladus
{
	class Renderer;

	struct TextureSize
	{
		float width{};
		float height{};
	};

	class Texture
	{
	public:
		~Texture();

		Texture(const Texture&) = delete;
		Texture& operator=(const Texture&) = delete;
		
		[[nodiscard]] std::expected<TextureSize, std::string> GetSize() const;

	private:
		friend class Renderer;

		explicit Texture(SDL_Texture* texture) : m_texture(texture) {}
		
		SDL_Texture* m_texture{ nullptr };
	};
}