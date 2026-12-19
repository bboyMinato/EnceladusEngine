#pragma once

#include "Keys.h"
#include <array>
#include <cstddef>
#include <expected>
#include <string>

namespace Enceladus
{
	class InputSystem
	{
	public:
		void BeginFrame();
		[[nodiscard]] std::expected<void, std::string> SetKeyState(Key key, bool pressed);
		void ReleaseAllKeys();

		[[nodiscard]] bool IsKeyPressed(Key key) const;
		[[nodiscard]] bool WasKeyPressed(Key key) const;
		[[nodiscard]] bool WasKeyReleased(Key key) const;

	private:
		struct KeyState
		{
			bool isPressed{ false };
			bool wasPressed{ false };
			bool wasReleased{ false };
		};

		static constexpr std::size_t KEY_COUNT = 512;

		std::array<KeyState, KEY_COUNT> m_keys{};
	};
}