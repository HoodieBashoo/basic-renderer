#ifndef math_h
#define math_h

const float Pi = 3.141593;

namespace skl
{
	inline float DegToRad(float degrees)
	{
		return degrees * (Pi / 180.0f);
	}
}

#endif
