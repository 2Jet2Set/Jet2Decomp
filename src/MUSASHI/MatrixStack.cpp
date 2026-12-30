/* JSRF Decompilation: MUSASHI/MatrixStack.cpp
The matrix stack: its top matrix, pushing and popping it, and what it does to vectors.
*/

#pragma code_seg("MMATRIX")

#include <stddef.h>
#include <xtl.h>
#include "MMatrix.hpp"

// Address: 0x001BA8A0
// Status: matching
// Replace the top of the stack with an identity matrix
__declspec(naked) void IdentityMatrix() {
__asm {
	mov eax, g_lplpCurrentMatrix
	mov eax, [eax]

	// both cache lines of the matrix
	prefetchnta [eax]
	prefetchnta [eax+32]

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

	// [0.0f, 0.0f, 0.0f, 1.0f]
	mov [eax + 12 * 4], ecx
	mov [eax + 13 * 4], ecx
	mov [eax + 14 * 4], ecx
	mov [eax + 15 * 4], edx
	ret
	ALIGN 16
}
}

// Address: 0x001BA8F0
// Status: matching
// Replace the top of the stack with the given matrix
__declspec(naked) void __fastcall LoadMatrix(D3DMATRIX * m) {
__asm {
	mov eax, g_lplpCurrentMatrix
	mov eax, [eax]

	// both cache lines of the matrix
	prefetchnta [eax]
	prefetchnta [eax+32]

	// aligned to 16 bytes: the faster moves
	test ecx, 15
	jne short use_movups

	// *g_lplpCurrentMatrix = m;
	movaps xmm0, [ecx + 0 * 16]
	movaps xmm1, [ecx + 1 * 16]
	movaps xmm2, [ecx + 2 * 16]
	movaps xmm3, [ecx + 3 * 16]
	movaps [eax + 0 * 16], xmm0
	movaps [eax + 1 * 16], xmm1
	movaps [eax + 2 * 16], xmm2
	movaps [eax + 3 * 16], xmm3
	ret
	ALIGN 16
use_movups:
	// *g_lplpCurrentMatrix = m;
	movups xmm0, [ecx + 0 * 16]
	movups xmm1, [ecx + 1 * 16]
	movups xmm2, [ecx + 2 * 16]
	movups xmm3, [ecx + 3 * 16]
	movaps [eax + 0 * 16], xmm0
	movaps [eax + 1 * 16], xmm1
	movaps [eax + 2 * 16], xmm2
	movaps [eax + 3 * 16], xmm3
	ret
	ALIGN 16
}
}

// Address: 0x001BA950
// Status: matching
// Copy the top of the matrix stack to out
__declspec(naked) void __fastcall StoreMatrix(D3DMATRIX * out) {
__asm {
	// both cache lines of the matrix
	prefetchnta [ecx]
	prefetchnta [ecx+32]

	mov eax, g_lplpCurrentMatrix
	mov eax, [eax]

	// aligned to 16 bytes: the faster moves
	test ecx, 15
	jne short use_movups

	// out = *g_lplpCurrentMatrix
	movaps xmm0, [eax + 0 * 16]
	movaps xmm1, [eax + 1 * 16]
	movaps xmm2, [eax + 2 * 16]
	movaps xmm3, [eax + 3 * 16]
	movaps [ecx + 0 * 16], xmm0
	movaps [ecx + 1 * 16], xmm1
	movaps [ecx + 2 * 16], xmm2
	movaps [ecx + 3 * 16], xmm3
	ret
	ALIGN 16
use_movups:
	// out = *g_lplpCurrentMatrix
	movaps xmm0, [eax + 0 * 16]
	movaps xmm1, [eax + 1 * 16]
	movaps xmm2, [eax + 2 * 16]
	movaps xmm3, [eax + 3 * 16]
	movups [ecx + 0 * 16], xmm0
	movups [ecx + 1 * 16], xmm1
	movups [ecx + 2 * 16], xmm2
	movups [ecx + 3 * 16], xmm3
	ret
	ALIGN 16
}
}

// Address: 0x001BA9B0
// Status: matching
__declspec(naked) float * GetCurrentMatrixPointer() {
__asm {
	mov eax, g_lplpCurrentMatrix
	mov eax, [eax]
	ret
	ALIGN 16
}
}

// Address: 0x001BA9C0
// Status: matching
// Push a copy of the top matrix onto the stack
__declspec(naked) void __fastcall PushMatrix() {
__asm {
	mov edx, g_lplpCurrentMatrix
	mov eax, [edx]

	// newMatrix = *g_lplpCurrentMatrix + sizeof Matrix
	mov ecx, eax
	add ecx, 0x40

	// both cache lines of the matrix
	prefetchnta [ecx]
	prefetchnta [ecx+32]

	// g_lplpCurrentMatrix = newMatrix
	mov [edx], ecx

	// newMatrix = oldMatrix
	movaps xmm0, [eax + 0 * 16]
	movaps xmm1, [eax + 1 * 16]
	movaps xmm2, [eax + 2 * 16]
	movaps xmm3, [eax + 3 * 16]
	movaps [ecx + 0 * 16], xmm0
	movaps [ecx + 1 * 16], xmm1
	movaps [ecx + 2 * 16], xmm2
	movaps [ecx + 3 * 16], xmm3
	ret
	ALIGN 16
}
}

// Address: 0x001BAA00
// Status: matching
// Push an identity matrix onto the stack
__declspec(naked) void PushIdentityMatrix() {
__asm {
	mov edx, g_lplpCurrentMatrix
	mov eax, [edx]

	// both cache lines of the new matrix
	prefetchnta [eax+64+0]
	prefetchnta [eax+64+32]

	// ecx = 0.0f
	xor ecx, ecx

	// g_lplpCurrentMatrix += sizeof Matrix
	add eax, 0x40
	mov [edx], eax

	// edx = 1.0f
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

	// [0.0f, 0.0f, 0.0f, 1.0f]
	mov [eax + 12 * 4], ecx
	mov [eax + 13 * 4], ecx
	mov [eax + 14 * 4], ecx
	mov [eax + 15 * 4], edx
	ret
	ALIGN 16
}
}

// Address: 0x001BAA50
// Status: matching
// Take the top matrix off the stack
__declspec(naked) void __fastcall PopMatrix() throw() {
__asm {
	mov eax, g_lplpCurrentMatrix
	mov ecx, [eax]
	sub ecx, 0x40
	mov [eax], ecx
	ret
	ALIGN 16
}
}

// Address: 0x001BAA60
// Status: matching
// Move the current matrix by x, y, z along its own axes
__declspec(naked) void Translate(float x, float y, float z) {
__asm {
	mov eax, g_lplpCurrentMatrix
	mov eax, [eax]

	// load parameters to low 32-bit lanes of XMM registers
	movss xmm0, [esp + 1 * 4] // xmm0 = x
	movss xmm1, [esp + 2 * 4] // xmm1 = y
	movss xmm2, [esp + 3 * 4] // xmm2 = z

	// move parameters into all 4 lanes of XMM registers
	shufps xmm0, xmm0, 0
	shufps xmm1, xmm1, 0
	shufps xmm2, xmm2, 0

	mulps xmm0, [eax + 0 * 16]
	mulps xmm1, [eax + 1 * 16]
	mulps xmm2, [eax + 2 * 16]

	addps xmm0, [eax + 3 * 16]
	addps xmm1, xmm2
	addps xmm0, xmm1
	movaps [eax + 3 * 16], xmm0
	ret
	ALIGN 16
}
}

// Address: 0x001BAAA0
// Status: matching
// Move the current matrix by the vector along its own axes
__declspec(naked) void __fastcall TranslateCoord(D3DVECTOR * v) {
__asm {
	mov eax, g_lplpCurrentMatrix
	mov eax, [eax]

	// load v[0], v[1], v[2] to low 32-bit lanes of XMM registers
	movss xmm0, [ecx + 0 * 4] // xmm0 = x
	movss xmm1, [ecx + 1 * 4] // xmm1 = y
	movss xmm2, [ecx + 2 * 4] // xmm2 = z

	// move parameters into all 4 lanes of XMM registers
	shufps xmm0, xmm0, 0
	shufps xmm1, xmm1, 0
	shufps xmm2, xmm2, 0

	mulps xmm0, [eax + 0 * 16]
	mulps xmm1, [eax + 1 * 16]
	mulps xmm2, [eax + 2 * 16]

	addps xmm0, [eax + 3 * 16]
	addps xmm1, xmm2
	addps xmm0, xmm1
	movaps [eax + 3 * 16], xmm0
	ret
	ALIGN 16
}
}

// Address: 0x001BAAE0
// Status: matching
// Move the current matrix by -v along its own axes
__declspec(naked) void __fastcall TranslateNegativeCoord(D3DVECTOR * v) {
__asm {
	mov eax, g_lplpCurrentMatrix
	mov eax, [eax]

	// load v[0], v[1], v[2] to low 32-bit lanes of XMM registers
	movss xmm0, [ecx + 0 * 4] // xmm0 = x
	movss xmm1, [ecx + 1 * 4] // xmm1 = y
	movss xmm2, [ecx + 2 * 4] // xmm2 = z

	// move parameters into all 4 lanes of XMM registers
	shufps xmm0, xmm0, 0
	shufps xmm1, xmm1, 0
	shufps xmm2, xmm2, 0

	mulps xmm0, [eax + 0 * 16]
	mulps xmm1, [eax + 1 * 16]
	mulps xmm2, [eax + 2 * 16]

	movaps xmm3, [eax + 3 * 16]
	subps xmm3, xmm0
	addps xmm1, xmm2
	subps xmm3, xmm1
	movaps [eax + 3 * 16], xmm3
	ret
	ALIGN 16
}
}

// Address: 0x001BAB20
// Status: matching
// out = v moved into the space of the current matrix; a NULL v is the origin
__declspec(naked) void __fastcall TransformVertex(D3DVECTOR * out, D3DVECTOR * v) {
__asm {
	mov eax, g_lplpCurrentMatrix
	mov eax, [eax]

	// v == NULL?
	test edx, edx
	je short zero_vector

	// load v[0], v[1], v[2] to low 32-bit lanes of XMM registers
	movss xmm0, [edx + 0 * 4]
	movss xmm1, [edx + 1 * 4]
	movss xmm2, [edx + 2 * 4]

	// move parameters into all 4 lanes of XMM registers
	shufps xmm0, xmm0, 0
	shufps xmm1, xmm1, 0
	shufps xmm2, xmm2, 0

	mulps xmm0, [eax + 0 * 16]
	mulps xmm1, [eax + 1 * 16]
	mulps xmm2, [eax + 2 * 16]

	addps xmm0, [eax + 3 * 16]
	addps xmm1, xmm2
	addps xmm0, xmm1

	movaps xmm1, xmm0
	movaps xmm2, xmm0

	// copy lane 1 into all 4 lanes of XMM1
	shufps xmm1, xmm1, 0x55

	// copy lane 2 into all 4 lanes of XMM2
	shufps xmm2, xmm2, 0xAA

	movss [ecx + 0 * 4], xmm0
	movss [ecx + 1 * 4], xmm1
	movss [ecx + 2 * 4], xmm2
	ret
	ALIGN 16
zero_vector:
	// load currentMatrix[3]
	movss xmm0, [eax + (3 * 16) + (0 * 4)]
	movss xmm1, [eax + (3 * 16) + (1 * 4)]
	movss xmm2, [eax + (3 * 16) + (2 * 4)]

	// out = currentMatrix[3]
	movss [ecx + 0 * 4], xmm0
	movss [ecx + 1 * 4], xmm1
	movss [ecx + 2 * 4], xmm2
	ret
	ALIGN 16
}
}

// Address: 0x001BABA0
// Status: matching
// Transform n vectors by the current matrix, each output 16 bytes with w
__declspec(naked) void __fastcall TransformVertices(MGLTRANSFORMVERTICES * srcDst, DWORD n) {
__asm {
	push ebx
	push esi
	push edi
	mov eax, [ecx + 0 * 4] // eax = m_lpDst
	mov ebx, [ecx + 1 * 4] // ebx = m_lpSrc
	mov esi, [ecx + 2 * 4] // esi = m_dwDstStrideBytes
	mov ecx, [ecx + 3 * 4] // ecx = m_dwSrcStrideBytes

	mov edi, g_lplpCurrentMatrix
	mov edi, [edi]

transform_vertex:
	// load m_lpSrc
	movss xmm0, [ebx + 0 * 4]
	movss xmm1, [ebx + 1 * 4]
	movss xmm2, [ebx + 2 * 4]

	// the cache line of the next vector written
	prefetchnta [eax]

	// move m_lpSrc into all 4 lanes of XMM registers
	shufps xmm0, xmm0, 0
	shufps xmm1, xmm1, 0
	shufps xmm2, xmm2, 0

	// m_lpSrc *= currentMatrix
	mulps xmm0, [edi + 0 * 16]
	mulps xmm1, [edi + 1 * 16]
	mulps xmm2, [edi + 2 * 16]

	addps xmm0, [edi + 3 * 16]
	addps xmm1, xmm2
	addps xmm0, xmm1
	movaps [eax], xmm0

	// loop to next vertex
	add ebx, ecx
	add eax, esi
	dec edx
	jne short transform_vertex
	pop edi
	pop esi
	pop ebx
	ret
	ALIGN 16
}
}

// Address: 0x001BAC00
// Status: matching
// out = v turned and scaled by the current matrix, without its translation
__declspec(naked) void __fastcall TransformNormal(D3DVECTOR * out, D3DVECTOR * v) {
__asm {
	mov eax, g_lplpCurrentMatrix
	mov eax, [eax]

	// load v
	movss xmm0, [edx + 0 * 4]
	movss xmm1, [edx + 1 * 4]
	movss xmm2, [edx + 2 * 4]

	// move v into all 4 lanes of XMM registers
	shufps xmm0, xmm0, 0
	shufps xmm1, xmm1, 0
	shufps xmm2, xmm2, 0

	mulps xmm0, [eax + 0 * 16]
	mulps xmm1, [eax + 1 * 16]
	mulps xmm2, [eax + 2 * 16]

	addps xmm0, xmm1
	addps xmm0, xmm2

	movaps xmm1, xmm0
	movaps xmm2, xmm0

	// copy lane 1 into all 4 lanes of XMM1
	shufps xmm1, xmm1, 0x55

	// copy lane 2 into all 4 lanes of XMM2
	shufps xmm2, xmm2, 0xAA

	movss [ecx + 0 * 4], xmm0
	movss [ecx + 1 * 4], xmm1
	movss [ecx + 2 * 4], xmm2
	ret
	ALIGN 16
}
}

// Address: 0x001BAC50
// Status: matching
// Rotate the current matrix by the 16-bit angles about the x, y and z axis: the one about z is multiplied in first
__declspec(naked) void __fastcall RotateCoord(int * angles, int unused) {
__asm {
	mov eax, [ecx + 0 * 4] // angles[0]
	mov edx, [ecx + 1 * 4] // angles[1]
	mov ecx, [ecx + 2 * 4] // angles[2]

	push eax
	push edx
	call RotateZ // ecx = angles[2]

	pop ecx
	call RotateY // ecx = angles[1]

	pop ecx
	call RotateX // ecx = angles[0]
	ret
	ALIGN 16
}
}
