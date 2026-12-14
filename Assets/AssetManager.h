#pragma once
#include "Renderer.h"
#include "Texture.h"
#include "TextureEntry.h"
#include <expected>
#include <memory>
#include <unordered_map>

namespace Enceladus
{
	class AssetManager
	{
	public:
		explicit AssetManager(Renderer& renderer) : m_renderer(renderer) {}

		AssetManager(const AssetManager&) = delete;
		AssetManager& operator=(const AssetManager&) = delete;

		const std::expected<Texture*, std::string> LoadTexture(const std::string textureName, const std::string& filePath);

	private:
		Renderer& m_renderer;
		std::unordered_map<std::string, TextureEntry> m_textures;
	};
}