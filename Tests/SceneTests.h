#pragma once

#include "../Game/GameplayScene.h"
#include "../Game/MainMenuScene.h"
#include "../Game/SceneManager.h"
#include "AssetManager.h"
#include "Input/InputSystem.h"
#include "Renderer.h"
#include <cstdlib>
#include <memory>
#include <print>
#include <utility>

namespace SceneTests
{
	struct State
	{
		int initialized{ 0 };
		int updated{ 0 };
		int rendered{ 0 };
		bool destroyed{ false };
		bool updating{ false };
		bool destroyedDuringUpdate{ false };
	};

	class TestScene : public Enceladus::Scene
	{
	public:
		explicit TestScene(State& state, bool fail = false) : m_state(state), m_fail(fail) {}
		~TestScene() override
		{
			m_state.destroyed = true;
			m_state.destroyedDuringUpdate = m_state.updating;
		}

		std::expected<void, std::string> Initialize(Enceladus::AssetManager&) override
		{
			++m_state.initialized;
			if (m_fail)
			{
				return std::unexpected("initialization failed");
			}
			return {};
		}

		std::unique_ptr<Scene> Update(Enceladus::InputSystem&, float) override
		{
			m_state.updating = true;
			++m_state.updated;
			auto next = std::move(nextScene);
			m_state.updating = false;
			return next;
		}

		void Render(Enceladus::Renderer&) override { ++m_state.rendered; }

		std::unique_ptr<Scene> nextScene;

	private:
		State& m_state;
		bool m_fail;
	};

	inline int Run()
	{
		using namespace Enceladus;
		Renderer renderer;
		AssetManager assets(renderer);
		InputSystem input;
		State first, failed, second;
		{
			SceneManager manager;
			if (manager.Update(input, 0.1f, assets) || manager.ChangeScene(nullptr, assets))
			{
				std::print("Missing or null scene was accepted.\n");
				return EXIT_FAILURE;
			}

			auto initial = std::make_unique<TestScene>(first);
			auto* active = initial.get();
			if (!manager.ChangeScene(std::move(initial), assets) || first.initialized != 1)
			{
				std::print("Initial scene was not initialized.\n");
				return EXIT_FAILURE;
			}

			active->nextScene = std::make_unique<TestScene>(failed, true);
			auto result = manager.Update(input, 0.1f, assets);
			manager.Render(renderer);
			if (result || result.error() != "initialization failed" || failed.initialized != 1 ||
				!failed.destroyed || first.destroyed || first.updated != 1 || first.rendered != 1)
			{
				std::print("Failed transition did not preserve the active scene.\n");
				return EXIT_FAILURE;
			}

			active->nextScene = std::make_unique<TestScene>(second);
			if (!manager.Update(input, 0.1f, assets))
			{
				std::print("Successful transition failed.\n");
				return EXIT_FAILURE;
			}
			manager.Render(renderer);
			if (!first.destroyed || first.destroyedDuringUpdate || second.initialized != 1 || second.rendered != 1 ||
				!manager.Update(input, 0.1f, assets) || second.updated != 1)
			{
				std::print("Successful transition did not replace the scene correctly.\n");
				return EXIT_FAILURE;
			}
		}
		if (!second.destroyed)
		{
			std::print("Active scene was not destroyed with its manager.\n");
			return EXIT_FAILURE;
		}

		FrameStats stats;
		WindowSettings settings;
		Logger logger;
		AppContext context{ stats, settings, logger };
		MainMenuScene menu(context);
		GameplayScene gameplay(context);
		if (menu.Update(input, 0.1f) || gameplay.Update(input, 0.1f) || !input.SetKeyState(Key::Enter, true))
		{
			std::print("Unexpected scene request or failed to press Enter.\n");
			return EXIT_FAILURE;
		}
		auto gameplayRequest = menu.Update(input, 0.1f);
		input.BeginFrame();
		if (dynamic_cast<GameplayScene*>(gameplayRequest.get()) == nullptr ||
			menu.Update(input, 0.1f) || !input.SetKeyState(Key::Escape, true))
		{
			std::print("Enter did not request gameplay exactly on press.\n");
			return EXIT_FAILURE;
		}
		auto menuRequest = gameplay.Update(input, 0.1f);
		if (dynamic_cast<MainMenuScene*>(menuRequest.get()) == nullptr)
		{
			std::print("Escape did not request the main menu.\n");
			return EXIT_FAILURE;
		}

		std::print("Scene tests passed successfully.\n");
		return EXIT_SUCCESS;
	}
}
