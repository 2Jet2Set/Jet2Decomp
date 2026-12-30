/* JSRF Decompilation: MUSASHI/MMatrix.cpp
The matrix library: turning and scaling the top matrix of the stack, and the stack itself.
*/

#pragma code_seg("MMATRIX")

#include <stddef.h>
#include <xtl.h>
#include "MMatrix.hpp"
#include "MMath.hpp"

// Address: 0x001E0ED0
extern __declspec(align(16)) float const g_zeroVector[4] = { 0.0f, 0.0f, 0.0f, 0.0f };

// Address: 0x001E0EE0
// The bits of -0.0f: the compiler makes a positive zero of the literal.
extern __declspec(align(16)) DWORD const g_fNegZeros[] = { 0x80000000, 0x80000000, 0x80000000, 0x80000000 };

// Address: 0x001E0EF0
// 1 / 0.3 and 0.3: nearer than that along the ground, LookAt turns about x before y
extern float const g_lookAtDistances[] = { 3.3333f, 0.3f };

// Address: 0x00264BD8
float g_MMatrixScratchVectors[2][4] = {0};

// Address: 0x00264BF8
SMMatrixExport g_MMatrixExport = {0};

// Address: 0x00264C04
float * * g_lplpCurrentMatrix = {0};

// Address: 0x00264C08
float * g_lpMatrixStackBase = 0;

// Address: 0x00264C0C
float * g_lpMatrixStackAllocation = 0;

// Address: 0x00264C10
float * g_lpMatrixStackHead = 0;

// Address: 0x001BAC70
// Status: matching
// Rotate the current matrix by the given 16-bit angle about the given axis, by Rodrigues' formula
__declspec(naked) void __fastcall Rotate(MGLROTATE * rotation) {
__asm {
	mov eax, ecx
	mov edx, g_lpMMatrix1Vector

	// the entry of the angle, of 8 bytes
	mov ecx, [eax + 12]
	sar ecx, 1
	and ecx, 0x7FF8
	add ecx, s_lpSinCosTable

	// load sin/cos values from table
	movss xmm0, [ecx + 4] // xmm0 = cos
	movss xmm1, [ecx]     // xmm1 = sin

	// the rotation is built at the bottom of the stack: axis * (1 - cos) in rows 0 to 2 and axis * sin in row 3
	mov ecx, g_lpMatrixStackBase
	movss g_MMatrixScratchVectors, xmm0

	movaps xmm2, [edx]
	movups xmm3, [eax]

	shufps xmm0, xmm0, 0
	shufps xmm1, xmm1, 0

	subps xmm2, xmm0
	mulps xmm1, xmm3
	mulps xmm2, xmm3

	movaps [ecx + (3 * 16)], xmm1
	movaps xmm4, xmm3
	movaps xmm5, xmm3

	shufps xmm3, xmm3, 0
	shufps xmm4, xmm4, 0x55
	shufps xmm5, xmm5, 0xAA

	mulps xmm3, xmm2
	mulps xmm4, xmm2
	mulps xmm5, xmm2

	movaps [ecx + 0 * 16], xmm3
	movaps [ecx + 1 * 16], xmm4
	movaps [ecx + 2 * 16], xmm5

	mov eax, g_lplpCurrentMatrix
	mov eax, [eax]

	movss xmm0, [ecx]
	addss xmm0, g_MMatrixScratchVectors

	// xmm1 = rotation[0][1] + rotation[3][2]
	movss xmm1, [ecx + (0 * 16) + (1 * 4)]
	addss xmm1, [ecx + (3 * 16) + (2 * 4)]

	// xmm2 = rotation[0][2] - rotation[3][1]
	movss xmm2, [ecx + (0 * 16) + (2 * 4)]
	subss xmm2, [ecx + (3 * 16) + (1 * 4)]

	shufps xmm0, xmm0, 0
	shufps xmm1, xmm1, 0
	shufps xmm2, xmm2, 0

	mulps xmm0, [eax + 0 * 16]
	mulps xmm1, [eax + 1 * 16]
	mulps xmm2, [eax + 2 * 16]

	addps xmm0, xmm1
	addps xmm0, xmm2

	// xmm1 = rotation[1][0] - rotation[3][2]
	movss xmm1, [ecx + (1 * 16) + (0 * 4)]
	subss xmm1, [ecx + (3 * 16) + (2 * 4)]

	// xmm2 = rotation[1][1] + cos
	movss xmm2, [ecx + (1 * 16) + (1 * 4)]
	addss xmm2, g_MMatrixScratchVectors

	// xmm3 = rotation[1][2] + rotation[3][0]
	movss xmm3, [ecx + (1 * 16) + (2 * 4)]
	addss xmm3, [ecx + (3 * 16) + (0 * 4)]

	shufps xmm1, xmm1, 0
	shufps xmm2, xmm2, 0
	shufps xmm3, xmm3, 0

	mulps xmm1, [eax + 0 * 16]
	mulps xmm2, [eax + 1 * 16]
	mulps xmm3, [eax + 2 * 16]

	addps xmm1, xmm2
	addps xmm1, xmm3

	// xmm2 = rotation[2][0] + rotation[3][1]
	movss xmm2, [ecx + (2 * 16) + (0 * 4)]
	addss xmm2, [ecx + (3 * 16) + (1 * 4)]

	// xmm3 = rotation[2][1] - rotation[3][0]
	movss xmm3, [ecx + (2 * 16) + (1 * 4)]
	subss xmm3, [ecx + (3 * 16) + (0 * 4)]

	// xmm4 = rotation[2][2] + cos
	movss xmm4, [ecx + (2 * 16) + (2 * 4)]
	addss xmm4, g_MMatrixScratchVectors

	shufps xmm2, xmm2, 0
	shufps xmm3, xmm3, 0
	shufps xmm4, xmm4, 0

	mulps xmm2, [eax + 0 * 16]
	mulps xmm3, [eax + 1 * 16]
	mulps xmm4, [eax + 2 * 16]

	addps xmm2, xmm3
	addps xmm2, xmm4

	movaps [eax + 0 * 16], xmm0
	movaps [eax + 1 * 16], xmm1
	movaps [eax + 2 * 16], xmm2
	ret
	ALIGN 16
}
}

// Address: 0x001BADB0
// Status: matching
// Multiply m and the matrix at the top of the stack, replacing the latter
__declspec(naked) void __fastcall MultiMatrix(D3DMATRIX * m) {
__asm {
	mov eax, g_lplpCurrentMatrix
	mov eax, [eax]

	// xmm4 = currentMatrix[0]
	// xmm5 = currentMatrix[1]
	// xmm6 = currentMatrix[2]
	// xmm7 = currentMatrix[3]
	movaps xmm4, [eax + 0 * 16]
	movaps xmm5, [eax + 1 * 16]
	movaps xmm6, [eax + 2 * 16]
	movaps xmm7, [eax + 3 * 16]

	// xmm0 = m[0][0]
	// xmm1 = m[0][1]
	// xmm2 = m[0][2]
	movss xmm0, [ecx + (0 * 16) + (0 * 4)]
	movss xmm1, [ecx + (0 * 16) + (1 * 4)]
	movss xmm2, [ecx + (0 * 16) + (2 * 4)]

	shufps xmm0, xmm0, 0
	shufps xmm1, xmm1, 0
	shufps xmm2, xmm2, 0

	// xmm0 = m[0][0] * currentMatrix[0]
	// xmm1 = m[0][1] * currentMatrix[1]
	// xmm2 = m[0][2] * currentMatrix[2]
	mulps xmm0, xmm4
	mulps xmm1, xmm5
	mulps xmm2, xmm6

	// currentMatrix[0] = xmm0 + xmm1 + xmm2
	addps xmm0, xmm1
	addps xmm0, xmm2
	movaps [eax + 0 * 16], xmm0

	// xmm0 = m[1][0]
	// xmm1 = m[1][1]
	// xmm2 = m[1][2]
	movss xmm0, [ecx + (1 * 16) + (0 * 4)]
	movss xmm1, [ecx + (1 * 16) + (1 * 4)]
	movss xmm2, [ecx + (1 * 16) + (2 * 4)]

	shufps xmm0, xmm0, 0
	shufps xmm1, xmm1, 0
	shufps xmm2, xmm2, 0

	// xmm0 = m[1][0] * currentMatrix[0]
	// xmm1 = m[1][1] * currentMatrix[1]
	// xmm2 = m[1][2] * currentMatrix[2]
	mulps xmm0, xmm4
	mulps xmm1, xmm5
	mulps xmm2, xmm6

	// currentMatrix[1] = xmm0 + xmm1 + xmm2
	addps xmm0, xmm1
	addps xmm0, xmm2
	movaps [eax + 1 * 16], xmm0

	// xmm0 = m[2][0]
	// xmm1 = m[2][1]
	// xmm2 = m[2][2]
	movss xmm0, [ecx + (2 * 16) + (0 * 4)]
	movss xmm1, [ecx + (2 * 16) + (1 * 4)]
	movss xmm2, [ecx + (2 * 16) + (2 * 4)]

	shufps xmm0, xmm0, 0
	shufps xmm1, xmm1, 0
	shufps xmm2, xmm2, 0

	// xmm0 = m[2][0] * currentMatrix[0]
	// xmm1 = m[2][1] * currentMatrix[1]
	// xmm2 = m[2][2] * currentMatrix[2]
	mulps xmm0, xmm4
	mulps xmm1, xmm5
	mulps xmm2, xmm6

	// currentMatrix[2] = xmm0 + xmm1 + xmm2
	addps xmm0, xmm1
	addps xmm0, xmm2
	movaps [eax + 2 * 16], xmm0

	// xmm0 = m[3][0]
	// xmm1 = m[3][1]
	// xmm2 = m[3][2]
	// xmm3 = m[3][3]
	movss xmm0, [ecx + (3 * 16) + (0 * 4)]
	movss xmm1, [ecx + (3 * 16) + (1 * 4)]
	movss xmm2, [ecx + (3 * 16) + (2 * 4)]
	movss xmm3, [ecx + (3 * 16) + (3 * 4)]

	shufps xmm0, xmm0, 0
	shufps xmm1, xmm1, 0
	shufps xmm2, xmm2, 0
	shufps xmm3, xmm3, 0

	// xmm0 = m[3][0] * currentMatrix[0]
	// xmm1 = m[3][1] * currentMatrix[1]
	// xmm2 = m[3][2] * currentMatrix[2]
	// xmm3 = m[3][3] * currentMatrix[3]
	mulps xmm0, xmm4
	mulps xmm1, xmm5
	mulps xmm2, xmm6
	mulps xmm3, xmm7

	// currentMatrix[3] = xmm0 + xmm1 + xmm2 + xmm3
	addps xmm0, xmm1
	addps xmm2, xmm3
	addps xmm0, xmm2
	movaps [eax + 3 * 16], xmm0
	ret
	ALIGN 16
}
}

// Address: 0x001BAE90
// Status: matching
// Multiply the matrix at the top of the stack and m, replacing the former: MultiMatrix with the order swapped
__declspec(naked) void __fastcall MultiMatrixReverse(D3DMATRIX * m) {
__asm {
	mov eax, g_lplpCurrentMatrix
	mov eax, [eax]

	// xmm4 = m[0]
	// xmm5 = m[1]
	// xmm6 = m[2]
	// xmm7 = m[3]
	movups xmm4, [ecx + 0 * 16]
	movups xmm5, [ecx + 1 * 16]
	movups xmm6, [ecx + 2 * 16]
	movups xmm7, [ecx + 3 * 16]

	// xmm0 = currentMatrix[0][0]
	// xmm1 = currentMatrix[0][1]
	// xmm2 = currentMatrix[0][2]
	movss xmm0, [eax + (0 * 16) + (0 * 4)]
	movss xmm1, [eax + (0 * 16) + (1 * 4)]
	movss xmm2, [eax + (0 * 16) + (2 * 4)]

	shufps xmm0, xmm0, 0
	shufps xmm1, xmm1, 0
	shufps xmm2, xmm2, 0

	// xmm0 = currentMatrix[0] * m[0][0]
	// xmm1 = currentMatrix[1] * m[0][1]
	// xmm2 = currentMatrix[2] * m[0][2]
	mulps xmm0, xmm4
	mulps xmm1, xmm5
	mulps xmm2, xmm6

	// currentMatrix[0] = xmm0 + xmm1 + xmm2
	addps xmm0, xmm1
	addps xmm0, xmm2
	movaps [eax + 0 * 16], xmm0

	// xmm0 = currentMatrix[1][0]
	// xmm1 = currentMatrix[1][1]
	// xmm2 = currentMatrix[1][2]
	movss xmm0, [eax + (1 * 16) + (0 * 4)]
	movss xmm1, [eax + (1 * 16) + (1 * 4)]
	movss xmm2, [eax + (1 * 16) + (2 * 4)]

	shufps xmm0, xmm0, 0
	shufps xmm1, xmm1, 0
	shufps xmm2, xmm2, 0

	// xmm0 = currentMatrix[0] * m[1][0]
	// xmm1 = currentMatrix[1] * m[1][1]
	// xmm2 = currentMatrix[2] * m[1][2]
	mulps xmm0, xmm4
	mulps xmm1, xmm5
	mulps xmm2, xmm6

	// currentMatrix[1] = xmm0 + xmm1 + xmm2
	addps xmm0, xmm1
	addps xmm0, xmm2
	movaps [eax + 1 * 16], xmm0

	// xmm0 = currentMatrix[2][0]
	// xmm1 = currentMatrix[2][1]
	// xmm2 = currentMatrix[2][2]
	movss xmm0, [eax + (2 * 16) + (0 * 4)]
	movss xmm1, [eax + (2 * 16) + (1 * 4)]
	movss xmm2, [eax + (2 * 16) + (2 * 4)]

	shufps xmm0, xmm0, 0
	shufps xmm1, xmm1, 0
	shufps xmm2, xmm2, 0

	// xmm0 = currentMatrix[0] * m[2][0]
	// xmm1 = currentMatrix[1] * m[2][1]
	// xmm2 = currentMatrix[2] * m[2][2]
	mulps xmm0, xmm4
	mulps xmm1, xmm5
	mulps xmm2, xmm6

	// currentMatrix[2] = xmm0 + xmm1 + xmm2
	addps xmm0, xmm1
	addps xmm0, xmm2
	movaps [eax + 2 * 16], xmm0

	// xmm0 = currentMatrix[3][0]
	// xmm1 = currentMatrix[3][1]
	// xmm2 = currentMatrix[3][2]
	// xmm3 = currentMatrix[3][3]
	movss xmm0, [eax + (3 * 16) + (0 * 4)]
	movss xmm1, [eax + (3 * 16) + (1 * 4)]
	movss xmm2, [eax + (3 * 16) + (2 * 4)]
	movss xmm3, [eax + (3 * 16) + (3 * 4)]

	shufps xmm0, xmm0, 0
	shufps xmm1, xmm1, 0
	shufps xmm2, xmm2, 0
	shufps xmm3, xmm3, 0

	// xmm0 = currentMatrix[0] * m[3][0]
	// xmm1 = currentMatrix[1] * m[3][1]
	// xmm2 = currentMatrix[2] * m[3][2]
	// xmm3 = currentMatrix[3] * m[3][3]
	mulps xmm0, xmm4
	mulps xmm1, xmm5
	mulps xmm2, xmm6
	mulps xmm3, xmm7

	// currentMatrix[3] = xmm0 + xmm1 + xmm2 + xmm3
	addps xmm0, xmm1
	addps xmm2, xmm3
	addps xmm0, xmm2
	movaps [eax + 3 * 16], xmm0
	ret
	ALIGN 16
}
}

// Address: 0x001BAF70
// Status: matching
// Turns the current matrix into the view from one point towards another, rolled by the angle: the translation goes by
// -from, and turns about y, x and z are multiplied in. A view nearly straight up or down turns about x before y.
__declspec(naked) void __fastcall LookAt(D3DVECTOR * from, D3DVECTOR * to, int angle) {
__asm {
	mov eax, g_lplpCurrentMatrix
	mov eax, [eax]

	// currentMatrix[3] = currentMatrix[3] - from
	movss xmm0, [eax + (3 * 16) + (0 * 4)]
	movss xmm1, [eax + (3 * 16) + (1 * 4)]
	movss xmm2, [eax + (3 * 16) + (2 * 4)]
	subss xmm0, [ecx + 0 * 4]
	subss xmm1, [ecx + 1 * 4]
	subss xmm2, [ecx + 2 * 4]
	movss [eax + (3 * 16) + (0 * 4)], xmm0
	movss [eax + (3 * 16) + (1 * 4)], xmm1
	movss [eax + (3 * 16) + (2 * 4)], xmm2

	// scratchVectors[1][2] = to[0] - from[0]
	// scratchVectors[0][1] = to[1] - from[1]
	// scratchVectors[1][0] = to[2] - from[2]
	movss xmm0, [edx + 0 * 4]
	movss xmm1, [edx + 1 * 4]
	movss xmm2, [edx + 2 * 4]
	subss xmm0, [ecx + 0 * 4]
	subss xmm1, [ecx + 1 * 4]
	subss xmm2, [ecx + 2 * 4]
	movss [g_MMatrixScratchVectors + (1 * 16) + (2 * 4)], xmm0
	movss [g_MMatrixScratchVectors + (0 * 16) + (1 * 4)], xmm1
	movss [g_MMatrixScratchVectors + (1 * 16) + (0 * 4)], xmm2

	// scratchVectors[1][3] = (to[0] - from[0])^2
	// scratchVectors[0][2] = (to[1] - from[1])^2
	// scratchVectors[1][1] = (to[2] - from[2])^2
	mulss xmm0, xmm0
	mulss xmm1, xmm1
	mulss xmm2, xmm2
	movss [g_MMatrixScratchVectors + (1 * 16) + (3 * 4)], xmm0
	movss [g_MMatrixScratchVectors + (0 * 16) + (2 * 4)], xmm1
	movss [g_MMatrixScratchVectors + (1 * 16) + (1 * 4)], xmm2

	// 1 / the distance along the ground, against 1 / 0.3
	addss xmm0, xmm2
	rsqrtss xmm0, xmm0
	comiss xmm0, g_lookAtDistances
	ja near_vertical

	rcpss xmm2, xmm0
	movss xmm1, xmm0
	movss [g_MMatrixScratchVectors + (0 * 16) + (3 * 4)], xmm2
	mulss xmm0, [g_MMatrixScratchVectors + (1 * 16) + (2 * 4)]
	mulss xmm1, [g_MMatrixScratchVectors + (1 * 16) + (0 * 4)]
	movss xmm2, xmm0
	xorps xmm2, g_fNegZeros

	// lookAt = [xmm1, 0, xmm0]
	//          [0,    1,    0]
	//          [xmm2, 0, xmm1]
	mov eax, g_lpMMatrixLookAt
	mov ecx, 0 // 0.0f
	mov edx, 0x3F800000 // 1.0f
	movss [eax + (0 * 16) + (0 * 4)], xmm1
	mov   [eax + (0 * 16) + (1 * 4)], ecx
	movss [eax + (0 * 16) + (2 * 4)], xmm0
	mov   [eax + (1 * 16) + (0 * 4)], ecx
	mov   [eax + (1 * 16) + (1 * 4)], edx
	mov   [eax + (1 * 16) + (2 * 4)], ecx
	movss [eax + (2 * 16) + (0 * 4)], xmm2
	mov   [eax + (2 * 16) + (1 * 4)], ecx
	movss [eax + (2 * 16) + (2 * 4)], xmm1

	// MultiMatrixReverse(lookAt)
	mov ecx, eax
	call MultiMatrixReverse

	// xmm0 = 1 / distance * scratchVectors[0][1]
	// xmm1 = 1 / distance * scratchVectors[0][3]
	// xmm2 = -xmm0
	movss xmm0, [g_MMatrixScratchVectors + (1 * 16) + (3 * 4)]
	addss xmm0, [g_MMatrixScratchVectors + (0 * 16) + (2 * 4)]
	addss xmm0, [g_MMatrixScratchVectors + (1 * 16) + (1 * 4)]
	rsqrtss xmm0, xmm0
	movss xmm1, xmm0
	mulss xmm0, [g_MMatrixScratchVectors + (0 * 16) + (1 * 4)]
	mulss xmm1, [g_MMatrixScratchVectors + (0 * 16) + (3 * 4)]
	movss xmm2, xmm0
	xorps xmm2, g_fNegZeros

	// lookAt = [1,    0,    0]
	//          [0, xmm1, xmm0]
	//          [0, xmm2, xmm1]
	mov eax, g_lpMMatrixLookAt
	mov edx, 0x3F800000 // 1.0f
	mov ecx, 0 // 0.0f
	mov   [eax + (0 * 16) + (0 * 4)], edx
	mov   [eax + (0 * 16) + (1 * 4)], ecx
	mov   [eax + (0 * 16) + (2 * 4)], ecx
	mov   [eax + (1 * 16) + (0 * 4)], ecx
	movss [eax + (1 * 16) + (1 * 4)], xmm1
	movss [eax + (1 * 16) + (2 * 4)], xmm0
	mov   [eax + (2 * 16) + (0 * 4)], ecx
	movss [eax + (2 * 16) + (1 * 4)], xmm2
	movss [eax + (2 * 16) + (2 * 4)], xmm1

	// MultiMatrixReverse(lookAt)
	mov ecx, eax
	call MultiMatrixReverse

	jmp turned
	ALIGN 16
near_vertical:
	addss xmm1, xmm2
	rsqrtss xmm0, xmm1
	rcpss xmm2, xmm0
	movss xmm1, xmm0
	movss [g_MMatrixScratchVectors + (0 * 16) + (3 * 4)], xmm2
	mulss xmm0, [g_MMatrixScratchVectors + (0 * 16) + (1 * 4)]
	mulss xmm1, [g_MMatrixScratchVectors + (1 * 16) + (0 * 4)]
	movss xmm2, xmm0
	xorps xmm2, g_fNegZeros

	// lookAt = [1,    0,    0]
	//          [0, xmm1, xmm0]
	//          [0, xmm2, xmm1]
	mov eax, g_lpMMatrixLookAt
	mov edx, 0x3F800000 // 1.0f
	mov ecx, 0 // 0.0f
	mov   [eax + (0 * 16) + (0 * 4)], edx
	mov   [eax + (0 * 16) + (1 * 4)], ecx
	mov   [eax + (0 * 16) + (2 * 4)], ecx
	mov   [eax + (1 * 16) + (0 * 4)], ecx
	movss [eax + (1 * 16) + (1 * 4)], xmm1
	movss [eax + (1 * 16) + (2 * 4)], xmm0
	mov   [eax + (2 * 16) + (0 * 4)], ecx
	movss [eax + (2 * 16) + (1 * 4)], xmm2
	movss [eax + (2 * 16) + (2 * 4)], xmm1

	// MultiMatrixReverse(lookAt)
	mov ecx, eax
	call MultiMatrixReverse

	// xmm0 = 1 / distance * scratchVectors[1][2]
	// xmm1 = 1 / distance * scratchVectors[0][3]
	// xmm2 = -xmm0
	movss xmm0, [g_MMatrixScratchVectors + (1 * 16) + (3 * 4)]
	addss xmm0, [g_MMatrixScratchVectors + (0 * 16) + (2 * 4)]
	addss xmm0, [g_MMatrixScratchVectors + (1 * 16) + (1 * 4)]
	rsqrtss xmm0, xmm0
	movss xmm1, xmm0
	mulss xmm0, [g_MMatrixScratchVectors + (1 * 16) + (2 * 4)]
	mulss xmm1, [g_MMatrixScratchVectors + (0 * 16) + (3 * 4)]
	movss xmm2, xmm0
	xorps xmm2, g_fNegZeros

	// lookAt = [xmm1, 0, xmm0]
	//          [0,    1,    0]
	//          [xmm2, 0, xmm1]
	mov eax, g_lpMMatrixLookAt
	mov ecx, 0 // 0.0f
	mov edx, 0x3F800000 // 1.0f
	movss [eax + (0 * 16) + (0 * 4)], xmm1
	mov   [eax + (0 * 16) + (1 * 4)], ecx
	movss [eax + (0 * 16) + (2 * 4)], xmm0
	mov   [eax + (1 * 16) + (0 * 4)], ecx
	mov   [eax + (1 * 16) + (1 * 4)], edx
	mov   [eax + (1 * 16) + (2 * 4)], ecx
	movss [eax + (2 * 16) + (0 * 4)], xmm2
	mov   [eax + (2 * 16) + (1 * 4)], ecx
	movss [eax + (2 * 16) + (2 * 4)], xmm1

	// MultiMatrixReverse(lookAt)
	mov ecx, eax
	call MultiMatrixReverse

	turned:
	// return now if the angle is zero
	mov ecx, [esp + 4]
	test ecx, ecx
	jne short roll
	ret 4 // clean up angle (from/to are in ecx and edx)
	ALIGN 16
roll:
	// the entry of the angle, of 8 bytes
	sar ecx, 1
	and ecx, 0x7FF8
	add ecx, s_lpSinCosTable
	fld dword ptr [ecx]     // sine
	fld dword ptr [ecx + 4] // cosine

	// lookAt = [cos(a), -sin(a), 0]
	//          [sin(a),  cos(a), 0]
	//          [0,       0,      1]
	mov eax, g_lpMMatrixLookAt
	mov ecx, 0
	mov edx, 0x3F800000
	mov  [eax + (0 * 16) + (2 * 4)], ecx
	mov  [eax + (1 * 16) + (2 * 4)], ecx
	mov  [eax + (2 * 16) + (0 * 4)], ecx
	mov  [eax + (2 * 16) + (1 * 4)], ecx
	mov  [eax + (2 * 16) + (2 * 4)], edx
	fst  dword ptr [eax + (0 * 16) + (0 * 4)] // cos(a)
	fstp dword ptr [eax + (1 * 16) + (1 * 4)] // cos(a)
	fst  dword ptr [eax + (1 * 16) + (0 * 4)] // sin(a)
	fchs
	fstp dword ptr [eax + (0 * 16) + (1 * 4)] // -sin(a)

	// MultiMatrixReverse(lookAt)
	mov ecx, eax
	call MultiMatrixReverse
	ret 4
	ALIGN 16
}
}

// Address: 0x001BB230
// Status: matching
// Scale the current matrix by the given value in each dimension
__declspec(naked) void Scale(float x, float y, float z) {
__asm {
	mov eax, g_lplpCurrentMatrix

	// load parameters
	movss xmm0, [esp + 1 * 4] // xmm0 = x
	movss xmm1, [esp + 2 * 4] // xmm1 = y
	movss xmm2, [esp + 3 * 4] // xmm2 = z
	mov eax, [eax]

	// move parameters into all 4 lanes of XMM registers
	shufps xmm0, xmm0, 0
	shufps xmm1, xmm1, 0
	shufps xmm2, xmm2, 0

	mulps xmm0, [eax + 0 * 16]
	mulps xmm1, [eax + 1 * 16]
	mulps xmm2, [eax + 2 * 16]

	movaps [eax + 0 * 16], xmm0
	movaps [eax + 1 * 16], xmm1
	movaps [eax + 2 * 16], xmm2
	ret
	ALIGN 16
}
}

// Address: 0x001BB270
// Status: matching
// Scale the current matrix by the given value in each dimension (x, y, z)
__declspec(naked) void __fastcall ScaleCoord(float * v) {
__asm {
	mov eax, g_lplpCurrentMatrix
	mov eax, [eax]

	// load v
	movss xmm0, [ecx + 0 * 4] // xmm0 = v[0]
	movss xmm1, [ecx + 1 * 4] // xmm1 = v[1]
	movss xmm2, [ecx + 2 * 4] // xmm2 = v[2]

	// move v into all 4 lanes of XMM registers
	shufps xmm0, xmm0, 0
	shufps xmm1, xmm1, 0
	shufps xmm2, xmm2, 0

	mulps xmm0, [eax + 0 * 16]
	mulps xmm1, [eax + 1 * 16]
	mulps xmm2, [eax + 2 * 16]

	movaps [eax + 0 * 16], xmm0
	movaps [eax + 1 * 16], xmm1
	movaps [eax + 2 * 16], xmm2
	ret
	ALIGN 16
}
}

// Address: 0x001BB2B0
// Status: matching
// Scale the current matrix by the given value
__declspec(naked) void ProportionalScale(float a) {
__asm {
	mov eax, g_lplpCurrentMatrix

	// load a into all 4 lanes of XMM0
	movss xmm0, [esp + 1 * 4]
	shufps xmm0, xmm0, 0

	movaps xmm1, xmm0
	movaps xmm2, xmm0

	mov eax, [eax]

	mulps xmm0, [eax + 0 * 16]
	mulps xmm1, [eax + 1 * 16]
	mulps xmm2, [eax + 2 * 16]

	movaps [eax + 0 * 16], xmm0
	movaps [eax + 1 * 16], xmm1
	movaps [eax + 2 * 16], xmm2
	ret
	ALIGN 16
}
}

// Address: 0x001BB2E0
// Status: matching
// Rotate the current matrix by the given 16-bit angle about the x-axis
__declspec(naked) void __fastcall RotateX(int angle) {
__asm {
	// no turn for an angle of 0
	test ecx, ecx
	je short done

	mov eax, g_lplpCurrentMatrix

	// the entry of the angle, of 8 bytes
	sar ecx, 1
	and ecx, 0x7FF8
	add ecx, s_lpSinCosTable

	// load sin/cos values from table
	movss xmm0, [ecx + 4] // xmm0 = cos
	movss xmm1, [ecx]     // xmm1 = sin

	mov eax, [eax]

	// move sin/cos values to all 4 lanes of XMM registers
	shufps xmm0, xmm0, 0
	shufps xmm1, xmm1, 0

	movaps xmm2, xmm0
	movaps xmm3, xmm1

	// currentMatrix[1] = (cos(angle) * currentMatrix[1]) + (sin(angle) * currentMatrix[2])
	// currentMatrix[2] = (cos(angle) * currentMatrix[2]) - (sin(angle) * currentMatrix[1])
	mulps xmm0, [eax + 1 * 16]
	mulps xmm1, [eax + 2 * 16]
	mulps xmm2, [eax + 2 * 16]
	mulps xmm3, [eax + 1 * 16]
	addps xmm0, xmm1
	subps xmm2, xmm3
	movaps [eax + 1 * 16], xmm0
	movaps [eax + 2 * 16], xmm2

done:
	ret
	ALIGN 16
}
}

// Address: 0x001BB330
// Status: matching
// Rotate the current matrix by the given 16-bit angle about the y-axis
__declspec(naked) void __fastcall RotateY(int angle) {
__asm {
	// no turn for an angle of 0
	test ecx, ecx
	je short done

	mov eax, g_lplpCurrentMatrix

	// the entry of the angle, of 8 bytes
	sar ecx, 1
	and ecx, 0x7FF8
	add ecx, s_lpSinCosTable

	// load sin/cos values from table
	movss xmm0, [ecx + 4] // xmm0 = cos
	movss xmm1, [ecx]     // xmm1 = sin

	mov eax, [eax]

	// move sin/cos values to all 4 lanes of XMM registers
	shufps xmm0, xmm0, 0
	shufps xmm1, xmm1, 0

	movaps xmm2, xmm0
	movaps xmm3, xmm1

	// currentMatrix[0] = (cos(angle) * currentMatrix[0]) - (sin(angle) * currentMatrix[2])
	// currentMatrix[2] = (cos(angle) * currentMatrix[2]) + (sin(angle) * currentMatrix[0])
	mulps xmm0, [eax + 0 * 16]
	mulps xmm1, [eax + 2 * 16]
	mulps xmm2, [eax + 2 * 16]
	mulps xmm3, [eax + 0 * 16]
	subps xmm0, xmm1
	addps xmm2, xmm3
	movaps [eax + 0 * 16], xmm0
	movaps [eax + 2 * 16], xmm2

done:
	ret
	ALIGN 16
}
}

// Address: 0x001BB380
// Status: matching
// Rotate the current matrix by the given 16-bit angle about the z-axis
__declspec(naked) void __fastcall RotateZ(int angle) {
__asm {
	// no turn for an angle of 0
	test ecx, ecx
	je short done

	mov eax, g_lplpCurrentMatrix

	// the entry of the angle, of 8 bytes
	sar ecx, 1
	and ecx, 0x7FF8
	add ecx, s_lpSinCosTable

	// load sin/cos values from table
	movss xmm0, [ecx + 4] // xmm0 = cos
	movss xmm1, [ecx]     // xmm1 = sin

	mov eax, [eax]

	// move sin/cos values to all 4 lanes of XMM registers
	shufps xmm0, xmm0, 0
	shufps xmm1, xmm1, 0

	movaps xmm2, xmm0
	movaps xmm3, xmm1

	// currentMatrix[0] = (cos(angle) * currentMatrix[0]) + (sin(angle) * currentMatrix[1])
	// currentMatrix[1] = (cos(angle) * currentMatrix[1]) - (sin(angle) * currentMatrix[0])
	mulps xmm0, [eax + 0 * 16]
	mulps xmm1, [eax + 1 * 16]
	mulps xmm2, [eax + 1 * 16]
	mulps xmm3, [eax + 0 * 16]
	addps xmm0, xmm1
	subps xmm2, xmm3
	movaps [eax + 0 * 16], xmm0
	movaps [eax + 1 * 16], xmm2

done:
	ret
	ALIGN 16
}
}

// Address: 0x001BB3D0
// Status: matching
// Set the non-translation part of the current matrix to the identity matrix
__declspec(naked) void IdentityRotate() {
__asm {
	mov eax, g_lplpCurrentMatrix
	mov eax, [eax]

	// both cache lines of the matrix
	prefetchnta [eax]
	prefetchnta [eax + 32]

	// ecx = 0.0f, edx = 1.0f
	mov ecx, 0
	mov edx, 0x3F800000

	// [1.0f, 0.0f, 0.0f, 0.0f]
	mov [eax +  0 * 4], edx
	mov [eax +  1 * 4], ecx
	mov [eax +  2 * 4], ecx
	mov [eax +  3 * 4], ecx

	// [0.0f, 1.0f, 0.0f, 0.0f]
	mov [eax +  4 * 4], ecx
	mov [eax +  5 * 4], edx
	mov [eax +  6 * 4], ecx
	mov [eax +  7 * 4], ecx

	// [0.0f, 0.0f, 1.0f, 0.0f]
	mov [eax +  8 * 4], ecx
	mov [eax +  9 * 4], ecx
	mov [eax + 10 * 4], edx
	mov [eax + 11 * 4], ecx
	ret
	ALIGN 16
}
}

// Address: 0x001BB410
// Status: matching
// Pull the translation vector from the current matrix
__declspec(naked) void __fastcall GetTranslate(D3DVECTOR * out) {
__asm {
	mov eax, g_lplpCurrentMatrix
	mov eax, [eax]

	// load currentMatrix[3]
	fld dword ptr [eax + (3 * 16) + (0 * 4)]
	mov edx, [eax + (3 * 16) + (1 * 4)]
	mov eax, [eax + (3 * 16) + (2 * 4)]

	// out = currentMatrix[3]
	fstp dword ptr [ecx + (0 * 4)]
	mov [ecx + (1 * 4)], edx
	mov [ecx + (2 * 4)], eax
	ret
}
}

// Address: 0x001BB430
// Status: matching
// Set the translation part of the current matrix
__declspec(naked) void __fastcall SetTranslate(float * v) {
__asm {
	mov eax, g_lplpCurrentMatrix
	mov eax, [eax]

	// v == NULL?
	test ecx, ecx
	je short zero_vector

	// load v
	fld dword ptr [ecx + 0 * 4]
	mov edx, [ecx + 1 * 4]
	mov ecx, [ecx + 2 * 4]

	// currentMatrix[3] = v
	fstp dword ptr [eax + (3 * 16) + (0 * 4)]
	mov [eax + (3 * 16) + (1 * 4)], edx
	mov [eax + (3 * 16) + (2 * 4)], ecx
	ret

zero_vector:
	// currentMatrix[3] = [0, 0, 0, ?]
	mov [eax + (3 * 16) + (0 * 4)], ecx
	mov [eax + (3 * 16) + (1 * 4)], ecx
	mov [eax + (3 * 16) + (2 * 4)], ecx
	ret
}
}

// Address: 0x001BB460
// Status: matching
// Invert the current matrix in place, by Gauss-Jordan elimination
__declspec(naked) void InverseMatrix() {
__asm {
	mov eax, g_lplpCurrentMatrix
	mov eax, [eax]

	// currentMatrix[0]
	xorps xmm7, xmm7
	movaps xmm0, [eax + 0 * 16]
	rcpss xmm1, xmm0
	shufps xmm1, xmm1, 0
	mulps xmm0, xmm1
	movss xmm0, xmm1
	movaps [eax + 0 * 16], xmm0

	// currentMatrix[1]
	movaps xmm1, [eax + 1 * 16]
	movss xmm2, xmm1
	movss xmm1, xmm7
	shufps xmm2, xmm2, 0
	mulps xmm2, xmm0
	subps xmm1, xmm2
	movaps [eax + 1 * 16], xmm1

	// currentMatrix[2]
	movaps xmm1, [eax + 2 * 16]
	movss xmm2, xmm1
	movss xmm1, xmm7
	shufps xmm2, xmm2, 0
	mulps xmm2, xmm0
	subps xmm1, xmm2
	movaps [eax + 2 * 16], xmm1

	// currentMatrix[3]
	movaps xmm1, [eax + 3 * 16]
	movss xmm2, xmm1
	movss xmm1, xmm7
	shufps xmm2, xmm2, 0
	mulps xmm2, xmm0
	subps xmm1, xmm2
	movaps [eax + 3 * 16], xmm1

	movaps xmm0, [eax + 1 * 16]
	shufps xmm0, xmm0, 0xE1
	rcpss xmm1, xmm0
	shufps xmm1, xmm1, 0
	mulps xmm0, xmm1
	movss xmm0, xmm1

	// currentMatrix[0] lanes 0xe1
	movaps xmm1, [eax + 0 * 16]
	shufps xmm1, xmm1, 0xE1
	movss xmm2, xmm1
	movss xmm1, xmm7
	shufps xmm2, xmm2, 0
	mulps xmm2, xmm0
	subps xmm1, xmm2
	shufps xmm1, xmm1, 0xE1
	movaps [eax + 0 * 16], xmm1

	// currentMatrix[2] lanes 0xe1
	movaps xmm1, [eax + 2 * 16]
	shufps xmm1, xmm1, 0xE1
	movss xmm2, xmm1
	movss xmm1, xmm7
	shufps xmm2, xmm2, 0
	mulps xmm2, xmm0
	subps xmm1, xmm2
	shufps xmm1, xmm1, 0xE1
	movaps [eax + 2 * 16], xmm1

	// currentMatrix[3] lanes 0xe1
	movaps xmm1, [eax + 3 * 16]
	shufps xmm1, xmm1, 0xE1
	movss xmm2, xmm1
	movss xmm1, xmm7
	shufps xmm2, xmm2, 0
	mulps xmm2, xmm0
	subps xmm1, xmm2
	shufps xmm1, xmm1, 0xE1
	movaps [eax + 3 * 16], xmm1

	// currentMatrix[1] lanes 0xe1
	shufps xmm0, xmm0, 0xE1
	movaps [eax + 1 * 16], xmm0

	movaps xmm0, [eax + 2 * 16]
	shufps xmm0, xmm0, 0xC6
	rcpss xmm1, xmm0
	shufps xmm1, xmm1, 0
	mulps xmm0, xmm1
	movss xmm0, xmm1

	// currentMatrix[0] lanes 0xc6
	movaps xmm1, [eax + 0 * 16]
	shufps xmm1, xmm1, 0xC6
	movss xmm2, xmm1
	movss xmm1, xmm7
	shufps xmm2, xmm2, 0
	mulps xmm2, xmm0
	subps xmm1, xmm2
	shufps xmm1, xmm1, 0xC6
	movaps [eax + 0 * 16], xmm1

	// currentMatrix[1] lanes 0xc6
	movaps xmm1, [eax + 1 * 16]
	shufps xmm1, xmm1, 0xC6
	movss xmm2, xmm1
	movss xmm1, xmm7
	shufps xmm2, xmm2, 0
	mulps xmm2, xmm0
	subps xmm1, xmm2
	shufps xmm1, xmm1, 0xC6
	movaps [eax + 1 * 16], xmm1

	// currentMatrix[3] lanes 0xc6
	movaps xmm1, [eax + 3 * 16]
	shufps xmm1, xmm1, 0xC6
	movss xmm2, xmm1
	movss xmm1, xmm7
	shufps xmm2, xmm2, 0
	mulps xmm2, xmm0
	subps xmm1, xmm2
	shufps xmm1, xmm1, 0xC6
	movaps [eax + 3 * 16], xmm1

	// currentMatrix[2] lanes 0xc6
	shufps xmm0, xmm0, 0xC6
	movaps [eax + 2 * 16], xmm0
	ret
	ALIGN 16
}
}

// Address: 0x001BB5E0
// Status: matching
// Turn the current matrix into its transpose
__declspec(naked) void TransposeMatrix() {
__asm {
	mov eax, g_lplpCurrentMatrix
	mov eax, [eax]

	// currentMatrix[0][1] swaps with currentMatrix[1][0]
	mov ecx, [eax + (0 * 16) + (1 * 4)]
	mov edx, [eax + (1 * 16) + (0 * 4)]
	mov [eax + (1 * 16) + (0 * 4)], ecx
	mov [eax + (0 * 16) + (1 * 4)], edx

	// currentMatrix[0][2] swaps with currentMatrix[2][0]
	mov ecx, [eax + (0 * 16) + (2 * 4)]
	mov edx, [eax + (2 * 16) + (0 * 4)]
	mov [eax + (2 * 16) + (0 * 4)], ecx
	mov [eax + (0 * 16) + (2 * 4)], edx

	// currentMatrix[0][3] swaps with currentMatrix[3][0]
	mov ecx, [eax + (0 * 16) + (3 * 4)]
	mov edx, [eax + (3 * 16) + (0 * 4)]
	mov [eax + (3 * 16) + (0 * 4)], ecx
	mov [eax + (0 * 16) + (3 * 4)], edx

	// currentMatrix[1][2] swaps with currentMatrix[2][1]
	mov ecx, [eax + (1 * 16) + (2 * 4)]
	mov edx, [eax + (2 * 16) + (1 * 4)]
	mov [eax + (2 * 16) + (1 * 4)], ecx
	mov [eax + (1 * 16) + (2 * 4)], edx

	// currentMatrix[1][3] swaps with currentMatrix[3][1]
	mov ecx, [eax + (1 * 16) + (3 * 4)]
	mov edx, [eax + (3 * 16) + (1 * 4)]
	mov [eax + (3 * 16) + (1 * 4)], ecx
	mov [eax + (1 * 16) + (3 * 4)], edx

	// currentMatrix[2][3] swaps with currentMatrix[3][2]
	mov ecx, [eax + (2 * 16) + (3 * 4)]
	mov edx, [eax + (3 * 16) + (2 * 4)]
	mov [eax + (3 * 16) + (2 * 4)], ecx
	mov [eax + (2 * 16) + (3 * 4)], edx
	ret
}
}

// Address: 0x001BB630
// Status: matching
// Shift the current matrix's x translation by a
__declspec(naked) void TranslateX(float a) {
__asm {
	mov eax, g_lplpCurrentMatrix
	mov eax, [eax]

	// move a into all 4 lanes of XMM0
	movss xmm0, [esp + 1 * 4]
	shufps xmm0, xmm0, 0

	// currentMatrix[3] = a * currentMatrix[0] + currentMatrix[3]
	mulps xmm0, [eax + 0 * 16]
	addps xmm0, [eax + 3 * 16]
	movaps [eax + 3 * 16], xmm0
	ret
	ALIGN 16
}
}

// Address: 0x001BB650
// Status: matching
// Shift the current matrix's y translation by a
__declspec(naked) void TranslateY(float a) {
__asm {
	mov eax, g_lplpCurrentMatrix
	mov eax, [eax]

	// move a into all 4 lanes of XMM0
	movss xmm0, [esp + 1 * 4]
	shufps xmm0, xmm0, 0

	// currentMatrix[3] = a * currentMatrix[1] + currentMatrix[3]
	mulps xmm0, [eax + 1 * 16]
	addps xmm0, [eax + 3 * 16]
	movaps [eax + 3 * 16], xmm0
	ret
	ALIGN 16
}
}

// Address: 0x001BB670
// Status: matching
// Shift the current matrix's z translation by a
__declspec(naked) void TranslateZ(float a) {
__asm {
	mov eax, g_lplpCurrentMatrix
	mov eax, [eax]

	// move a into all 4 lanes of XMM0
	movss xmm0, [esp + 1 * 4]
	shufps xmm0, xmm0, 0

	// currentMatrix[3] = a * currentMatrix[2] + currentMatrix[3]
	mulps xmm0, [eax + 2 * 16]
	addps xmm0, [eax + 3 * 16]
	movaps [eax + 3 * 16], xmm0
	ret
	ALIGN 16
}
}

// Address: 0x001BB690
// Status: matching
HRESULT __stdcall MMatrix_Initialize(DWORD dwMatrixCount) {
// Makes a stack of at least so many matrices, all identities, with two for the assembly's own use below it.
	DWORD  i    = (dwMatrixCount + 1) & 0xFFFFFFFE; // Round up
	FLOAT *mats = (FLOAT *)VirtualAlloc(
		NULL,
		(i + 2) * (sizeof *mats) * 16,
		MEM_COMMIT|MEM_RESERVE,
		PAGE_READWRITE
	);
	if (mats != NULL) {
		FLOAT *mat = mats + 2 * 16;

		for (; i > 0; i--) {
			FLOAT *entry = mat;

			for (DWORD j = 0; j < 16; j++) {
				*entry  = 0;
				entry  += 1;
			}

			mat[15] = 1;
			mat[10] = 1;
			mat[ 5] = 1;
			mat[ 0] = 1;
			mat += 16;
		}

		g_lpMatrixStackAllocation = mats;
		g_lpMatrixStackHead       = mats + 32;
		g_lpMatrixStackBase       = mats;
		g_lplpCurrentMatrix       = &g_lpMatrixStackHead;

		return ERROR_SUCCESS;
	}

	return E_OUTOFMEMORY;
}

// Address: 0x001BB720
// Status: matching
void __stdcall MMatrix_Uninitialize() {
	if (g_lpMatrixStackAllocation != NULL) {
		VirtualFree(g_lpMatrixStackAllocation, 0, MEM_RELEASE);
		g_lpMatrixStackAllocation = NULL;
	}

	g_lpMatrixStackBase = NULL;
	g_lplpCurrentMatrix = NULL;
}

// Address: 0x001BB750
// Status: matching
SMVersion * __stdcall MMatrix_ExportLibrary() {
	g_MMatrixExport.m_lplpCurrentMatrix = g_lplpCurrentMatrix;
	g_MMatrixExport.m_Version.m_dwVersion = 0x200;
	g_MMatrixExport.m_lpMatrixStack = g_lpMatrixStackBase;
	return &g_MMatrixExport.m_Version;
}

// Address: 0x001BB780
// Status: matching
DWORD __stdcall MMatrix_ImportLibrary(SMMatrixExport * lpState) {
// Takes the stack of another copy of the library, if that has the version of this one.
	if (lpState->m_Version.m_wVersionMinor == 0) {
		if ((lpState->m_Version).m_cVersionMajor == 2) {
			g_lplpCurrentMatrix = lpState->m_lplpCurrentMatrix;
			g_lpMatrixStackBase = lpState->m_lpMatrixStack;
			return S_OK;
		} else return E_FAIL;
	} else return E_UNEXPECTED;

}

// Address: 0x001BB7C0
// Status: matching
// Rotate the current matrix by a quaternion
// The matrix of the quaternion is built at the bottom of the stack and applied to the current matrix.
__declspec(naked) void __fastcall RotateQuaternion(MGLQUATERNION * q) {
__asm {
	mov edx, g_lplpCurrentMatrix
	mov eax, ecx

	// ecx  = 1
	// xmm4 = 1.0f
	mov ecx, 1
	cvtsi2ss xmm4, ecx

	// ecx = g_lpMatrixStackBase
	mov edx, [edx]
	mov ecx, g_lpMatrixStackBase

	// 1. build a rotation matrix in matrixStackBase from the quaternion
	// xmm0 = 2x^2
	// xmm1 = 2y^2
	// xmm2 = 2z^2
	movss xmm0, [eax + 1 * 4]
	movss xmm1, [eax + 2 * 4]
	movss xmm2, [eax + 3 * 4]
	mulss xmm0, xmm0
	mulss xmm1, xmm1
	mulss xmm2, xmm2
	addss xmm0, xmm0
	addss xmm1, xmm1
	addss xmm2, xmm2

	// matrixStackBase[0][0] = 1 - 2y^2 - 2z^2
	// matrixStackBase[1][1] = 1 - 2z^2 - 2x^2
	// matrixStackBase[2][2] = 1 - 2x^2 - 2y^2
	movss xmm5, xmm4
	movss xmm6, xmm4
	subss xmm4, xmm1
	subss xmm5, xmm2
	subss xmm6, xmm0
	subss xmm4, xmm2
	subss xmm5, xmm0
	subss xmm6, xmm1
	movss [ecx + (0 * 16) + (0 * 4)], xmm4
	movss [ecx + (1 * 16) + (1 * 4)], xmm5
	movss [ecx + (2 * 16) + (2 * 4)], xmm6

	// matrixStackBase[0][1] = 2xy - 2wz
	// matrixStackBase[1][0] = 2xy + 2wz
	movss xmm7, [eax + 0 * 4]
	movss xmm4, [eax + 1 * 4]
	movss xmm5, [eax + 2 * 4]
	movss xmm6, [eax + 3 * 4]
	movss xmm0, xmm4
	movss xmm2, xmm6
	mulss xmm0, xmm5
	mulss xmm2, xmm7
	addss xmm0, xmm0
	addss xmm2, xmm2
	movss xmm1, xmm0
	subss xmm0, xmm2
	addss xmm1, xmm2
	movss [ecx + (0 * 16) + (1 * 4)], xmm0
	movss [ecx + (1 * 16) + (0 * 4)], xmm1

	// matrixStackBase[2][0] = 2xz - 2wy
	// matrixStackBase[0][2] = 2xz + 2wy
	movss xmm0, xmm6
	movss xmm2, xmm5
	mulss xmm0, xmm4
	mulss xmm2, xmm7
	addss xmm0, xmm0
	addss xmm2, xmm2
	movss xmm1, xmm0
	subss xmm0, xmm2
	addss xmm1, xmm2
	movss [ecx + (2 * 16) + (0 * 4)], xmm0
	movss [ecx + (0 * 16) + (2 * 4)], xmm1

	// matrixStackBase[1][2] = 2yz - 2wx
	// matrixStackBase[2][1] = 2yz + 2wx
	movss xmm0, xmm5
	movss xmm2, xmm4
	mulss xmm0, xmm6
	mulss xmm2, xmm7
	addss xmm0, xmm0
	addss xmm2, xmm2
	movss xmm1, xmm0
	subss xmm0, xmm2
	addss xmm1, xmm2
	movss [ecx + (1 * 16) + (2 * 4)], xmm0
	movss [ecx + (2 * 16) + (1 * 4)], xmm1

	// 2. multiply the new rotation matrix into the vector into xmm0-2
	// xmm0 = matrixStackBase[0] * currentMatrix
	movss xmm0, [ecx + (0 * 16) + (0 * 4)]
	movss xmm1, [ecx + (0 * 16) + (1 * 4)]
	movss xmm2, [ecx + (0 * 16) + (2 * 4)]
	shufps xmm0, xmm0, 0
	shufps xmm1, xmm1, 0
	shufps xmm2, xmm2, 0
	mulps xmm0, [edx + 0 * 16]
	mulps xmm1, [edx + 1 * 16]
	mulps xmm2, [edx + 2 * 16]
	addps xmm0, xmm1
	addps xmm0, xmm2

	// xmm1 = matrixStackBase[1] * currentMatrix
	movss xmm1, [ecx + (1 * 16) + (0 * 4)]
	movss xmm2, [ecx + (1 * 16) + (1 * 4)]
	movss xmm3, [ecx + (1 * 16) + (2 * 4)]
	shufps xmm1, xmm1, 0
	shufps xmm2, xmm2, 0
	shufps xmm3, xmm3, 0
	mulps xmm1, [edx + 0 * 16]
	mulps xmm2, [edx + 1 * 16]
	mulps xmm3, [edx + 2 * 16]
	addps xmm1, xmm2
	addps xmm1, xmm3

	// xmm2 = matrixStackBase[2] * currentMatrix
	movss xmm2, [ecx + (2 * 16) + (0 * 4)]
	movss xmm3, [ecx + (2 * 16) + (1 * 4)]
	movss xmm4, [ecx + (2 * 16) + (2 * 4)]
	shufps xmm2, xmm2, 0
	shufps xmm3, xmm3, 0
	shufps xmm4, xmm4, 0
	mulps xmm2, [edx + 0 * 16]
	mulps xmm3, [edx + 1 * 16]
	mulps xmm4, [edx + 2 * 16]
	addps xmm2, xmm3
	addps xmm2, xmm4

	// 3. move xmm0-2 into m[0][0], m[1][0] and m[2][0]
	movaps [edx + 0 * 16], xmm0
	movaps [edx + 1 * 16], xmm1
	movaps [edx + 2 * 16], xmm2
	ret
	ALIGN 16
}
}

// Address: 0x001BB960
// Status: matching
// Scale the current matrix along the x-axis
__declspec(naked) void ScaleX(float a) {
__asm {
	mov eax, g_lplpCurrentMatrix

	// load a
	movss xmm0, [esp + 1 * 4]

	mov eax, [eax]

	// move a into all 4 lanes of XMM0
	shufps xmm0, xmm0, 0

	// currentMatrix[0] *= a
	mulps xmm0, [eax + 0 * 16]
	movaps [eax + 0 * 16], xmm0
	ret
	ALIGN 16
}
}

// Address: 0x001BB980
// Status: matching
// Scale the current matrix along the y-axis
__declspec(naked) void ScaleY(float a) {
__asm {
	mov eax, g_lplpCurrentMatrix

	// load a
	movss xmm0, [esp + 1 * 4]

	mov eax, [eax]

	// move a into all 4 lanes of XMM0
	shufps xmm0, xmm0, 0

	// currentMatrix[1] *= a
	mulps xmm0, [eax + 1 * 16]
	movaps [eax + 1 * 16], xmm0
	ret
	ALIGN 16
}
}

// Address: 0x001BB9A0
// Status: matching
// Scale the current matrix along the z-axis
__declspec(naked) void ScaleZ(float a) {
__asm {
	mov eax, g_lplpCurrentMatrix

	// load a
	movss xmm0, [esp + 1 * 4]

	mov eax, [eax]

	// move a into all 4 lanes of XMM0
	shufps xmm0, xmm0, 0

	// currentMatrix[2] *= a
	mulps xmm0, [eax + 2 * 16]
	movaps [eax + 2 * 16], xmm0
	ret
	ALIGN 16
}
}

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
