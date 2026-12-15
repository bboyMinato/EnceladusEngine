#pragma once
#include "AssetManager.h"
#include "Renderer.h"
#include <SDL3/SDL.h>
#include <cstdlib>
#include <print>
#include <memory>
#include <string>
#include <format>

int TextureCache()
{
	using namespace Enceladus;

	auto window = std::unique_ptr<SDL_Window, decltype(&SDL_DestroyWindow)>(
		SDL_CreateWindow("Texture Cache Test", 100, 100, SDL_WINDOW_HIDDEN), 
		SDL_DestroyWindow);

	if (!window)
	{
		std::print("Failed to create SDL window: {}\n", SDL_GetError());
		return EXIT_FAILURE;
	}

	Renderer renderer;
	if (auto result = renderer.Initialize(window.get(), 800, 600); !result)
	{
		std::print("Failed to initialize Renderer: {}\n", result.error());
		return EXIT_FAILURE;
	}

	AssetManager assetManager(renderer);
	const std::string texturePath = "Resources/backgrounds/test_background.jpg";

	auto firstTexture = assetManager.LoadTexture("background", texturePath);
	if (!firstTexture)
	{
		std::print("Failed to load texture: {}\n", firstTexture.error());
		return EXIT_FAILURE;
	}

	auto cachedTexture = assetManager.LoadTexture("background", texturePath);
	if (!cachedTexture || *cachedTexture != *firstTexture)
	{
		std::print("Cached texture does not match the first texture\n");
		return EXIT_FAILURE;
	}

	auto conflict = assetManager.LoadTexture("background", "different.jpg");

	if (conflict)
	{
		std::print("Expected a conflicting path to be rejected\n");
		return EXIT_FAILURE;
	}

	const std::string expectedError = std::format("Texture name 'background' already exists with a different file path '{}'.", texturePath);
	if (conflict.error() != expectedError)
	{
		std::print("Expected error: '{}', but got: '{}'\n",	expectedError, conflict.error());
		return EXIT_FAILURE;
	}

	std::print("Texture cache test passed successfully.\n");

	return EXIT_SUCCESS;
}