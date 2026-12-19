#pragma once
#include "AppContext.h"
#include "../Core/Input/InputSystem.h"
#include "WindowSettings.h"
#include <expected>
#include <memory>
#include <string>

struct SDL_Window;
struct SDL_Renderer;

namespace Enceladus
{
	class Renderer;
	class AssetManager;
	class Texture;
	class Game;
	class InputSystem;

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
		InputSystem m_inputSystem;

		std::unique_ptr<Game> m_game;
		bool m_isSDLInitialized{ false };
	};
}