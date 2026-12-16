#include "Application.h"
#include "Logger.h"
#include <cstdlib>
#include <string>
#include <windows.h>

namespace
{
    void ReportLoggingFailure(const char* message)
    {
        OutputDebugStringA(message);
        OutputDebugStringA("\n");
        MessageBoxA(nullptr, message, "Logging error", MB_OK | MB_ICONWARNING);
    }
}

int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int)
{
    Enceladus::Logger logger;
    logger.SetFailureHandler(ReportLoggingFailure);
    if (auto result = logger.Initialize("Logs/enceladus.log"); !result)
    {
        MessageBoxA(nullptr, result.error().c_str(), "Logging error", MB_OK | MB_ICONERROR);
        return EXIT_FAILURE;
    }

    logger.LogInfo("Starting application.");

    {
        Enceladus::Application application;
        Enceladus::WindowSettings settings;

        if (auto result = application.Initialize(settings, logger); !result)
        {
            const std::string message = "Application initialization failed: " + result.error();
            logger.LogError(message);
           
            MessageBoxA(nullptr, message.c_str(), "Application error", MB_OK | MB_ICONERROR);
            
            return EXIT_FAILURE;
        }

        if (auto result = application.Run(); !result)
        {
            const std::string message = "Application failed: " + result.error();
            logger.LogError(message);
            
            MessageBoxA(nullptr, message.c_str(), "Application error", MB_OK | MB_ICONERROR);
            
            return EXIT_FAILURE;
        }
    }

    logger.LogInfo("Application shut down.");
   
    return EXIT_SUCCESS;
}