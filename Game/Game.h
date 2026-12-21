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
		Game(const AppContext& appContext, AssetManager& assetManager);
		~Game();

		Game(const Game&) = delete;
		Game& operator=(const Game&) = delete;

		std::expected<void, std::string> Initialize();
		void Update(InputSystem& inputSystem, float deltaTime);
		void Render(Renderer& renderer);

	private:
		AppContext m_appContext;
		AssetManager& m_assetManager;
		SceneManager m_sceneManager;
	};
}