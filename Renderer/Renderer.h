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

	struct Rect 
	{
		float x{};
		float y{};
		float width{};
		float height{};
	};

	class Renderer
	{
	public:
		Renderer() = default;
		~Renderer();
		
		Renderer(const Renderer&) = delete;
		Renderer& operator=(const Renderer&) = delete;
		
		std::expected<bool, std::string> Initialize(SDL_Window* window, int virtualWidth, int virtualHeight);
		void RenderTexture(const Texture& texture, float x, float y);
		void RenderTexture(const Texture& texture, float x, float y, float width, float height);
		void RenderTexture(const Texture& texture, const Rect& sourceRect, const Rect& destRect);
		void RenderTextureCover(const Texture& texture, float x, float y, float width, float height);

		void BeginFrame();
		void EndFrame();
		
	private:
		friend class AssetManager;

		SDL_Renderer* m_renderer{ nullptr };

		std::expected<std::unique_ptr<Texture>, std::string> LoadTexture(const std::string& filePath);
	};
}