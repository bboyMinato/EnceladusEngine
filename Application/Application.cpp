// Application.cpp : Defines the functions for the static library.
//

#include "pch.h"
#include "Application.h"
#include "AssetManager.h"
#include "Game.h"
#include "Renderer.h"
#include "framework.h"
#include "Input/SDLInput.h"
#include <SDL3/SDL.h>
#include <format>

namespace Enceladus
{
    Application::Application() = default;
    
    Application::~Application()
    {
        Shutdown();
    }

    std::expected<bool, std::string> Application::Initialize(const WindowSettings& settings, Logger& logger)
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

		m_window = SDL_CreateWindow(settings.title.c_str(), settings.width, settings.height, SDL_WINDOW_FULLSCREEN);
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
			.windowSettings = m_windowSettings,
			.logger = logger
		};

		m_game = std::make_unique<Game>(appContext);
		if (auto result = m_game->Initialize(*m_assetManager); !result)
		{
			Shutdown();
			return std::unexpected(result.error());
		}

        logger.LogInfo(std::format("Window and renderer initialized (requested window {}x{}, virtual {}x{}).",
            settings.width, settings.height, settings.virtualWidth, settings.virtualHeight));
		
        return std::expected<bool, std::string>(true);
    }

    std::expected<void, std::string> Application::Run()
    {
		if (!m_renderer)
		{
			return std::unexpected("Renderer is not initialized.");
		}

        constexpr Uint64 targetFrameTimeNs = 1'000'000'000ULL / 60;

        m_frameStats = {};
        Uint64 previousFrameStart = 0;
        double sampleSeconds = 0.0;
        unsigned int sampleFrames = 0;
        bool hasPreviousFrame = false;
        bool isRunning = true;

        while (isRunning)
        {
            const Uint64 frameStart = SDL_GetTicksNS();

            if (hasPreviousFrame)
            {
                const double deltaSeconds = static_cast<double>(frameStart - previousFrameStart) / 1'000'000'000.0;

                m_frameStats.deltaTime = static_cast<float>(deltaSeconds);
                sampleSeconds += deltaSeconds;
                ++sampleFrames;

                if (sampleSeconds >= 1.0)
                {
                    m_frameStats.fps = static_cast<float>(sampleFrames / sampleSeconds);
                    sampleSeconds = 0.0;
                    sampleFrames = 0;
                }
            }

            previousFrameStart = frameStart;
            hasPreviousFrame = true;

			m_inputSystem.BeginFrame();

            SDL_Event event;
            while (SDL_PollEvent(&event))
            {
                const bool fullscreenShortcut = event.type == SDL_EVENT_KEY_DOWN &&
                    event.key.key == SDLK_RETURN && (event.key.mod & SDL_KMOD_ALT);

                if (!fullscreenShortcut)
                {
                    if (auto result = HandleSDLInputEvent(m_inputSystem, event); !result)
                    {
                        return std::unexpected("Failed to process input: " + result.error());
                    }
                }

                if (event.type == SDL_EVENT_QUIT)
                {
                    isRunning = false;
                }
                else if (fullscreenShortcut && !event.key.repeat)
                {
                    const bool isFullscreen = (SDL_GetWindowFlags(m_window) & SDL_WINDOW_FULLSCREEN) != 0;

                    if (!SDL_SetWindowFullscreen(m_window, !isFullscreen))
                    {                        
                        return std::unexpected("Failed to toggle fullscreen: " + std::string(SDL_GetError()));
                    }
                }
            }

            if (!isRunning)
            {
                break;
            }

            m_game->Update(m_inputSystem, m_frameStats.deltaTime, *m_assetManager);

            m_renderer->BeginFrame();
            m_game->Render(*m_renderer);
            m_renderer->EndFrame();

            const Uint64 elapsed = SDL_GetTicksNS() - frameStart;
            if (elapsed < targetFrameTimeNs)
            {
                SDL_DelayPrecise(targetFrameTimeNs - elapsed);
            }
        }

        return {};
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