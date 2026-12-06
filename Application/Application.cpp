// Application.cpp : Defines the functions for the static library.
//

#include "pch.h"
#include "framework.h"
#include "Application.h"
#include "Renderer.h"
#include "AssetManager.h"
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
		if (auto result = m_renderer->Initialize(m_window); !result)
		{
			std::string error = std::format("Failed to initialize Renderer: {}", result.error());

            Shutdown();
			return std::unexpected(error);
		}

		m_assetManager = std::make_unique<AssetManager>(*m_renderer);
        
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

			// TODO: Calculate delta time and update your game logic here

			m_renderer->BeginFrame();

			// TODO Render your scene here

			m_renderer->EndFrame();
        }

        return std::expected<void, std::string>();
    }

    void Application::Shutdown()
    {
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