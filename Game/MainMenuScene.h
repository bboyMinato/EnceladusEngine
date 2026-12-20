#pragma once

#include "Scene.h"
#include "../Application/AppContext.h"

namespace Enceladus
{
	class Texture;

	class MainMenuScene : public Scene
	{
	public:
		explicit MainMenuScene(const AppContext& appContext);
		
		std::expected<void, std::string> Initialize(AssetManager& assetManager) override;
		std::unique_ptr<Scene> Update(InputSystem& inputSystem, float deltaTime) override;
		void Render(Renderer& renderer) override;

	private:
		AppContext m_appContext;
		Texture* m_texture{ nullptr }; // Owned by asset manager
	};
}