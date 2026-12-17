#pragma once
#include <array>
#include "Keys.h"

union SDL_Event;

namespace Enceladus
{	
	class InputSystem
	{
	public:
		void BeginFrame();
		void HandleEvent(const SDL_Event& event);

		bool IsKeyPressed(Key key) const;
		bool WasKeyPressed(Key key) const;
		bool WasKeyReleased(Key key) const;

	private:
		struct KeyState
		{
			bool isPressed{ false };
			bool wasPressed{ false };
			bool wasReleased{ false };
		};

		static constexpr size_t KEY_COUNT = 512;

		std::array<KeyState, KEY_COUNT> m_keys{};
	};
}