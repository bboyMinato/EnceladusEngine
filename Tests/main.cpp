#include "TextureTests.h"
#include "InputTests.h"
#include "SceneTests.h"

int main()
{
	if (InputTests::Run() != EXIT_SUCCESS)
	{
		return EXIT_FAILURE;
	}

	if (SceneTests::Run() != EXIT_SUCCESS)
	{
		return EXIT_FAILURE;
	}

	if (!SDL_Init(SDL_INIT_VIDEO))
	{
		std::print("Failed to initialize SDL: {}\n", SDL_GetError());
		return EXIT_FAILURE;
	}

	const int result = TextureCache();
	SDL_Quit();

	return result;
}