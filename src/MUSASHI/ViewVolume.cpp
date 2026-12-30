/* JSRF Decompilation: MUSASHI/ViewVolume.cpp
The view volume of CMGameGL, and the tests of spheres and points against it.
*/

#include "MGameGL.hpp"

// Address: 0x0022E6AC
float g_viewNearZ = 0.5f;
// Address: 0x0022E6B0
float g_viewFarZ = 500.0f;

// Address: 0x00264E78
float g_viewVolume[4][2] = { 0 };

// Address: 0x00264E98
static float * * g_worldMatrixPtr = {0};

// Address: 0x00153A90
// Status: matching
// Each side has the reciprocal of the cosine of its half angle and its slope.
void CMGameGL::UpdateViewVolume() {
	int half = this->fieldOfView >> 1;
	g_viewVolume[1][0] = 1.0f / Cos(half);
	g_viewVolume[1][1] = -this->halfFovTangent;
	g_viewVolume[2][0] = 1.0f / Cos(half);
	g_viewVolume[2][1] = this->halfFovTangent;
	float height = (float)(int)(g_viewport.Height >> 1) * this->pixelAspect;
	int angle = ATan(height, this->focalLength);
	g_viewVolume[0][0] = 1.0f / Cos(angle);
	g_viewVolume[0][1] = height * this->halfFovTangent / (int)(g_viewport.Width >> 1);
	g_viewVolume[3][0] = 1.0f / Cos(angle);
	g_viewVolume[3][1] = -g_viewVolume[0][1];
	g_worldMatrixPtr = this->m_lplpMMatrixCurrentMatrix;
	g_viewNearZ = this->nearZ;
	g_viewFarZ = this->farZ;
}

// Address: 0x00153B70
// Status: matching
// Is the sphere in view space inside the four sides? 0 outside, 1 inside, 2 when it reaches in front of the near plane
__declspec(naked) UINT __fastcall ClassifySphere(Sphere * sphere) {
__asm {
	xorps xmm7, xmm7
	movss xmm0, dword ptr [ecx]
	comiss xmm0, xmm7
	ja right
	mov eax, offset g_viewVolume + 8
	movss xmm1, dword ptr [ecx + 0xc]
	mulss xmm1, dword ptr [eax]
	movss xmm2, dword ptr [ecx + 8]
	mulss xmm2, dword ptr [eax + 4]
	addss xmm0, xmm1
	comiss xmm0, xmm2
	ja vertical
	xor eax, eax
	ret
	ALIGN 16
right:
	mov eax, offset g_viewVolume + 0x10
	movss xmm1, dword ptr [ecx + 0xc]
	mulss xmm1, dword ptr [eax]
	movss xmm2, dword ptr [ecx + 8]
	mulss xmm2, dword ptr [eax + 4]
	subss xmm0, xmm1
	comiss xmm0, xmm2
	jb vertical
	xor eax, eax
	ret
	ALIGN 16
vertical:
	movss xmm0, dword ptr [ecx + 4]
	comiss xmm0, xmm7
	jb below
	mov eax, offset g_viewVolume
	movss xmm1, dword ptr [ecx + 0xc]
	mulss xmm1, dword ptr [eax]
	movss xmm2, dword ptr [ecx + 8]
	mulss xmm2, dword ptr [eax + 4]
	subss xmm0, xmm1
	comiss xmm0, xmm2
	jb inside
	xor eax, eax
	ret
	ALIGN 16
below:
	mov eax, offset g_viewVolume + 0x18
	movss xmm1, dword ptr [ecx + 0xc]
	mulss xmm1, dword ptr [eax]
	movss xmm2, dword ptr [ecx + 8]
	mulss xmm2, dword ptr [eax + 4]
	addss xmm0, xmm1
	comiss xmm0, xmm2
	ja inside
	xor eax, eax
	ret
	ALIGN 16
inside:
	movss xmm0, dword ptr [ecx + 8]
	subss xmm0, dword ptr [ecx + 0xc]
	mov ecx, 2
	mov eax, 1
	comiss xmm0, g_viewNearZ
	cmovb eax, ecx
	ret
}
}

// Address: 0x00153C50
// Status: matching
// The result of ClassifySphere, or 0 when the sphere isn't between the near and the far plane
__declspec(naked) UINT __stdcall CMGameGL::SphereVisibility(Sphere * sphere) {
__asm {
	mov ecx, dword ptr [esp + 8]
	movss xmm0, dword ptr [ecx + 8]
	movss xmm1, xmm0
	addss xmm0, dword ptr [ecx + 0xc]
	subss xmm1, dword ptr [ecx + 0xc]
	comiss xmm0, g_viewNearZ
	jbe outside
	comiss xmm1, g_viewFarZ
	jae outside
	call ClassifySphere
	ret 8
	ALIGN 16
outside:
	xor eax, eax
	ret 8
	ALIGN 16
}
}

// Address: 0x00153CA0
// Status: matching
__declspec(naked) UINT __stdcall CMGameGL::WorldSphereVisibility(Sphere * sphere) {
__asm {
	mov ecx, offset g_viewSphere
	mov edx, dword ptr [esp + 8]
	call TransformVertex
	mov eax, dword ptr [edx + 0xc]
	mov dword ptr [ecx + 0xc], eax
	movss xmm0, dword ptr [ecx + 8]
	movss xmm1, xmm0
	addss xmm0, dword ptr [edx + 0xc]
	subss xmm1, dword ptr [edx + 0xc]
	comiss xmm0, g_viewNearZ
	jbe outside
	comiss xmm1, g_viewFarZ
	jae outside
	call ClassifySphere
	ret 8
	ALIGN 16
outside:
	xor eax, eax
	ret 8
	ALIGN 16
}
}

// Address: 0x00153D00
// Status: matching
// Is the point in view space inside the four sides?
__declspec(naked) UINT __fastcall IsPointInView(D3DVECTOR4 * point) {
__asm {
	xorps xmm7, xmm7
	movss xmm0, dword ptr [ecx]
	comiss xmm0, xmm7
	ja right
	mov eax, offset g_viewVolume + 8
	movss xmm2, dword ptr [ecx + 8]
	mulss xmm2, dword ptr [eax + 4]
	comiss xmm0, xmm2
	ja vertical
	xor eax, eax
	ret
	ALIGN 16
right:
	mov eax, offset g_viewVolume + 0x10
	movss xmm2, dword ptr [ecx + 8]
	mulss xmm2, dword ptr [eax + 4]
	comiss xmm0, xmm2
	jb vertical
	xor eax, eax
	ret
	ALIGN 16
vertical:
	movss xmm0, dword ptr [ecx + 4]
	comiss xmm0, xmm7
	jb below
	mov eax, offset g_viewVolume
	movss xmm2, dword ptr [ecx + 8]
	mulss xmm2, dword ptr [eax + 4]
	comiss xmm0, xmm2
	jb inside
	xor eax, eax
	ret
	ALIGN 16
below:
	mov eax, offset g_viewVolume + 0x18
	movss xmm2, dword ptr [ecx + 8]
	mulss xmm2, dword ptr [eax + 4]
	comiss xmm0, xmm2
	ja inside
	xor eax, eax
	ret
	ALIGN 16
inside:
	mov eax, 1
	ret
	ALIGN 16
}
}

// Address: 0x00153DB0
// Status: matching
__declspec(naked) UINT __stdcall CMGameGL::PointVisibility(D3DVECTOR4 * point) {
__asm {
	mov ecx, dword ptr [esp + 8]
	movss xmm0, dword ptr [ecx + 8]
	comiss xmm0, g_viewNearZ
	jbe outside
	comiss xmm0, g_viewFarZ
	jae outside
	call IsPointInView
	ret 8
	ALIGN 16
outside:
	xor eax, eax
	ret 8
	ALIGN 16
}
}

// Address: 0x00153DF0
// Status: matching
__declspec(naked) UINT __stdcall CMGameGL::WorldPointVisibility(D3DVECTOR4 * point) {
__asm {
	mov ecx, offset g_viewPoint
	mov edx, dword ptr [esp + 8]
	call TransformVertex
	movss xmm0, dword ptr [ecx + 8]
	comiss xmm0, g_viewNearZ
	jbe outside
	comiss xmm0, g_viewFarZ
	jae outside
	call IsPointInView
	ret 8
	ALIGN 16
outside:
	xor eax, eax
	ret 8
	ALIGN 16
}
}
