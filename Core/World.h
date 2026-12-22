#pragma once

#include "Entity.h"
#include <cstdint>
#include <expected>
#include <limits>
#include <string>
#include <unordered_map>
#include <utility>
#include "ComponentRegistry.h"
#include "ComponentValidation.h"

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

		template<typename TComponent>
		[[nodiscard]] std::expected<void, std::string> AddComponent(Entity entity, TComponent component)
		{
			if (!IsValid(entity))
			{
				return std::unexpected("Invalid entity.");
			}

			if (auto result = ComponentValidation<TComponent>::Validate(component); !result)
			{
				return std::unexpected(result.error());
			}

			if (!m_componentRegistry.AddComponent<TComponent>(entity, std::move(component)))
			{
				return std::unexpected("Entity already has this component.");
			}

			return {};
		}

		template<typename TComponent>
		[[nodiscard]] TComponent* GetComponent(Entity entity)
		{
			return m_componentRegistry.GetComponent<TComponent>(entity);
		}

		template<typename TComponent>
		[[nodiscard]] const TComponent* GetComponent(Entity entity) const
		{
			return m_componentRegistry.GetComponent<TComponent>(entity);
		}

		template<typename TFirst, typename... TRest, typename TFunc>
		void ForEach(TFunc&& func) const
		{
			m_componentRegistry.ForEach<TFirst, TRest...>(std::forward<TFunc>(func));
		}

	private:
		[[nodiscard]] bool IsValid(Entity entity) const
		{
			return entity.id != 0 && entity.id <= m_nextEntityId;
		}

		std::uint64_t m_nextEntityId{ 0 };
		ComponentRegistry m_componentRegistry;
	};
}