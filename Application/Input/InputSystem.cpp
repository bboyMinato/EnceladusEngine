#include "pch.h"
#include "InputSystem.h"
#include <SDL3/SDL.h>

namespace Enceladus
{
	void InputSystem::BeginFrame()
	{
		for (auto& keyState : m_keys)
		{
			keyState.wasPressed = false;
			keyState.wasReleased = false;
		}
	}

	void InputSystem::HandleEvent(const SDL_Event& event)
	{
		if (event.type == SDL_EVENT_WINDOW_FOCUS_LOST)
		{
			for (auto& keyState : m_keys)
			{
				if (keyState.isPressed)
				{
					keyState.isPressed = false;
					keyState.wasReleased = true;
				}
			}
		}

		if (event.type != SDL_EVENT_KEY_DOWN && event.type != SDL_EVENT_KEY_UP)
		{
			return;
		}

		const auto scancode = event.key.scancode;
		if (scancode <= SDL_SCANCODE_UNKNOWN || scancode >= SDL_SCANCODE_COUNT)
		{
			return;
		}

		auto& keyState = m_keys.at(static_cast<size_t>(scancode));

		if (event.type == SDL_EVENT_KEY_DOWN && !keyState.isPressed)
		{
			keyState.isPressed = true;
			keyState.wasPressed = true;
		}
		else if (event.type == SDL_EVENT_KEY_UP && keyState.isPressed)
		{
			keyState.isPressed = false;
			keyState.wasReleased = true;
		}
	}

	bool InputSystem::IsKeyPressed(Key key) const
	{
		return m_keys.at(static_cast<size_t>(key)).isPressed;
	}

	bool InputSystem::WasKeyPressed(Key key) const
	{
		return m_keys.at(static_cast<size_t>(key)).wasPressed;
	}

	bool InputSystem::WasKeyReleased(Key key) const
	{
		return m_keys.at(static_cast<size_t>(key)).wasReleased;
	}
}