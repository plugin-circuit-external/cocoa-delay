#pragma once

#include <cmath>
#include <cstdint>

const double pi = 2 * acos(0.0);

// the place of an index in a ring, also of a negative one
inline int wrap(int index, int size)
{
	index %= size;
	return index < 0 ? index + size : index;
}

// Cubic Hermite spline (Catmull-Rom) through y1 and y2, x from 0 to 1
inline float interpolate(float x, float y0, float y1, float y2, float y3)
{
	const float slope = 0.5f * (y2 - y0);
	const float square = y0 - 2.5f * y1 + 2.f * y2 - 0.5f * y3;
	const float cube = 1.5f * (y1 - y2) + 0.5f * (y3 - y0);
	return y1 + x * (slope + x * (square + x * cube));
}

inline void adjustPanning(double inL, double inR, double angle, double &outL, double &outR)
{
	auto c = cos(angle);
	auto s = sin(angle);
	outL = inL * c - inR * s;
	outR = inL * s + inR * c;
}

// random numbers: Marsaglia's xorshift with three words of 32 bits
static uint32_t randomState[3] = { 123456789, 362436069, 521288629 };
inline uint32_t xorshift()
{
	auto word = randomState[0];
	word ^= word << 16;
	word ^= word >> 5;
	word ^= word << 1;
	randomState[0] = randomState[1];
	randomState[1] = randomState[2];
	return randomState[2] = word ^ randomState[0] ^ randomState[1];
}

inline double randomBipolar()
{
	return -1.0 + xorshift() * (2.0 / UINT32_MAX);
}
