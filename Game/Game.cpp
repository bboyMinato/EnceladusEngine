// Game.cpp : Defines the functions for the static library.
//

#include "pch.h"
#include "framework.h"
#include "Game.h"
#include "Renderer.h"
#include "AssetManager.h"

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
		auto textureResult = assetManager.LoadTexture("enceladus_background", "Resources/backgrounds/test_background.jpg");
		if (!textureResult)
		{
			return std::unexpected(textureResult.error());
		}

		auto test = assetManager.LoadTexture("enceladus_background", "Resources/backgrounds/Enceladus_background.png");

		m_texture = *textureResult;

		return {};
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