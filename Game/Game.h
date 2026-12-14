#pragma once
#include <expected>
#include <string>

namespace Enceladus
{
	class AssetManager;
	class Renderer;
	class Texture;

	class Game
	{
	public:
		Game() = default;
		~Game();

		Game(const Game&) = delete;
		Game& operator=(const Game&) = delete;

		std::expected<void, std::string> Initialize(AssetManager& assetManager);
		void Render(Renderer& renderer, int virtualWidth, int virtualHeight);

	private:
		Texture* m_texture{ nullptr };
	};
}