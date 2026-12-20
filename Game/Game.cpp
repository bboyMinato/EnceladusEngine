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
		auto scene = std::make_unique<MainMenuScene>(m_appContext);

		if (auto result = scene->Initialize(assetManager); !result)
		{
			return std::unexpected(result.error());
		}

		m_currentScene = std::move(scene);

		return {};
	}

	void Game::Update(InputSystem& inputSystem, float deltaTime)
	{
		m_currentScene->Update(inputSystem, deltaTime);
	}

	void Game::Render(Renderer& renderer)
	{
		m_currentScene->Render(renderer);
	}	
}