// Application.cpp : Defines the functions for the static library.
//

#include "pch.h"
#include "framework.h"
#include "Application.h"
#include "Renderer.h"
#include "AssetManager.h"
#include "Game.h"
#include <SDL3/SDL.h>
#include <format>

namespace Enceladus
{
    Application::Application() = default;
    
    Application::~Application()
    {
        Shutdown();
    }

    std::expected<bool, std::string> Application::Initialize(const WindowSettings& settings)
    {
		if (m_isSDLInitialized)
		{
			return std::unexpected("SDL is already initialized.");
		}

        if (!SDL_Init(SDL_INIT_VIDEO))
        {
			return std::unexpected(std::string("Failed to initialize SDL: ") + SDL_GetError());
        }

        m_isSDLInitialized = true;

		m_windowSettings = settings;

        const SDL_WindowFlags windowFlags = SDL_WINDOW_RESIZABLE;

		m_window = SDL_CreateWindow(settings.title.c_str(), settings.width, settings.height, windowFlags);
        if (!m_window)
        {
			std::string error = std::format("Failed to create SDL window: {}", SDL_GetError());

            Shutdown();
			return std::unexpected(error);
        }

		std::string error;

		m_renderer = std::make_unique<Renderer>();
		if (auto result = m_renderer->Initialize(m_window, settings.virtualWidth, settings.virtualHeight); !result)
		{
			std::string error = std::format("Failed to initialize Renderer: {}", result.error());

            Shutdown();
			return std::unexpected(error);
		}

		m_assetManager = std::make_unique<AssetManager>(*m_renderer);
        
		AppContext appContext
		{ 
			.frameStats = m_frameStats, 
			.windowSettings = m_windowSettings 
		};

		m_game = std::make_unique<Game>(appContext);
		if (auto result = m_game->Initialize(*m_assetManager); !result)
		{
			Shutdown();

			return std::unexpected(result.error());
		}
		
        return std::expected<bool, std::string>(true);
    }

    std::expected<void, std::string> Application::Run()
    {
		if (!m_renderer)
		{
			return std::unexpected("Renderer is not initialized.");
		}

		bool isRunning = true;
        while (isRunning)
        {
			SDL_Event event;
            while (SDL_PollEvent(&event))
            {
				if (event.type == SDL_EVENT_QUIT)
				{
					isRunning = false;
				}
            }

			// TODO: Calculate delta time and update game logic

			m_renderer->BeginFrame();

			m_game->Render(*m_renderer);

			m_renderer->EndFrame();

			SDL_Delay(16); // Delay to limit frame rate (approx. 60 FPS)
        }

        return std::expected<void, std::string>();
    }

    void Application::Shutdown()
    {
		m_game.reset();
		m_assetManager.reset();
		m_renderer.reset();

		SDL_DestroyWindow(m_window);
		m_window = nullptr;

        if (m_isSDLInitialized)
        {
			SDL_Quit();
			m_isSDLInitialized = false;
        }
    }
}