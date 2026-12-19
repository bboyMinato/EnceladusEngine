#pragma once

#include "Input/InputSystem.h"
#include <cstdlib>
#include <initializer_list>
#include <print>

namespace InputTests
{
	inline bool CheckState(const Enceladus::InputSystem& input, Key key, bool pressed, bool wasPressed, bool wasReleased)
	{
		return input.IsKeyPressed(key) == pressed &&
			input.WasKeyPressed(key) == wasPressed &&
			input.WasKeyReleased(key) == wasReleased;
	}

	inline int Run()
	{
		Enceladus::InputSystem input;
		if (!CheckState(input, Key::A, false, false, false) ||
			!input.SetKeyState(Key::A, true) || !CheckState(input, Key::A, true, true, false))
		{
			std::print("Input press state was incorrect.\n");
			return EXIT_FAILURE;
		}

		input.BeginFrame();
		if (!input.SetKeyState(Key::A, true) || !CheckState(input, Key::A, true, false, false) ||
			!input.SetKeyState(Key::A, false) || !input.SetKeyState(Key::A, true) ||
			!CheckState(input, Key::A, true, true, true))
		{
			std::print("Input repeat or same-frame transition state was incorrect.\n");
			return EXIT_FAILURE;
		}

		if (!input.SetKeyState(Key::B, true))
		{
			std::print("Failed to press a second key.\n");
			return EXIT_FAILURE;
		}
		input.BeginFrame();
		input.ReleaseAllKeys();
		if (!CheckState(input, Key::A, false, false, true) || !CheckState(input, Key::B, false, false, true))
		{
			std::print("Input release-all state was incorrect.\n");
			return EXIT_FAILURE;
		}
		input.BeginFrame();
		if (!CheckState(input, Key::A, false, false, false))
		{
			std::print("Input frame transitions were not cleared.\n");
			return EXIT_FAILURE;
		}

		for (const Key invalid : { Key::Unknown, static_cast<Key>(512), static_cast<Key>(65535) })
		{
			if (input.SetKeyState(invalid, true))
			{
				std::print("An invalid key did not return an error.\n");
				return EXIT_FAILURE;
			}
		}

		std::print("Input tests passed successfully.\n");
		return EXIT_SUCCESS;
	}
}