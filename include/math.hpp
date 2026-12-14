#ifndef math_h
#define math_h

constexpr float pi = 3.141593;

namespace skl
{
	inline float DegToRad(float degrees)
	{
		return degrees * (pi / 180.0f);
	}
}

#endif
