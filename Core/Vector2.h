#pragma once

#include <concepts>
#include <cmath>

namespace Enceladus
{
	template<std::floating_point T>
	struct Vector2
	{
		T x{};
		T y{};

		constexpr Vector2& operator+=(const Vector2& other)
		{
			x += other.x;
			y += other.y;

			return *this;
		}

		[[nodiscard]] constexpr Vector2 operator*(T scalar) const
		{
			return { x * scalar, y * scalar };
		}

		[[nodiscard]] Vector2 Normalized() const
		{
			const T length = std::hypot(x, y);
			if (length == T{})
			{
				return {};
			}

			return { x / length, y / length };
		}
	};

	using Vector2f = Vector2<float>;
}