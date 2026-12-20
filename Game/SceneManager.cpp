#include "pch.h"
#include "SceneManager.h"
#include "Scene.h"
#include <cassert>
#include <utility>

namespace Enceladus
{
	SceneManager::SceneManager() = default;
	SceneManager::~SceneManager() = default;

    std::expected<void, std::string> SceneManager::ChangeScene(std::unique_ptr<Scene> scene, AssetManager& assetManager)
    {
		if (!scene)
		{
			return std::unexpected("Scene is null");
		}

		if (auto result = scene->Initialize(assetManager); !result)
		{
			return std::unexpected(result.error());
		}

		m_currentScene = std::move(scene);

		return {};
    }
	std::expected<void, std::string> SceneManager::Update(InputSystem& inputSystem, float deltaTime, AssetManager& assetManager)
	{
		if (!m_currentScene)
		{
			return std::unexpected("No current scene set");
		}

		auto nextScene = m_currentScene->Update(inputSystem, deltaTime);
		if (nextScene)
		{
			return ChangeScene(std::move(nextScene), assetManager);
		}

		return {};
	}

	void SceneManager::Render(Renderer& renderer)
	{
		assert(m_currentScene && "A scene must be initialized before rendering.");
		m_currentScene->Render(renderer);
	}
}