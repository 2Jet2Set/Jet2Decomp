/* JSRF Decompilation: JSRF/Core/GameHelpers.cpp
Helpers for volumes and angles, and the game's allocation operators, which forward to the CRT. The operators
need a file apart from the code that uses them: where the compiler sees that they do not throw, it drops
exception handling that the original has.
*/

#include <stdlib.h>
#include "GameHelpers.hpp"
#include "../Mission/CMission.hpp"
#include "../../MUSASHI/MMatrix.hpp"
#include "../Stage/CSysBoxRegionManager.hpp"
#include "../Event/CSysCameraRegionManager.hpp"
#include "../Stage/CSysChallengeRegionManager.hpp"
#include "../Stage/CSysRouteSectionManager.hpp"
#include "../Stage/ExitNameRegionManager.hpp"
#include "../../MUSASHI/MMath.hpp"

// Address: 0x0004A6F0
// Status: matching
BOOL IsInVolume(D3DVECTOR * point, Volume * volume) {
	D3DVECTOR diff;
	for (UINT i = 0; i < 6; i++) {
		vDiff(&diff, &volume->points[i], point);
		if (vDot(&diff, &volume->normals[i]) < 0.0f) {
			return FALSE;
		}
	}
	return TRUE;
}

// Address: 0x0004A750
// Status: matching
// Takes the points and the normals of such a volume through the current matrix.
void TransformVolume(Volume * out, Volume * in) {
	for (UINT i = 0; i < 6; i++) {
		TransformVertex(&out->points[i], &in->points[i]);
		TransformNormal(&out->normals[i], &in->normals[i]);
	}
}

// Address: 0x0004A7A0
// Status: matching
// The angle of (x, y) from the y axis, 0x10000 to a turn.
int xyToAngle(float x, float y) {
	int angle = ATan(x, FAbs(y));
	if (y < 0.0f) {
		if (angle < 0) {
			return -DEG(180) - angle;
		}
		return DEG(180) - angle;
	}
	return angle;
}

// Address: 0x0004A7F0
// Status: matching
// b - a as a 16 bit angle, -0x8000 to 0x7FFF.
int AngleDiff(int a, int b) {
	int diff = (b & 0xFFFF) - (a & 0xFFFF);
	if (diff > 0x7FFF) {
		diff -= 0x10000;
	}
	if (diff < -0x8000) {
		diff += 0x10000;
	}
	return diff;
}

// Address: 0x0004A820
// Status: matching
// Turns a towards b by at most step, the short way round.
int TurnAngle(int a, int b, int step) {
	a &= 0xFFFF;
	b &= 0xFFFF;
	if (b > a) {
		int diff = b - a;
		if (diff < 0x8000) {
			if (diff < step) {
				return b;
			}
			return a + step;
		}
		diff = a - b + 0x10000;
		if (diff < step) {
			return b;
		}
		return a - step;
	}
	int diff = a - b;
	if (diff < 0x8000) {
		if (diff < step) {
			return b;
		}
		return a - step;
	}
	diff = b - a + 0x10000;
	if (diff < step) {
		return b;
	}
	return a + step;
}

// Address: 0x0004A8A0
// Status: matching
// Moves a towards b by at most step.
float Approach(float a, float b, float step) {
	float diff = b - a;
	if (FAbs(diff) < step) {
		return b;
	}
	if (diff >= 0.0f) {
		return a + step;
	}
	return a - step;
}

// Address: 0x0004A8F0
// Symbol: ??2@YAPAXI@Z
// Status: matching
void * __cdecl operator new(unsigned int size) {
	return malloc(size);
}

// Address: 0x0004A900
// Symbol: ??3@YAXPAX@Z
// Status: matching
void __cdecl operator delete(void * ptr) {
	free(ptr);
}

