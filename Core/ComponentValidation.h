#pragma once
#include <expected>
#include <string>
#include "SpriteComponent.h"

namespace Enceladus
{
	template<typename TComponent>
	struct ComponentValidation
	{
		[[nodiscard]] static std::expected<void, std::string> Validate(const TComponent&)
		{
			return {};
		}
	};

	template<>
	struct ComponentValidation<SpriteComponent>
	{
		[[nodiscard]] static std::expected<void, std::string> Validate(const SpriteComponent& sprite)
		{
			if (!sprite.texture || sprite.width <= 0.0f || sprite.height <= 0.0f)
			{
				return std::unexpected("Sprite requires a texture and positive dimensions.");
			}

			return {};
		}
	};
}