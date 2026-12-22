#pragma once
#include "../Application/AppContext.h"
#include "SceneManager.h"
#include <Input/InputSystem.h>
#include <expected>
#include <memory>
#include <string>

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