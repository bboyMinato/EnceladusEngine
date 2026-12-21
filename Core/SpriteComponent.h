#pragma once

namespace Enceladus
{
	class Texture;

	struct SpriteComponent
	{
		Texture* texture{ nullptr }; // Owned by asset manager
		float width{ 64.0f };
		float height{ 64.0f };
	};
}