/* JSRF Decompilation: MUSASHI/MatrixAngles.cpp
The angles of the top matrix.
*/

#pragma code_seg("MMATRIX")

#include <stddef.h>
#include <xtl.h>
#include "MMatrix.hpp"
#include "MMath.hpp"

extern float * * g_lplpCurrentMatrix;

// Address: 0x001BB9C0
// Status: matching
// The three angles of the rotation. With the second a right angle the other two turn about the same axis, and the third is
// 0.
void GetRotationCoord(int * out, int ignored) {
	float* m = *g_lplpCurrentMatrix;
	float abs_1 = FAbs(m[1]);
	float abs_0 = FAbs(m[0]);

	if (abs_0 + abs_1 >= 0.0007669704f) {
		out[0] = ATan(m[6], m[10]);
		out[1] = ASin(-FSat(m[2], -1.0f, 1.0f));
		out[2] = ATan(m[1], m[0]);
	}

	else if (m[2] < 0.0f) {
		out[0] = ATan(m[4], m[5]);
		out[1] = 0x4000;
		out[2] = 0;
	}

	else {
		out[0] = ATan(-m[4], m[5]);
		out[1] = -0x4000;
		out[2] = 0;
	}
}
