#pragma once
#include <string>
#include <memory>
#include <expected>

struct SDL_Window;
struct SDL_Renderer;
struct SDL_Texture;

namespace Enceladus
{
	class Texture;
	class AssetManager;

	class Renderer
	{
	public:
		Renderer() = default;
		~Renderer();
		
		Renderer(const Renderer&) = delete;
		Renderer& operator=(const Renderer&) = delete;
		
		std::expected<bool, std::string> Initialize(SDL_Window* window);
		bool RenderFrame(const Texture& texture, std::string* errorMessage);

		void BeginFrame();
		void EndFrame();
		
	private:
		friend class AssetManager;

		SDL_Renderer* m_renderer{ nullptr };

		std::expected<std::unique_ptr<Texture>, std::string> LoadTexture(const std::string& filePath);
	};
}