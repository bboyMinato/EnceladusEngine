#pragma once
#include "WindowSettings.h"
#include <string>
#include <memory>
#include <expected>
#include "AppContext.h"

struct SDL_Window;
struct SDL_Renderer;

namespace Enceladus
{
	class Renderer;
	class AssetManager;
	class Texture;
	class Game;

	class Application
	{
	public:
		Application();
		~Application();

		Application(const Application&) = delete;
		Application& operator=(const Application&) = delete;

		std::expected<bool, std::string> Initialize(const WindowSettings& settings, Logger& logger);
		std::expected<void, std::string> Run();

	private:
		void Shutdown();

	private:
		SDL_Window* m_window{ nullptr };
		std::unique_ptr<Renderer> m_renderer;
		std::unique_ptr<AssetManager> m_assetManager;
		WindowSettings m_windowSettings;
		FrameStats m_frameStats;

		std::unique_ptr<Game> m_game;
		bool m_isSDLInitialized{ false };
	};
}