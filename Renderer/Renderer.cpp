#include "pch.h"
#include "Renderer.h"
#include "Texture.h"
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>

namespace Enceladus
{
	Renderer::~Renderer()
	{
		if (m_renderer)
		{
			SDL_DestroyRenderer(m_renderer);
			m_renderer = nullptr;
		}
	}

	std::expected<bool, std::string> Renderer::Initialize(SDL_Window* window, int virtualWidth, int virtualHeight)
	{
		if (m_renderer)
		{
			return std::unexpected("Renderer is already initialized.");
		}

		if (virtualWidth <= 0 || virtualHeight <= 0)
		{
			return std::unexpected("Virtual dimensions must be positive.");
		}

		m_renderer = SDL_CreateRenderer(window, nullptr);
		if (!m_renderer)
		{
			return std::unexpected("Failed to create renderer: " + std::string(SDL_GetError()));
		}

		if (!SDL_SetRenderLogicalPresentation(m_renderer, virtualWidth, virtualHeight, SDL_LOGICAL_PRESENTATION_LETTERBOX))
		{
			std::string error = "Failed to set virtual resolution: " + std::string(SDL_GetError());

			SDL_DestroyRenderer(m_renderer);
			m_renderer = nullptr;
			
			return std::unexpected(error);
		}

		return true;
	}

	void Renderer::RenderTexture(const Texture& texture, float x, float y)
	{
		float width, height;
		SDL_GetTextureSize(texture.m_texture, &width, &height);

		RenderTexture(texture, x, y, width, height);
	}

	void Renderer::RenderTexture(const Texture& texture, float x, float y, float width, float height)
	{
		SDL_FRect destRect{ x, y, width, height };
		SDL_RenderTexture(m_renderer, texture.m_texture, nullptr, &destRect);
	}

	void Renderer::RenderTexture(const Texture& texture, const Rect& sourceRect, const Rect& destRect)
	{
		const SDL_FRect src{ sourceRect.x, sourceRect.y, sourceRect.width, sourceRect.height };
		const SDL_FRect dst{destRect.x, destRect.y, destRect.width, destRect.height	};

		SDL_RenderTexture(m_renderer, texture.m_texture, &src, &dst);
	}

	void Renderer::RenderTextureCover(const Texture& texture, float x, float y, float width, float height)
	{
		float textureWidth, textureHeight;
		SDL_GetTextureSize(texture.m_texture, &textureWidth, &textureHeight);

		const float scale = std::max(width / textureWidth, height / textureHeight);

		const float scaledWidth = textureWidth * scale;
		const float scaledHeight = textureHeight * scale;

		SDL_FRect source
		{
			.x = (scaledWidth - width) / (2.0f * scale),
			.y = (scaledHeight - height) / (2.0f * scale),
			.w = width / scale,
			.h = height / scale
		};

		SDL_FRect destRect{ x, y, width, height };

		SDL_RenderTexture(m_renderer, texture.m_texture, &source, &destRect);
	}
	
	void Renderer::BeginFrame()
	{
		SDL_SetRenderDrawColor(m_renderer, 25, 0, 0, 255);
		SDL_RenderClear(m_renderer);
	}

	void Renderer::EndFrame()
	{
		SDL_RenderPresent(m_renderer);
	}

	std::expected<std::unique_ptr<Texture>, std::string> Renderer::LoadTexture(const std::string& filePath)
	{
		if (!m_renderer)
		{
			std::string errorMessage = "Renderer is not initialized.";

			return std::unexpected(errorMessage);
		}

		const char* basePath = SDL_GetBasePath();
		if (!basePath)
		{
			return std::unexpected("Failed to locate application directory: " + std::string(SDL_GetError()));
		}

		const std::string fullPath = std::string(basePath) + filePath;
		SDL_Texture* rawTexture = IMG_LoadTexture(m_renderer, fullPath.c_str());
		if (!rawTexture)
		{
			std::string errorMessage = "Failed to load texture: " + std::string(SDL_GetError());
		
			return std::unexpected(errorMessage);
		}

		std::unique_ptr<SDL_Texture, decltype(&SDL_DestroyTexture)> guard(rawTexture, SDL_DestroyTexture);

		auto texture = std::unique_ptr<Texture>(new Texture(rawTexture));
		guard.release(); // Release ownership of the raw texture since it's now managed by the Texture class

		return texture;
	}
}