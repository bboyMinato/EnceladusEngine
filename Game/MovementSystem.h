#pragma once

#include <Entity.h>
#include <string>

namespace Enceladus
{
	class InputSystem;
	class World;
	
	class MovementSystem
	{
	public:
		static void Update(World& world, Entity entity, const InputSystem& inputSystem, float deltaTime);
	};
}