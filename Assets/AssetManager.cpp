#include "pch.h"
#include "AssetManager.h"

namespace Enceladus
{
	const std::expected<Texture*, std::string> AssetManager::LoadTexture(const std::string textureName, const std::string& filePath)
	{
		if (const auto it = m_textures.find(textureName); it != m_textures.end())
		{
			return it->second.get();
		}

		auto textureResult = m_renderer.LoadTexture(filePath);
		if (!textureResult)
		{
			return std::unexpected(textureResult.error());
		}

		auto [it, inserted] = m_textures.emplace(textureName, std::move(textureResult.value()));

		return it->second.get();
	}
}