#pragma once

#include "Entity.h"
#include <cstdint>
#include <expected>
#include <limits>
#include <string>
#include <unordered_map>
#include "TransformComponent.h"
#include "SpriteComponent.h"

namespace Enceladus
{
	class World
	{
	public:
		World() = default;

		World(const World&) = delete;
		World& operator=(const World&) = delete;

		[[nodiscard]] std::expected<Entity, std::string> CreateEntity()
		{
			if (m_nextEntityId == std::numeric_limits<std::uint64_t>::max())
			{
				return std::unexpected("Maximum number of entities reached.");
			}

			return Entity{ ++m_nextEntityId };			
		}

		[[nodiscard]] std::expected<void, std::string> AddTransform(Entity entity, TransformComponent transform)
		{
			if (!IsValid(entity))
			{
				return std::unexpected("Invalid entity.");
			}

			const auto [it, inserted] = m_transforms.try_emplace(entity.id, transform);
			if (!inserted)
			{
				return std::unexpected("Entity already has a Transform.");
			}

			return {};
		}

		[[nodiscard]] TransformComponent* GetTransform(Entity entity)
		{
			const auto it = m_transforms.find(entity.id);
			return it != m_transforms.end() ? &it->second : nullptr;
		}

		[[nodiscard]] std::expected<void, std::string> AddSprite(Entity entity, SpriteComponent sprite)
		{
			if (!IsValid(entity))
			{
				return std::unexpected("Invalid entity.");
			}

			if (!sprite.texture || sprite.width <= 0.0f || sprite.height <= 0.0f)
			{
				return std::unexpected("Sprite requires a texture and positive dimensions.");
			}

			const auto [it, inserted] = m_sprites.try_emplace(entity.id, sprite);
			if (!inserted)
			{
				return std::unexpected("Entity already has a Sprite.");
			}

			return {};
		}

		[[nodiscard]] SpriteComponent* GetSprite(Entity entity)
		{
			const auto it = m_sprites.find(entity.id);
			return it != m_sprites.end() ? &it->second : nullptr;
		}

	private:
		[[nodiscard]] bool IsValid(Entity entity) const
		{
			return entity.id != 0 && entity.id <= m_nextEntityId;
		}

		std::uint64_t m_nextEntityId{ 0 };
		std::unordered_map<std::uint64_t, TransformComponent> m_transforms;
		std::unordered_map<std::uint64_t, SpriteComponent> m_sprites;
	};
}