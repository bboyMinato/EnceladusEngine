#pragma once
#include <expected>
#include <memory>
#include <string>
#include "SceneManager.h"
#include "../Application/AppContext.h"
#include "../Core/Input/InputSystem.h"

namespace Enceladus
{
	class AssetManager;
	class Renderer;

	class Game
	{
	public:
		explicit Game(const AppContext& appContext);
		~Game();

		Game(const Game&) = delete;
		Game& operator=(const Game&) = delete;

		std::expected<void, std::string> Initialize(AssetManager& assetManager);
		void Update(InputSystem& inputSystem, float deltaTime, AssetManager& assetManager);
		void Render(Renderer& renderer);

	private:
		AppContext m_appContext;
		SceneManager m_sceneManager;
	};
}