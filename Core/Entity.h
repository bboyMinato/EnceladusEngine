#pragma once

#include <cstdint>

namespace Enceladus
{
	struct Entity
	{
		std::uint64_t id;

		bool operator==(const Entity& other) const = default;
	};
}