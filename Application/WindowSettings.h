#pragma once
#include <string>

namespace Enceladus
{
	struct WindowSettings
	{
		std::string title = "Enceladus - The Journey And Beyond";
		int width = 1280;
		int height = 720;
		bool resizable = true;
	};
}