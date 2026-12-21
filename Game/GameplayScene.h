#pragma once

#include "Scene.h"
#include "../Application/AppContext.h"
#include "../Core/World.h"

namespace Enceladus
{
	class Texture;

	class GameplayScene : public Scene
	{
	public:
		explicit GameplayScene(const AppContext& appContext);

		std::expected<void, std::string> Initialize(AssetManager& assetManager) override;
		std::unique_ptr<Scene> Update(InputSystem& inputSystem, float deltaTime) override;
		void Render(Renderer& renderer) override;
	
	private:
		AppContext m_appContext;
		Texture* m_texture{ nullptr }; // Owned by asset manager

		World m_world;
		Entity m_playerEntity{ 0 };	
	};
}