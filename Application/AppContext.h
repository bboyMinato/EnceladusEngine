#pragma once
#include "WindowSettings.h"
#include "../Core/Logger.h"

namespace Enceladus
{
	struct FrameStats
	{
		float deltaTime = 0.0f;
		float fps = 0.0f;
	};

	struct AppContext
	{
		const FrameStats& frameStats;
		const WindowSettings& windowSettings;
		Logger& logger;
	};
}