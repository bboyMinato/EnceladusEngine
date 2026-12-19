#include "pch.h"
#include "InputSystem.h"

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

	std::expected<void, std::string> InputSystem::SetKeyState(Key key, bool pressed)
	{
		const auto index = static_cast<std::size_t>(key);
		if (key == Key::Unknown || index >= KEY_COUNT)
		{
			return std::unexpected("Invalid key: " + std::to_string(index));
		}

		auto& keyState = m_keys[index];
		if (keyState.isPressed != pressed)
		{
			keyState.isPressed = pressed;
			if (pressed)
			{
				keyState.wasPressed = true;
			}
			else
			{
				keyState.wasReleased = true;
			}
		}

		return {};
	}

	void InputSystem::ReleaseAllKeys()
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

	bool InputSystem::IsKeyPressed(Key key) const
	{
		return m_keys.at(static_cast<std::size_t>(key)).isPressed;
	}

	bool InputSystem::WasKeyPressed(Key key) const
	{
		return m_keys.at(static_cast<std::size_t>(key)).wasPressed;
	}

	bool InputSystem::WasKeyReleased(Key key) const
	{
		return m_keys.at(static_cast<std::size_t>(key)).wasReleased;
	}
}