#pragma once

#include "Entity.h"
#include <cstdint>
#include <unordered_map>
#include <utility>

namespace Enceladus
{
	class IComponentStorage
	{
	public:
		virtual ~IComponentStorage() = default;
		virtual void RemoveComponent(Entity entity) = 0;
	};

	template <typename TComponent>
	class ComponentStorage : public IComponentStorage
	{
	public:

		template<typename... Args>
		[[nodiscard]] std::pair<TComponent*, bool> AddComponent(Entity entity, Args&&... args)
		{
			auto [it, inserted] = m_components.try_emplace(entity.id, std::forward<Args>(args)...);

			return { &it->second, inserted };
		}

		[[nodiscard]] TComponent* GetComponent(Entity entity)
		{
			auto it = m_components.find(entity.id);
			if (it != m_components.end())
			{
				return &it->second;
			}

			return nullptr;
		}

		[[nodiscard]] const TComponent* GetComponent(Entity entity) const
		{
			auto it = m_components.find(entity.id);
			if (it != m_components.end())
			{
				return &it->second;
			}

			return nullptr;
		}

		void RemoveComponent(Entity entity) override
		{
			m_components.erase(entity.id);
		}


		template<typename TFunc>
		void ForEach(TFunc&& func) const
		{
			for (const auto& [id, component] : m_components)
			{
				func(Entity{ id }, component);
			}
		}

	private:
		std::unordered_map<std::uint64_t, TComponent> m_components;
	};
}