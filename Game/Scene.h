#pragma once

#include <expected>
#include <memory>
#include <string>

namespace Enceladus
{
	class AssetManager;
	class InputSystem;
	class Renderer;

	class Scene
	{
	public:
		virtual ~Scene() = default;

		virtual std::expected<void, std::string> Initialize(AssetManager& assetManager) = 0; 
		virtual std::unique_ptr<Scene> Update(InputSystem& inputSystem, float deltaTime) = 0;
		virtual void Render(Renderer& renderer) = 0;
	};
}