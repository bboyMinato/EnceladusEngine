#include "TextureTests.h"

int main()
{
	if (!SDL_Init(SDL_INIT_VIDEO))
	{
		std::print("Failed to initialize SDL: {}\n", SDL_GetError());
		return EXIT_FAILURE;
	}

	const int result = TextureCache();
	SDL_Quit();

	return result;
}