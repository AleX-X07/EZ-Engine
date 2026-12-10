#pragma once

#include <vector>

namespace maths
{
	
#define EPSILON 0.00001f

	template<typename T>
	concept NumberT = std::is_integral_v<T> || std::is_floating_point_v<T>;

	constexpr float PI = 3.14159265358979f;
	
	constexpr float RadToDegree(float rad)
	{
		return rad * 180.f / PI;
	}
	constexpr float DegreeToRad(float angle)
	{
		return angle * PI / 180.f;
	}
}