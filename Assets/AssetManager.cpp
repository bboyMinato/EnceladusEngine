#include "pch.h"
#include "AssetManager.h"
#include <format>

namespace Enceladus
{
	const std::expected<Texture*, std::string> AssetManager::LoadTexture(const std::string textureName, const std::string& filePath)
	{
		if (const auto it = m_textures.find(textureName); it != m_textures.end())
		{
			if (it->second.filePath != filePath)
			{
				return std::unexpected(std::format("Texture name '{}' already exists with a different file path '{}'.", 
													textureName, it->second.filePath));
			}

			return it->second.texture.get();
		}

		auto textureResult = m_renderer.LoadTexture(filePath);
		if (!textureResult)
		{
			return std::unexpected(textureResult.error());
		}

		auto [it, inserted] = m_textures.emplace(textureName, TextureEntry{filePath, std::move(textureResult.value())});

		return it->second.texture.get();
	}
}