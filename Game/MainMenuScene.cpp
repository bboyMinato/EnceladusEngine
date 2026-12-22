#include "pch.h"
#include "../Core/Input/InputSystem.h"
#include "AssetManager.h"
#include "GameplayScene.h"
#include "MainMenuScene.h"
#include "RenderSystem.h"
#include "Renderer.h"

namespace Enceladus
{
    MainMenuScene::MainMenuScene(const AppContext& appContext)
        : m_appContext(appContext)
    {
    }

    std::expected<void, std::string> MainMenuScene::Initialize(AssetManager& assetManager)
    {
        constexpr const char* texturePath = "Resources/backgrounds/test_background.jpg";

        auto textureResult = assetManager.LoadTexture("enceladus_background", texturePath);
        if (!textureResult)
        {
            return std::unexpected(textureResult.error());
        }

        m_texture = *textureResult;

        return {};
    }

    std::unique_ptr<Scene> MainMenuScene::Update(InputSystem& inputSystem, float /*deltaTime*/)
    {
        if (inputSystem.WasKeyPressed(Key::Enter))
        {
            return std::make_unique<GameplayScene>(m_appContext);
        }

        return nullptr;
    }

    void MainMenuScene::Render(Renderer& renderer)
    {
        if (m_texture)
        {
            RenderSystem::RenderBackground(renderer, m_texture, static_cast<float>(m_appContext.windowSettings.virtualWidth),
                                                                static_cast<float>(m_appContext.windowSettings.virtualHeight));
        }
    }
}