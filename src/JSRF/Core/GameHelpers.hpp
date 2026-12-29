/* JSRF Decompilation: JSRF/Core/GameHelpers.hpp
Helpers for volumes, angles and values that go to a target in steps.
*/

#ifndef GAMEHELPERS_HPP
#define GAMEHELPERS_HPP

#include <xtl.h>

// A volume is six planes: a point of each, then their normals
BOOL IsInVolume(D3DVECTOR * ref, D3DVECTOR * volume);
void TransformVolume(D3DVECTOR * out, D3DVECTOR * in);

// The bits of the float that 0 / 0 gives, which the C library prints as -1.#IND
#define FLOAT_INDEFINITE 0xFFC00000

// Angles have 0x10000 to a turn
int xyToAngle(float x, float y);
int AngleDiff(int a, int b);
int TurnAngle(int a, int b, int step);

float Approach(float a, float b, float step);

#endif
