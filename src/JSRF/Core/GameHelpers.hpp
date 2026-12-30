/* JSRF Decompilation: JSRF/Core/GameHelpers.hpp
Helpers for volumes, angles, speeds, colours and values that go to a target in steps.
*/

#ifndef GAMEHELPERS_HPP
#define GAMEHELPERS_HPP

#include <xtl.h>

// What lies behind six planes: a point of each and their normals, which point out of the volume
struct Volume {
	D3DVECTOR points[6];
	D3DVECTOR normals[6];
};
BOOL IsInVolume(D3DVECTOR * point, Volume * volume);
void TransformVolume(Volume * out, Volume * in);

// The bits of the float that 0 / 0 gives, which the C library prints as -1.#IND
#define FLOAT_INDEFINITE 0xFFC00000

// Angles have 0x10000 to a turn
int xyToAngle(float x, float y);
int AngleDiff(int a, int b);
int TurnAngle(int a, int b, int step);

// A speed in km/h as the way of a frame: 10 units are a metre, and 60 frames a second
#define KMH(x) (((x) * 10000.0f) / (60.0f * 60.0f * 60.0f))
// An acceleration in m/s2 as what a frame adds to such a speed
#define ACCEL(x) ((x) * 10.0f / (60.0f * 60.0f))

// The channels of an A8R8G8B8 colour as floats from 0 to 1, in the order the name gives
#define UNPACK_RGB(out, colour) \
	(out)[0] = (((colour) >> 16) & 0xFF) * (1.0f / 255.0f); \
	(out)[1] = (((colour) >> 8) & 0xFF) * (1.0f / 255.0f); \
	(out)[2] = ((colour) & 0xFF) * (1.0f / 255.0f)
#define UNPACK_RGBA(out, colour) \
	UNPACK_RGB(out, colour); \
	(out)[3] = (((colour) >> 24) & 0xFF) * (1.0f / 255.0f)
#define UNPACK_ARGB(out, colour) \
	(out)[0] = (((colour) >> 24) & 0xFF) * (1.0f / 255.0f); \
	(out)[1] = (((colour) >> 16) & 0xFF) * (1.0f / 255.0f); \
	(out)[2] = (((colour) >> 8) & 0xFF) * (1.0f / 255.0f); \
	(out)[3] = ((colour) & 0xFF) * (1.0f / 255.0f)

float Approach(float a, float b, float step);

#endif
