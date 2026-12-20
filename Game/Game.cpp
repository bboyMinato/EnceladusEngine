// Game.cpp : Defines the functions for the static library.
//

#include "pch.h"
#include "AssetManager.h"
#include "Game.h"
#include "MainMenuScene.h"
#include "Renderer.h"
#include "Scene.h"
#include "framework.h"

#include <print>

namespace Enceladus
{
	Game::Game(const AppContext& appContext)
		: m_appContext(appContext)
	{
	}

	Game::~Game()
	{
	}

	std::expected<void, std::string> Game::Initialize(AssetManager& assetManager)
	{
		return m_sceneManager.ChangeScene(std::make_unique<MainMenuScene>(m_appContext), assetManager);
	}

	void Game::Update(InputSystem& inputSystem, float deltaTime, AssetManager& assetManager)
	{
		if (auto result = m_sceneManager.Update(inputSystem, deltaTime, assetManager); !result)
		{
			m_appContext.logger.LogError("Scene update failed: " + result.error());
		}
	}

	void Game::Render(Renderer& renderer)
	{
		m_sceneManager.Render(renderer);
	}	
}