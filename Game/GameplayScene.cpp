#include "pch.h"
#include "AnimationSystem.h"
#include "AssetManager.h"
#include "GameplayScene.h"
#include "MainMenuScene.h"
#include "MovementSystem.h"
#include "RenderSystem.h"
#include "Renderer.h"
#include <AnimationComponent.h>
#include <Input/InputSystem.h>
#include <MovementComponent.h>
#include <SpriteComponent.h>
#include <TransformComponent.h>

namespace Enceladus
{
	GameplayScene::GameplayScene(const AppContext& appContext)
		: m_appContext(appContext)
	{
	}

	std::expected<void, std::string> GameplayScene::Initialize(AssetManager& assetManager)
	{
		constexpr const char* texturePath = "Resources/backgrounds/Enceladus_background.png";
		
		auto textureResult = assetManager.LoadTexture("enceladus1_background", texturePath);
		if (!textureResult)
		{
			return std::unexpected(textureResult.error());
		}
		
		m_texture = *textureResult;
	
		auto player = m_world.CreateEntity();
		if (!player)
		{
			return std::unexpected(player.error());
		}

		TransformComponent playerTransform{ .position = { 500.0f, 500.0f } };
		if (auto result = m_world.AddComponent(*player, playerTransform); !result)
		{
			return std::unexpected(result.error());
		}

		auto playerTextureResult = assetManager.LoadTexture("player_texture", "Resources/sprites/witch_idle.png");
		if (!playerTextureResult)
		{
			return std::unexpected(playerTextureResult.error());
		}

		SpriteComponent playerSprite{ *playerTextureResult, 480.0f, 480.0f };

		if (auto result = m_world.AddComponent(*player, playerSprite); !result)
		{
			return std::unexpected(result.error());
		}

		if (auto result = m_world.AddComponent(*player, MovementComponent{}); !result)
		{
			return std::unexpected(result.error());
		}

		AnimationComponent playerAnimation
		{ 
			.frameWidth = 480,
			.frameHeight = 480,
			.columns = 5,
			.firstFrame = 0, 
			.frameCount = 14,
			.currentFrame = 0
		};

		if (auto result = m_world.AddComponent(*player, playerAnimation); !result)
		{
			return std::unexpected(result.error());
		}

		m_playerEntity = *player;
				
		return {};
	}
	
	std::unique_ptr<Scene> GameplayScene::Update(InputSystem& inputSystem, float deltaTime)
	{
		if (inputSystem.WasKeyPressed(Key::Escape))
		{
			return std::make_unique<MainMenuScene>(m_appContext);
		}

		MovementSystem::Update(m_world, m_playerEntity, inputSystem, deltaTime);
		
		if (auto result = AnimationSystem::Update(m_world, m_playerEntity, deltaTime); !result)
		{
			m_appContext.logger.LogError(result.error());
		}

		return nullptr;
	}
	
	void GameplayScene::Render(Renderer& renderer)
	{
		RenderSystem::RenderBackground(renderer, m_texture, static_cast<float>(m_appContext.windowSettings.virtualWidth),
															static_cast<float>(m_appContext.windowSettings.virtualHeight));
	
		RenderSystem::RenderEntitySprites(m_world, renderer);
	}
}