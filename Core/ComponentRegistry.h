#pragma once

#include "ComponentStorage.h"

#include <memory>
#include <tuple>
#include <type_traits>
#include <typeindex>
#include <typeinfo>
#include <unordered_map>
#include <utility>

namespace Enceladus
{
    class ComponentRegistry
    {
    public:
        template<typename TComponent, typename... Args>
        [[nodiscard]] bool AddComponent(Entity entity, Args&&... args)
        {
            static_assert(std::is_same_v<TComponent, std::remove_cvref_t<TComponent>>,
                "Component types must not have const, volatile, or reference qualifiers.");

            const auto key = std::type_index(typeid(TComponent));
            auto it = m_storages.find(key);

            if (it == m_storages.end())
            {
                it = m_storages.emplace(key, std::make_unique<ComponentStorage<TComponent>>()).first;
            }

            auto& storage = static_cast<ComponentStorage<TComponent>&>(*it->second);
            
            return storage.AddComponent(entity, std::forward<Args>(args)...).second;
        }

        template<typename TComponent>
        [[nodiscard]] TComponent* GetComponent(Entity entity)
        {
            static_assert(std::is_same_v<TComponent, std::remove_cvref_t<TComponent>>,
                "Component types must not have const, volatile, or reference qualifiers.");

            const auto it = m_storages.find(std::type_index(typeid(TComponent)));
            if (it == m_storages.end())
            {
                return nullptr;
            }

            auto& storage = static_cast<ComponentStorage<TComponent>&>(*it->second);

            return storage.GetComponent(entity);
        }

        template<typename TComponent>
        [[nodiscard]] const TComponent* GetComponent(Entity entity) const
        {
            static_assert(std::is_same_v<TComponent, std::remove_cvref_t<TComponent>>,
                "Component types must not have const, volatile, or reference qualifiers.");

            const auto it = m_storages.find(std::type_index(typeid(TComponent)));
            if (it == m_storages.end())
            {
                return nullptr;
            }

            const auto& storage = static_cast<const ComponentStorage<TComponent>&>(*it->second);

            return storage.GetComponent(entity);
        }

        template<typename TFirst, typename... TRest, typename TFunc>
        void ForEach(TFunc&& func) const
        {
            static_assert(std::is_same_v<TFirst, std::remove_cvref_t<TFirst>>,
                "Component types must not have const, volatile, or reference qualifiers.");

            const auto it = m_storages.find(std::type_index(typeid(TFirst)));
            if (it == m_storages.end())
            {
                return;
            }

            const auto& firstStorage =  static_cast<const ComponentStorage<TFirst>&>(*it->second);

            firstStorage.ForEach([&](Entity entity, const TFirst& first)
                {
                    const auto remaining = std::make_tuple(GetComponent<TRest>(entity)...);

                    std::apply([&](const auto*... components)
                        {
                            if (((components != nullptr) && ...))
                            {
                                func(entity, first, *components...);
                            }
                        }, remaining);
                });
        }

    private:
        std::unordered_map<std::type_index, std::unique_ptr<IComponentStorage>> m_storages;
    };
}