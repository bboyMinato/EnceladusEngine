#include "pch.h"
#include "GameplayScene.h"
#include "AssetManager.h"
#include "MainMenuScene.h"
#include "Renderer.h"
#include "../Core/Input/InputSystem.h"
#include <TransformComponent.h>
#include <SpriteComponent.h>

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
		m_appContext.logger.LogInfo(std::string("Loaded background texture: ") + texturePath);
	
		auto player = m_world.CreateEntity();
		if (!player)
		{
			return std::unexpected(player.error());
		}

		TransformComponent playerTransform{ 100.0f, 100.0f };
		if (auto result = m_world.AddComponent(*player, playerTransform); !result)
		{
			return std::unexpected(result.error());
		}

		auto playerTextureResult = assetManager.LoadTexture("player_texture", "Resources/sprites/pickup_sprite.png");
		if (!playerTextureResult)
		{
			return std::unexpected(playerTextureResult.error());
		}

		SpriteComponent playerSprite{ *playerTextureResult, 64.0f, 64.0f };

		if (auto result = m_world.AddComponent(*player, playerSprite); !result)
		{
			return std::unexpected(result.error());
		}

		m_playerEntity = *player;

		return {};
	}
	
	std::unique_ptr<Scene> GameplayScene::Update(InputSystem& inputSystem, float deltaTime)
	{
		TransformComponent* transform = m_world.GetComponent<TransformComponent>(m_playerEntity);

		if (inputSystem.WasKeyPressed(Key::Escape))
		{
			return std::make_unique<MainMenuScene>(m_appContext);
		}

		if (transform)
		{
			if (inputSystem.IsKeyPressed(Key::W))
			{
				transform->y -= 100.0f * deltaTime;
			}
			if (inputSystem.IsKeyPressed(Key::S))
			{
				transform->y += 100.0f * deltaTime;
			}
			if (inputSystem.IsKeyPressed(Key::A))
			{
				transform->x -= 100.0f * deltaTime;
			}
			if (inputSystem.IsKeyPressed(Key::D))
			{
				transform->x += 100.0f * deltaTime;
			}
		}
		
		return nullptr;
	}
	
	void GameplayScene::Render(Renderer& renderer)
	{
		if (m_texture)
		{
			renderer.RenderTextureCover(*m_texture, 0.0f, 0.0f, static_cast<float>(m_appContext.windowSettings.virtualWidth),
																static_cast<float>(m_appContext.windowSettings.virtualHeight));
		}

		TransformComponent* transform = m_world.GetComponent<TransformComponent>(m_playerEntity);
		SpriteComponent* sprite = m_world.GetComponent<SpriteComponent>(m_playerEntity);

		if (transform && sprite && sprite->texture)
		{
			renderer.RenderTexture(
				*sprite->texture,
				transform->x,
				transform->y,
				sprite->width,
				sprite->height
			);
		}
	}
}