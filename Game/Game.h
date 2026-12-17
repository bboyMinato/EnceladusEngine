#pragma once
#include <expected>
#include <string>
#include "../Application/AppContext.h"
#include "../Application/Input/InputSystem.h"

namespace Enceladus
{
	class AssetManager;
	class Renderer;
	class Texture;

	class Game
	{
	public:
		explicit Game(const AppContext& appContext);
		~Game();

		Game(const Game&) = delete;
		Game& operator=(const Game&) = delete;

		std::expected<void, std::string> Initialize(AssetManager& assetManager);
		void Update(InputSystem& inputSystem, float deltaTime);
		void Render(Renderer& renderer);

	private:
		Texture* m_texture{ nullptr };
		AppContext m_appContext;
	};
}