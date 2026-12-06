#include <windows.h>
#include <string>
#include "Application.h"
#include <cstdlib>

int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int)
{
    Enceladus::Application application;
	Enceladus::WindowSettings settings;

    if (auto result = application.Initialize(settings); !result)
    {
        // Log result.error()
        return EXIT_FAILURE;
    }

    if (auto result = application.Run(); !result)
    {
        // Log result.error()
        return EXIT_FAILURE;
    }
       
    return EXIT_SUCCESS;
}