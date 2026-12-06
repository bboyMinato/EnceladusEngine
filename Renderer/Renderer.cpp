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

	std::expected<bool, std::string> Renderer::Initialize(SDL_Window* window)
	{
		if (m_renderer)
		{
			return std::unexpected("Renderer is already initialized.");
		}

		m_renderer = SDL_CreateRenderer(window, nullptr);

		if (!m_renderer)
		{
			return std::unexpected("Failed to create renderer: " + std::string(SDL_GetError()));
		} 		

		return true;
	}

	bool Renderer::RenderFrame(const Texture& texture, std::string* errorMessage)
	{
		if (!m_renderer)
		{
			*errorMessage = "Renderer is not initialized.";
			return false;
		}

		float width = 0.0f;
		float height = 0.0f;

		if (!SDL_GetTextureSize(texture.m_texture, &width, &height))
		{
			*errorMessage = "Failed to get texture size: " + std::string(SDL_GetError());
			return false;
		}

		const SDL_FRect rectangle{ 100.0f, 100.0f, width, height };

		if (!SDL_SetRenderDrawColor(m_renderer, 25, 25, 35, 255) ||
			!SDL_RenderClear(m_renderer) ||
			!SDL_RenderTexture(m_renderer, texture.m_texture, nullptr, &rectangle) ||
			!SDL_RenderPresent(m_renderer))
		{
			*errorMessage = "Failed to draw frame: " +	std::string(SDL_GetError());
			return false;
		}

		return true;
	}

	void Renderer::BeginFrame()
	{
		SDL_SetRenderDrawColor(m_renderer, 25, 25, 35, 255);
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

		SDL_Texture* rawTexture = IMG_LoadTexture(m_renderer, filePath.c_str());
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