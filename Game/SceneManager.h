#pragma once
#include <expected>
#include <memory>
#include <string>

namespace Enceladus
{
	class AssetManager;
	class InputSystem;
	class Renderer; 
	class Scene;

	class SceneManager
	{
	public:
		SceneManager();
		~SceneManager();

		std::expected<void, std::string> ChangeScene(std::unique_ptr<Scene> scene, AssetManager& assetManager);
		std::expected<void, std::string> Update(InputSystem& inputSystem, float deltaTime, AssetManager& assetManager);

		void Render(Renderer& renderer);

	private:
		std::unique_ptr<Scene> m_currentScene;
	};
}