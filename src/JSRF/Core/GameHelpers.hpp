/* JSRF Decompilation: JSRF/Core/GameHelpers.hpp
Helpers for volumes, angles and values that go to a target in steps.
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

float Approach(float a, float b, float step);

#endif
