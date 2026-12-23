#include "pch.h"
#include "MovementSystem.h"
#include <Entity.h>
#include <Input/InputSystem.h>
#include <MovementComponent.h>
#include <TransformComponent.h>
#include <World.h>
#include <cmath>

namespace Enceladus
{
	void MovementSystem::Update(World& world, Entity entity, const InputSystem& inputSystem, float deltaTime)
	{
		TransformComponent* transform = world.GetComponent<TransformComponent>(entity);
		MovementComponent* movement = world.GetComponent<MovementComponent>(entity);
		
		if (!transform || !movement)
		{
			return;
		}

		Vector2f direction{};

		if (inputSystem.IsKeyPressed(Key::W))
		{
			direction.y -= 1.0f;
		}
		if (inputSystem.IsKeyPressed(Key::S))
		{
			direction.y += 1.0f;
		}
		if (inputSystem.IsKeyPressed(Key::A))
		{
			direction.x -= 1.0f;
		}
		if (inputSystem.IsKeyPressed(Key::D))
		{
			direction.x += 1.0f;
		}

		transform->position += direction.Normalized() * (movement->speed * deltaTime);
	}
}