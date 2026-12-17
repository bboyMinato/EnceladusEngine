// Game.cpp : Defines the functions for the static library.
//

#include "pch.h"
#include "framework.h"
#include "Game.h"
#include "Renderer.h"
#include "AssetManager.h"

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
		constexpr const char* texturePath = "Resources/backgrounds/test_background.jpg";
		auto textureResult = assetManager.LoadTexture("enceladus_background", texturePath);
		if (!textureResult)
		{
			return std::unexpected(textureResult.error());
		}

		m_texture = *textureResult;

		m_appContext.logger.LogInfo(std::string("Loaded background texture: ") + texturePath);

		return {};
	}

	void Game::Update(InputSystem& inputSystem, float deltaTime)
	{
		
	}

	void Game::Render(Renderer& renderer)
	{
		if (m_texture)
		{
			renderer.RenderTextureCover(*m_texture, 0.0f, 0.0f, static_cast<float>(m_appContext.windowSettings.virtualWidth),
										static_cast<float>(m_appContext.windowSettings.virtualHeight));
		}
	}	
}