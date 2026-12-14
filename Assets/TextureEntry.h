#pragma once
#include <string>
#include <memory>
#include "Texture.h"

namespace Enceladus
{
	struct TextureEntry
	{
		std::string filePath;
		std::unique_ptr<Texture> texture;
	};
}