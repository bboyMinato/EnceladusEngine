#include "pch.h"
#include "AssetManager.h"
#include "GameplayScene.h"
#include "MainMenuScene.h"
#include "Renderer.h"
#include "../Core/Input/InputSystem.h"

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
        m_appContext.logger.LogInfo(std::string("Loaded background texture: ") + texturePath);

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
            renderer.RenderTextureCover(*m_texture, 0.0f, 0.0f, static_cast<float>(m_appContext.windowSettings.virtualWidth),
                                                                static_cast<float>(m_appContext.windowSettings.virtualHeight));
        }
    }
}