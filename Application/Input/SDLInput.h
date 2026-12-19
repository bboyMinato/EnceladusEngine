#pragma once

#include <expected>
#include <string>

union SDL_Event;

namespace Enceladus
{
	class InputSystem;

	[[nodiscard]] std::expected<void, std::string> HandleSDLInputEvent(InputSystem& input, const SDL_Event& event);
}