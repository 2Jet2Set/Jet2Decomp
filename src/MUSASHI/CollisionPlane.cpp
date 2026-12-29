/* JSRF Decompilation: MUSASHI/CollisionPlane.cpp
Planes, triangles, segments and lines in space (CollisionPlane.hpp), written in assembly. The functions are naked: some have
a `push` or a `ret N` of their own.

Each ends in ALIGN 16, whose fill is the assembler's; without it the alignment within the next one comes out otherwise. The
constants are there twice, constant and writable, and each has its readers.
*/

#include "CollisionPlane.hpp"

#include <xtl.h>

// Address: 0x001E0E90
const float g_tolerance = 0.0078f;
// Address: 0x001E0E94
const float g_one = 1.0f;
// Address: 0x001E0E98
const DWORD g_absMask = 0x7FFFFFFF;

// Address: 0x0022E57C
DWORD g_absMaskData = 0x7FFFFFFF;
// Address: 0x0022E580
float g_toleranceData = 0.0078f;
// Address: 0x0022E584
float g_oneData = 1.0f;
// Address: 0x0022E588
DWORD g_absMaskData2 = 0x7FFFFFFF;

extern unsigned int g_dwRandom;
// Address: 0x0022E58C
unsigned int g_dwRandom = 1;


// Address: 0x00264B80
float g_scratchFloat = 0;

// Address: 0x0014B7A0
// Status: matching
__declspec(naked) BOOL __fastcall SpheresOverlap(float * out, CollisionSphere * sphereA, CollisionSphere * sphereB) {
__asm {
	mov eax, dword ptr [esp+4]
	movss xmm0, dword ptr [edx]
	subss xmm0, dword ptr [eax]
	movss xmm1, dword ptr [edx+4]
	subss xmm1, dword ptr [eax+4]
	movss xmm2, dword ptr [edx+8]
	subss xmm2, dword ptr [eax+8]
	movss xmm3, dword ptr [edx+0xc]
	addss xmm3, dword ptr [eax+0xc]
	mulss xmm0, xmm0
	mulss xmm1, xmm1
	mulss xmm2, xmm2
	mulss xmm3, xmm3
	addss xmm0, xmm1
	addss xmm0, xmm2
	test ecx, ecx
	je L_14B7EA
	movss dword ptr [ecx], xmm0
L_14B7EA:
	xor ecx, ecx
	mov eax, 1
	comiss xmm0, xmm3
	cmova eax, ecx
	ret 4
	ALIGN 16
}
}

// Address: 0x0014B800
// Status: matching
__declspec(naked) BOOL __fastcall IsPointBetween(CollisionSegment * segment, D3DVECTOR * point) {
__asm {
	movss xmm0, dword ptr [ecx]
	movss xmm1, dword ptr [ecx+4]
	movss xmm2, dword ptr [ecx+8]
	movss xmm3, dword ptr [ecx+0x20]
	movss xmm4, dword ptr [ecx+0x24]
	movss xmm5, dword ptr [ecx+0x28]
	subss xmm0, dword ptr [edx]
	subss xmm1, dword ptr [edx+4]
	subss xmm2, dword ptr [edx+8]
	subss xmm3, dword ptr [edx]
	subss xmm4, dword ptr [edx+4]
	subss xmm5, dword ptr [edx+8]
	mulss xmm0, xmm3
	mulss xmm1, xmm4
	mulss xmm2, xmm5
	addss xmm0, xmm1
	xorps xmm6, xmm6
	addss xmm0, xmm2
	comiss xmm0, xmm6
	ja L_14B85B
	mov eax, 1
	ret
L_14B85B:
	xor eax, eax
	ret
	ALIGN 16
}
}

// Address: 0x0014B860
// Status: matching
__declspec(naked) float __fastcall DistanceToLine(D3DVECTOR * out, D3DVECTOR * point, CollisionLine * line) {
__asm {
	mov eax, dword ptr [esp+4]
	movss xmm0, dword ptr [eax]
	movss xmm1, dword ptr [eax+4]
	movss xmm2, dword ptr [eax+8]
	subss xmm0, dword ptr [edx]
	subss xmm1, dword ptr [edx+4]
	subss xmm2, dword ptr [edx+8]
	movss xmm4, dword ptr [eax+0x10]
	movss xmm5, dword ptr [eax+0x14]
	movss xmm6, dword ptr [eax+0x18]
	mulss xmm0, xmm4
	mulss xmm1, xmm5
	mulss xmm2, xmm6
	addss xmm1, xmm0
	addss xmm1, xmm2
	xorps xmm0, xmm0
	subss xmm0, xmm1
	mulss xmm4, xmm0
	mulss xmm5, xmm0
	mulss xmm6, xmm0
	addss xmm4, dword ptr [eax]
	addss xmm5, dword ptr [eax+4]
	addss xmm6, dword ptr [eax+8]
	test ecx, ecx
	je L_14B8D6
	movss dword ptr [ecx], xmm4
	movss dword ptr [ecx+4], xmm5
	movss dword ptr [ecx+8], xmm6
L_14B8D6:
	subss xmm4, dword ptr [edx]
	subss xmm5, dword ptr [edx+4]
	subss xmm6, dword ptr [edx+8]
	mulss xmm4, xmm4
	mulss xmm5, xmm5
	mulss xmm6, xmm6
	addss xmm4, xmm5
	addss xmm4, xmm6
	sqrtss xmm4, xmm4
	movss dword ptr [g_scratchFloat], xmm4
	fld dword ptr [g_scratchFloat]
	ret 4
	ALIGN 16
}
}

// Address: 0x0014B910
// Status: matching
__declspec(naked) void __cdecl MakeSegment(CollisionSegment * out, D3DVECTOR * start, D3DVECTOR * end) {
__asm {
	mov eax, dword ptr [esp+8]
	mov ecx, dword ptr [esp+0xc]
	mov edx, dword ptr [esp+4]
	movss xmm0, dword ptr [eax]
	movss xmm1, dword ptr [eax+4]
	movss xmm2, dword ptr [eax+8]
	movss xmm4, dword ptr [ecx]
	movss xmm5, dword ptr [ecx+4]
	movss xmm6, dword ptr [ecx+8]
	movss dword ptr [edx], xmm0
	movss dword ptr [edx+4], xmm1
	movss dword ptr [edx+8], xmm2
	movss dword ptr [edx+0x20], xmm4
	movss dword ptr [edx+0x24], xmm5
	movss dword ptr [edx+0x28], xmm6
	subss xmm4, xmm0
	subss xmm5, xmm1
	subss xmm6, xmm2
	movss xmm0, xmm4
	movss xmm1, xmm5
	movss xmm2, xmm6
	mulss xmm4, xmm4
	mulss xmm5, xmm5
	mulss xmm6, xmm6
	addss xmm4, xmm5
	addss xmm4, xmm6
	rsqrtss xmm4, xmm4
	mulss xmm0, xmm4
	mulss xmm1, xmm4
	mulss xmm2, xmm4
	movss dword ptr [edx+0x10], xmm0
	movss dword ptr [edx+0x14], xmm1
	movss dword ptr [edx+0x18], xmm2
	ret
	ALIGN 16
}
}

// Address: 0x0014B9B0
// Status: matching
__declspec(naked) BOOL __fastcall IsInTriangleYZ(float * triangle, float * point) {
__asm {
	movss xmm0, dword ptr [ecx+4]
	movss xmm1, dword ptr [ecx+8]
	mov eax, dword ptr [ecx+0x20]
	movss xmm2, dword ptr [eax+4]
	movss xmm3, dword ptr [eax+8]
	mov eax, dword ptr [ecx+0x24]
	movss xmm4, dword ptr [eax+4]
	movss xmm5, dword ptr [eax+8]
	movss xmm6, dword ptr [edx+4]
	movss xmm7, dword ptr [edx+8]
	subss xmm0, xmm6
	subss xmm1, xmm7
	subss xmm2, xmm6
	subss xmm3, xmm7
	subss xmm4, xmm6
	subss xmm5, xmm7
	movss xmm7, dword ptr [ecx+0x10]
	xorps xmm6, xmm6
	comiss xmm7, xmm6
	jb L_14BA50
	movss xmm6, xmm0
	movss xmm7, xmm1
	mulss xmm6, xmm3
	mulss xmm7, xmm2
	comiss xmm6, xmm7
	jb L_14BAA0
	movss xmm6, xmm2
	movss xmm7, xmm3
	mulss xmm6, xmm5
	mulss xmm7, xmm4
	comiss xmm6, xmm7
	jb L_14BAA0
	movss xmm6, xmm4
	movss xmm7, xmm5
	mulss xmm6, xmm1
	mulss xmm7, xmm0
	comiss xmm6, xmm7
	jb L_14BAA0
	mov eax, 1
	ret
	ALIGN 16
L_14BA50:
	movss xmm6, xmm0
	movss xmm7, xmm1
	mulss xmm6, xmm3
	mulss xmm7, xmm2
	comiss xmm6, xmm7
	ja L_14BAA0
	movss xmm6, xmm2
	movss xmm7, xmm3
	mulss xmm6, xmm5
	mulss xmm7, xmm4
	comiss xmm6, xmm7
	ja L_14BAA0
	movss xmm6, xmm4
	movss xmm7, xmm5
	mulss xmm6, xmm1
	mulss xmm7, xmm0
	comiss xmm6, xmm7
	ja L_14BAA0
	mov eax, 1
	ret
	ALIGN 16
L_14BAA0:
	xor eax, eax
	ret
	ALIGN 16
}
}

// Address: 0x0014BAB0
// Status: matching
__declspec(naked) BOOL __fastcall IsInTriangleXZ(float * triangle, float * point) {
__asm {
	movss xmm0, dword ptr [ecx+8]
	movss xmm1, dword ptr [ecx]
	mov eax, dword ptr [ecx+0x20]
	movss xmm2, dword ptr [eax+8]
	movss xmm3, dword ptr [eax]
	mov eax, dword ptr [ecx+0x24]
	movss xmm4, dword ptr [eax+8]
	movss xmm5, dword ptr [eax]
	movss xmm6, dword ptr [edx+8]
	movss xmm7, dword ptr [edx]
	subss xmm0, xmm6
	subss xmm1, xmm7
	subss xmm2, xmm6
	subss xmm3, xmm7
	subss xmm4, xmm6
	subss xmm5, xmm7
	movss xmm7, dword ptr [ecx+0x14]
	xorps xmm6, xmm6
	comiss xmm7, xmm6
	jb L_14BB50
	movss xmm6, xmm0
	movss xmm7, xmm1
	mulss xmm6, xmm3
	mulss xmm7, xmm2
	comiss xmm6, xmm7
	jb L_14BBA0
	movss xmm6, xmm2
	movss xmm7, xmm3
	mulss xmm6, xmm5
	mulss xmm7, xmm4
	comiss xmm6, xmm7
	jb L_14BBA0
	movss xmm6, xmm4
	movss xmm7, xmm5
	mulss xmm6, xmm1
	mulss xmm7, xmm0
	comiss xmm6, xmm7
	jb L_14BBA0
	mov eax, 1
	ret
	ALIGN 16
L_14BB50:
	movss xmm6, xmm0
	movss xmm7, xmm1
	mulss xmm6, xmm3
	mulss xmm7, xmm2
	comiss xmm6, xmm7
	ja L_14BBA0
	movss xmm6, xmm2
	movss xmm7, xmm3
	mulss xmm6, xmm5
	mulss xmm7, xmm4
	comiss xmm6, xmm7
	ja L_14BBA0
	movss xmm6, xmm4
	movss xmm7, xmm5
	mulss xmm6, xmm1
	mulss xmm7, xmm0
	comiss xmm6, xmm7
	ja L_14BBA0
	mov eax, 1
	ret
	ALIGN 16
L_14BBA0:
	xor eax, eax
	ret
	ALIGN 16
}
}

// Address: 0x0014BBB0
// Status: matching
__declspec(naked) BOOL __fastcall IsInTriangleXY(float * triangle, float * point) {
__asm {
	movss xmm0, dword ptr [ecx]
	movss xmm1, dword ptr [ecx+4]
	mov eax, dword ptr [ecx+0x20]
	movss xmm2, dword ptr [eax]
	movss xmm3, dword ptr [eax+4]
	mov eax, dword ptr [ecx+0x24]
	movss xmm4, dword ptr [eax]
	movss xmm5, dword ptr [eax+4]
	movss xmm6, dword ptr [edx]
	movss xmm7, dword ptr [edx+4]
	subss xmm0, xmm6
	subss xmm1, xmm7
	subss xmm2, xmm6
	subss xmm3, xmm7
	subss xmm4, xmm6
	subss xmm5, xmm7
	movss xmm7, dword ptr [ecx+0x18]
	xorps xmm6, xmm6
	comiss xmm7, xmm6
	jb L_14BC50
	movss xmm6, xmm0
	movss xmm7, xmm1
	mulss xmm6, xmm3
	mulss xmm7, xmm2
	comiss xmm6, xmm7
	jb L_14BCA0
	movss xmm6, xmm2
	movss xmm7, xmm3
	mulss xmm6, xmm5
	mulss xmm7, xmm4
	comiss xmm6, xmm7
	jb L_14BCA0
	movss xmm6, xmm4
	movss xmm7, xmm5
	mulss xmm6, xmm1
	mulss xmm7, xmm0
	comiss xmm6, xmm7
	jb L_14BCA0
	mov eax, 1
	ret
	ALIGN 16
L_14BC50:
	movss xmm6, xmm0
	movss xmm7, xmm1
	mulss xmm6, xmm3
	mulss xmm7, xmm2
	comiss xmm6, xmm7
	ja L_14BCA0
	movss xmm6, xmm2
	movss xmm7, xmm3
	mulss xmm6, xmm5
	mulss xmm7, xmm4
	comiss xmm6, xmm7
	ja L_14BCA0
	movss xmm6, xmm4
	movss xmm7, xmm5
	mulss xmm6, xmm1
	mulss xmm7, xmm0
	comiss xmm6, xmm7
	ja L_14BCA0
	mov eax, 1
	ret
	ALIGN 16
L_14BCA0:
	xor eax, eax
	ret
	ALIGN 16
}
}

// Address: 0x0014BCB0
// Status: matching
__declspec(naked) BOOL __fastcall IsInTriangle(TrianglePlane * triangle, D3DVECTOR * point) {
__asm {
	movss xmm3, dword ptr [g_absMaskData]
	movss xmm0, dword ptr [ecx+0x10]
	movss xmm1, dword ptr [ecx+0x14]
	movss xmm2, dword ptr [ecx+0x18]
	andps xmm0, xmm3
	andps xmm1, xmm3
	andps xmm2, xmm3
	comiss xmm0, xmm1
	jb L_14BCE0
	comiss xmm0, xmm2
	jb L_14BCF0
	jmp IsInTriangleYZ
	ALIGN 16
L_14BCE0:
	comiss xmm1, xmm2
	jb L_14BCF0
	jmp IsInTriangleXZ
	ALIGN 16
L_14BCF0:
	jmp IsInTriangleXY
	ALIGN 16
}
}

// Address: 0x0014BD00
// Status: matching
__declspec(naked) float __fastcall DistanceToPlane(D3DVECTOR * out, D3DVECTOR * point, CollisionPlane * plane) {
__asm {
	mov eax, dword ptr [esp+4]
	movss xmm0, dword ptr [eax+0x10]
	movss xmm1, dword ptr [eax+0x14]
	movss xmm2, dword ptr [eax+0x18]
	movss xmm3, dword ptr [eax+0xc]
	movss xmm4, xmm0
	movss xmm5, xmm1
	movss xmm6, xmm2
	mulss xmm0, dword ptr [edx]
	mulss xmm1, dword ptr [edx+4]
	mulss xmm2, dword ptr [edx+8]
	addss xmm0, xmm1
	addss xmm0, xmm2
	subss xmm3, xmm0
	movss dword ptr [g_scratchFloat], xmm3
	test ecx, ecx
	je L_14BD72
	mulss xmm4, xmm3
	mulss xmm5, xmm3
	mulss xmm6, xmm3
	addss xmm4, dword ptr [edx]
	addss xmm5, dword ptr [edx+4]
	addss xmm6, dword ptr [edx+8]
	movss dword ptr [ecx], xmm4
	movss dword ptr [ecx+4], xmm5
	movss dword ptr [ecx+8], xmm6
L_14BD72:
	fld dword ptr [g_scratchFloat]
	fabs
	ret 4
	ALIGN 16
}
}

// Address: 0x0014BD80
// Status: matching
__declspec(naked) void __cdecl MakePlane(CollisionPlane * out, D3DVECTOR * vertexA, D3DVECTOR * vertexB, D3DVECTOR * vertexC) {
__asm {
	mov eax, dword ptr [esp+8]
	mov edx, dword ptr [esp+0xc]
	mov ecx, dword ptr [esp+0x10]
	movss xmm0, dword ptr [edx]
	movss xmm1, dword ptr [edx+4]
	movss xmm2, dword ptr [edx+8]
	movss xmm4, dword ptr [ecx]
	movss xmm5, dword ptr [ecx+4]
	movss xmm6, dword ptr [ecx+8]
	subss xmm4, xmm0
	subss xmm5, xmm1
	subss xmm6, xmm2
	subss xmm0, dword ptr [eax]
	subss xmm1, dword ptr [eax+4]
	subss xmm2, dword ptr [eax+8]
	mov edx, dword ptr [esp+4]
	push ebx
	mov ebx, dword ptr [eax+4]
	mov ecx, dword ptr [eax+8]
	mov eax, dword ptr [eax]
	mov dword ptr [edx+4], ebx
	mov dword ptr [edx+8], ecx
	mov dword ptr [edx], eax
	pop ebx
	movss xmm7, xmm1
	mulss xmm1, xmm6
	mulss xmm6, xmm0
	mulss xmm0, xmm5
	mulss xmm5, xmm2
	mulss xmm2, xmm4
	mulss xmm4, xmm7
	subss xmm1, xmm5
	subss xmm2, xmm6
	subss xmm0, xmm4
	movss xmm4, xmm1
	movss xmm5, xmm2
	movss xmm6, xmm0
	mulss xmm0, xmm0
	mulss xmm1, xmm1
	mulss xmm2, xmm2
	addss xmm0, xmm1
	addss xmm0, xmm2
	rsqrtss xmm0, xmm0
	mulss xmm4, xmm0
	mulss xmm5, xmm0
	mulss xmm6, xmm0
	movss xmm0, dword ptr [edx]
	movss xmm1, dword ptr [edx+4]
	movss xmm2, dword ptr [edx+8]
	movss dword ptr [edx+0x10], xmm4
	movss dword ptr [edx+0x14], xmm5
	movss dword ptr [edx+0x18], xmm6
	mulss xmm0, xmm4
	mulss xmm1, xmm5
	mulss xmm2, xmm6
	addss xmm0, xmm1
	addss xmm0, xmm2
	movss dword ptr [edx+0xc], xmm0
	ret
	ALIGN 16
}
}

// Address: 0x0014BE70
// Status: matching
__declspec(naked) void __cdecl MakeTriangle(TrianglePlane * plane, D3DVECTOR * cornerA, D3DVECTOR * cornerB, D3DVECTOR * cornerC) {
__asm {
	mov edx, dword ptr [esp+4]
	mov eax, dword ptr [esp+0xc]
	mov ecx, dword ptr [esp+0x10]
	mov dword ptr [edx+0x20], eax
	mov dword ptr [edx+0x24], ecx
	jmp MakePlane
	ALIGN 16
}
}

// Address: 0x0014BE90
// Status: matching
__declspec(naked) float __cdecl DistanceBetweenLines(D3DVECTOR * outPointA, D3DVECTOR * outPointB, CollisionLine * lineA, CollisionLine * lineB) {
__asm {
	mov eax, dword ptr [esp+0xc]
	mov ecx, dword ptr [esp+0x10]
	movss xmm0, dword ptr [eax+0x10]
	movss xmm1, dword ptr [eax+0x14]
	movss xmm2, dword ptr [eax+0x18]
	movss xmm3, dword ptr [g_oneData]
	movss xmm4, dword ptr [g_absMaskData2]
	mulss xmm0, dword ptr [ecx+0x10]
	mulss xmm1, dword ptr [ecx+0x14]
	mulss xmm2, dword ptr [ecx+0x18]
	subss xmm3, dword ptr [g_toleranceData]
	addss xmm0, xmm1
	addss xmm0, xmm2
	movss xmm7, xmm0
	andps xmm0, xmm4
	comiss xmm0, xmm3
	ja L_14C030
	movss xmm0, dword ptr [ecx]
	movss xmm1, dword ptr [ecx+4]
	movss xmm2, dword ptr [ecx+8]
	subss xmm0, dword ptr [eax]
	subss xmm1, dword ptr [eax+4]
	subss xmm2, dword ptr [eax+8]
	movss xmm3, dword ptr [eax+0x10]
	movss xmm4, dword ptr [eax+0x14]
	movss xmm5, dword ptr [eax+0x18]
	mulss xmm3, xmm0
	mulss xmm4, xmm1
	mulss xmm5, xmm2
	addss xmm3, xmm4
	addss xmm3, xmm5
	movss xmm4, dword ptr [ecx+0x10]
	movss xmm5, dword ptr [ecx+0x14]
	movss xmm6, dword ptr [ecx+0x18]
	mulss xmm4, xmm0
	mulss xmm5, xmm1
	mulss xmm6, xmm2
	addss xmm4, xmm5
	addss xmm4, xmm6
	movss xmm0, xmm7
	movss xmm2, xmm7
	movss xmm1, dword ptr [g_oneData]
	mulss xmm0, xmm4
	mulss xmm2, xmm2
	subss xmm3, xmm0
	subss xmm1, xmm2
	divss xmm3, xmm1
	mulss xmm7, xmm3
	subss xmm7, xmm4
	movss xmm0, dword ptr [eax+0x10]
	movss xmm1, dword ptr [eax+0x14]
	movss xmm2, dword ptr [eax+0x18]
	mulss xmm0, xmm3
	mulss xmm1, xmm3
	mulss xmm2, xmm3
	addss xmm0, dword ptr [eax]
	addss xmm1, dword ptr [eax+4]
	addss xmm2, dword ptr [eax+8]
	movss xmm3, dword ptr [ecx+0x10]
	movss xmm4, dword ptr [ecx+0x14]
	movss xmm5, dword ptr [ecx+0x18]
	mulss xmm3, xmm7
	mulss xmm4, xmm7
	mulss xmm5, xmm7
	addss xmm3, dword ptr [ecx]
	addss xmm4, dword ptr [ecx+4]
	addss xmm5, dword ptr [ecx+8]
	mov eax, dword ptr [esp+4]
	mov ecx, dword ptr [esp+8]
	test eax, eax
	je L_14BFE0
	movss dword ptr [eax], xmm0
	movss dword ptr [eax+4], xmm1
	movss dword ptr [eax+8], xmm2
L_14BFE0:
	test ecx, ecx
	je L_14BFF2
	movss dword ptr [ecx], xmm3
	movss dword ptr [ecx+4], xmm4
	movss dword ptr [ecx+8], xmm5
L_14BFF2:
	subss xmm3, xmm0
	subss xmm4, xmm1
	subss xmm5, xmm2
	mulss xmm3, xmm3
	mulss xmm4, xmm4
	mulss xmm5, xmm5
	addss xmm3, xmm4
	addss xmm3, xmm5
	sqrtss xmm3, xmm3
	movss dword ptr [g_scratchFloat], xmm3
	fld dword ptr [g_scratchFloat]
	ret
	ALIGN 16
L_14C030:
	movss xmm0, dword ptr [eax]
	movss xmm1, dword ptr [eax+4]
	movss xmm2, dword ptr [eax+8]
	movss xmm3, xmm0
	movss xmm4, xmm1
	movss xmm5, xmm2
	subss xmm3, dword ptr [ecx]
	subss xmm4, dword ptr [ecx+4]
	subss xmm5, dword ptr [ecx+8]
	mulss xmm3, dword ptr [ecx+0x10]
	mulss xmm4, dword ptr [ecx+0x14]
	mulss xmm5, dword ptr [ecx+0x18]
	addss xmm3, xmm4
	addss xmm3, xmm5
	movss xmm4, dword ptr [ecx+0x10]
	movss xmm5, dword ptr [ecx+0x14]
	movss xmm6, dword ptr [ecx+0x18]
	mulss xmm4, xmm3
	mulss xmm5, xmm3
	mulss xmm6, xmm3
	addss xmm4, dword ptr [ecx]
	addss xmm5, dword ptr [ecx+4]
	addss xmm6, dword ptr [ecx+8]
	mov eax, dword ptr [esp+4]
	mov ecx, dword ptr [esp+8]
	test eax, eax
	je L_14C0B2
	movss dword ptr [eax], xmm0
	movss dword ptr [eax+4], xmm1
	movss dword ptr [eax+8], xmm2
L_14C0B2:
	test ecx, ecx
	je L_14C0C4
	movss dword ptr [ecx], xmm4
	movss dword ptr [ecx+4], xmm5
	movss dword ptr [ecx+8], xmm6
L_14C0C4:
	subss xmm0, xmm4
	subss xmm1, xmm5
	subss xmm2, xmm6
	mulss xmm0, xmm0
	mulss xmm1, xmm1
	mulss xmm2, xmm2
	addss xmm0, xmm1
	addss xmm0, xmm2
	sqrtss xmm0, xmm0
	movss dword ptr [g_scratchFloat], xmm0
	fld dword ptr [g_scratchFloat]
	ret
	ALIGN 16
}
}

// Address: 0x0014C100
// Status: matching
__declspec(naked) BOOL __fastcall IntersectLinePlane(D3DVECTOR * out, CollisionLine * line, CollisionPlane * plane) {
__asm {
	mov eax, dword ptr [esp+4]
	movss xmm0, dword ptr [eax+0x10]
	movss xmm1, dword ptr [eax+0x14]
	movss xmm2, dword ptr [eax+0x18]
	movss xmm4, xmm0
	movss xmm5, xmm1
	movss xmm6, xmm2
	mulss xmm0, dword ptr [edx+0x10]
	mulss xmm1, dword ptr [edx+0x14]
	mulss xmm2, dword ptr [edx+0x18]
	addss xmm0, xmm1
	addss xmm0, xmm2
	xorps xmm7, xmm7
	comiss xmm0, xmm7
	je L_14C1B0
	rcpss xmm0, xmm0
	mulss xmm4, dword ptr [edx]
	mulss xmm5, dword ptr [edx+4]
	mulss xmm6, dword ptr [edx+8]
	movss xmm3, dword ptr [eax+0xc]
	addss xmm4, xmm5
	addss xmm4, xmm6
	subss xmm3, xmm4
	mulss xmm3, xmm0
	movss xmm4, dword ptr [edx+0x10]
	movss xmm5, dword ptr [edx+0x14]
	movss xmm6, dword ptr [edx+0x18]
	mulss xmm4, xmm3
	mulss xmm5, xmm3
	mulss xmm6, xmm3
	addss xmm4, dword ptr [edx]
	addss xmm5, dword ptr [edx+4]
	addss xmm6, dword ptr [edx+8]
	movss dword ptr [ecx], xmm4
	movss dword ptr [ecx+4], xmm5
	movss dword ptr [ecx+8], xmm6
	mov eax, 1
	ret 4
	ALIGN 16
L_14C1B0:
	xor eax, eax
	ret 4
	ALIGN 16
}
}

// Address: 0x0014C1C0
// Status: matching
__declspec(naked) void __cdecl MakeLine(CollisionLine * out, D3DVECTOR * start, D3DVECTOR * end) {
__asm {
	mov eax, dword ptr [esp+8]
	mov ecx, dword ptr [esp+0xc]
	mov edx, dword ptr [esp+4]
	movss xmm0, dword ptr [eax]
	movss xmm1, dword ptr [eax+4]
	movss xmm2, dword ptr [eax+8]
	movss xmm4, dword ptr [ecx]
	movss xmm5, dword ptr [ecx+4]
	movss xmm6, dword ptr [ecx+8]
	movss dword ptr [edx], xmm0
	movss dword ptr [edx+4], xmm1
	movss dword ptr [edx+8], xmm2
	subss xmm4, xmm0
	subss xmm5, xmm1
	subss xmm6, xmm2
	movss xmm0, xmm4
	movss xmm1, xmm5
	movss xmm2, xmm6
	mulss xmm4, xmm4
	mulss xmm5, xmm5
	mulss xmm6, xmm6
	addss xmm4, xmm5
	addss xmm4, xmm6
	rsqrtss xmm4, xmm4
	mulss xmm0, xmm4
	mulss xmm1, xmm4
	mulss xmm2, xmm4
	movss dword ptr [edx+0x10], xmm0
	movss dword ptr [edx+0x14], xmm1
	movss dword ptr [edx+0x18], xmm2
	ret
	ALIGN 16
}
}

// Address: 0x0014C250
// Status: matching
__declspec(naked) BOOL __fastcall AreParallel(CollisionLine * a, CollisionLine * b) {
__asm {
	movss xmm0, dword ptr [ecx+0x10]
	movss xmm1, dword ptr [ecx+0x14]
	movss xmm2, dword ptr [ecx+0x18]
	movss xmm3, dword ptr [g_one]
	movss xmm4, dword ptr [g_absMask]
	mulss xmm0, dword ptr [edx+0x10]
	mulss xmm1, dword ptr [edx+0x14]
	mulss xmm2, dword ptr [edx+0x18]
	subss xmm3, dword ptr [g_tolerance]
	addss xmm0, xmm1
	addss xmm0, xmm2
	andps xmm0, xmm4
	comiss xmm0, xmm3
	jb L_14C29C
	mov eax, 1
	ret
L_14C29C:
	xor eax, eax
	ret
	ALIGN 16
}
}



// Address: 0x00264B84
BYTE g_unusedBytes[0x20] = { 0 };
