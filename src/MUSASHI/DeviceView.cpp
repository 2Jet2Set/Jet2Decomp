/* JSRF Decompilation: MUSASHI/DeviceView.cpp
The viewport and the projection of CMGameGL, and the variables of its textures.
*/

#include "MGameGL.hpp"

// Address: 0x0022E6B8
D3DMATRIX g_projectionBuffer = {
	1.0f, 0.0f, 0.0f, 0.0f,
	0.0f, 1.0f, 0.0f, 0.0f,
	0.0f, 0.0f, 1.0f, 1.0f,
	0.0f, 0.0f, 1.0f, 0.0f
};

// Address: 0x00264EA0
__declspec(align(32)) Sphere g_viewSphere = { 0 };
// Address: 0x00264EC0
__declspec(align(32)) D3DVECTOR4 g_viewPoint = { 0 };
// Address: 0x00264ED0
D3DVIEWPORT8 g_viewport = { 0 };
// Address: 0x00264EE8
float g_viewportScaleX = 0;
// Address: 0x00264EEC
float g_viewportCentreX = 0;
// Address: 0x00264EF0
float g_viewportScaleY = 0;
// Address: 0x00264EF4
float g_viewportCentreY = 0;
// Address: 0x00264EF8
D3DMATRIX g_projectionMatrix = { 0 };
// Address: 0x00264F38
BYTE g_volumeFormatSupported[22] = { 0 };
// Address: 0x00264F50
BYTE g_textureFormatSupported[22] = { 0 };
// Address: 0x00264F68
D3DTexture * * g_textures = 0;
// Address: 0x00264F6C
D3DSurface * * g_depthSurfaces = 0;
// Address: 0x00264F70
UINT g_textureCount = 0;
// Address: 0x00264F78
TiledSurface g_tiles[8] = { 0 };

// Address: 0x00153E30
// Status: matching
// NULL is the whole render target.
HRESULT __stdcall CMGameGL::setViewport(D3DRECT * region) {
	if (region != NULL) {
		g_viewport.X = region->x1;
		g_viewport.Y = region->y1;
		g_viewport.Width = region->x2 - region->x1;
		g_viewport.Height = region->y2 - region->y1;
	} else {
		g_viewport.X = 0;
		g_viewport.Y = 0;
		g_viewport.Width = this->viewportCorners.right - this->viewportCorners.left;
		g_viewport.Height = this->viewportCorners.bottom - this->viewportCorners.top;
	}
	g_currentShader = 0;
	D3DDevice_SetViewport(&g_viewport);
	return this->SetProjection(this->fieldOfView, this->nearZ, this->farZ);
}

// Address: 0x00153EC0
// Status: matching
HRESULT CMGameGL::UpdateProjection() {
	float q = this->depthScale * this->halfFovTangent;
	g_projectionBuffer._22 = (float)g_viewport.Width / ((float)g_viewport.Height * this->pixelAspect);
	g_projectionBuffer._33 = q;
	g_projectionBuffer._34 = this->halfFovTangent;
	g_projectionBuffer._43 = this->depthBias - q * this->nearZ;
	mCopy(&g_projectionMatrix, &g_projectionBuffer);
	D3DDevice_SetTransform(D3DTS_PROJECTION, &g_projectionBuffer);
	return 0;
}

// Address: 0x00153FE0
// Status: matching
// angle is the whole field of view.
HRESULT __stdcall CMGameGL::SetProjection(int angle, float nearZ, float farZ) {
	this->nearZ = nearZ;
	this->fieldOfView = angle;
	this->farZ = farZ;
	float tangent = Tan(angle >> 1);
	this->halfFovTangent = tangent;
	this->depthScale = farZ / (farZ - nearZ);
	this->inverseFarZ = 1.0f / farZ;
	this->focalLength = (float)(g_viewport.Width >> 1) / tangent;
	g_viewportScaleX = this->focalLength;
	g_viewportCentreX = (float)(int)((g_viewport.Width >> 1) + g_viewport.X);
	g_viewportScaleY = -(this->pixelAspect * this->focalLength);
	g_viewportCentreY = (float)(int)((g_viewport.Height >> 1) + g_viewport.Y);
	this->UpdateViewVolume();
	return this->UpdateProjection();
}

// Address: 0x001540A0
// Status: matching
HRESULT __stdcall CMGameGL::SetViewDesc(ViewDesc * desc) {
	HRESULT hr = this->setViewport(&desc->region);
	if (hr >= 0) {
		hr = this->SetProjection(desc->angle, desc->nearZ, desc->farZ);
	}
	return hr;
}

// Address: 0x001540D0
// Status: matching
HRESULT __stdcall CMGameGL::SetDepthBias(float value) {
	this->depthBias = value;
	return this->UpdateProjection();
}

// Address: 0x001540F0
// Status: matching
float __stdcall CMGameGL::ProjectDepth(float z) {
	return (z - this->nearZ) * (this->depthScale / z);
}

// Address: 0x00154110
// Status: matching
float __stdcall CMGameGL::ProjectRhw(float z) {
	return 1.0f / (z * this->halfFovTangent);
}

// Address: 0x00154130
// Status: matching
__declspec(naked) void __stdcall CMGameGL::ProjectToScreen(float * out, D3DVECTOR * v) {
__asm {
	mov eax, dword ptr [esp + 0xc]
	mov ecx, dword ptr [esp + 8]
	mov edx, offset g_viewportScaleX
	rcpss xmm2, dword ptr [eax + 8]
	movss xmm0, dword ptr [eax]
	movss xmm1, dword ptr [eax + 4]
	mulss xmm0, xmm2
	mulss xmm1, xmm2
	mulss xmm0, dword ptr [edx]
	mulss xmm1, dword ptr [edx + 8]
	addss xmm0, dword ptr [edx + 4]
	addss xmm1, dword ptr [edx + 0xc]
	movss dword ptr [ecx], xmm0
	movss dword ptr [ecx + 4], xmm1
	ret 0xc
	ALIGN 16
}
}

// Address: 0x00154180
// Status: matching
// The other way around, with the depth that the point shall have
__declspec(naked) void __stdcall CMGameGL::UnprojectFromScreen(D3DVECTOR * out, float * position, float depth) {
__asm {
	movss xmm7, dword ptr [esp + 0x10]
	mov eax, dword ptr [esp + 0xc]
	mov ecx, dword ptr [esp + 8]
	mov edx, offset g_viewportScaleX
	movss xmm0, dword ptr [eax]
	movss xmm1, dword ptr [eax + 4]
	subss xmm0, dword ptr [edx + 4]
	subss xmm1, dword ptr [edx + 0xc]
	mulss xmm0, dword ptr [esp + 0x10]
	mulss xmm1, dword ptr [esp + 0x10]
	rcpss xmm2, dword ptr [edx]
	rcpss xmm3, dword ptr [edx + 8]
	mulss xmm0, xmm2
	mulss xmm1, xmm3
	movss dword ptr [ecx], xmm0
	movss dword ptr [ecx + 4], xmm1
	movss dword ptr [ecx + 8], xmm7
	ret 0x10
	ALIGN 16
}
}

// Address: 0x001541E0
// Status: matching
// The size of params, a view of 90 degrees, the depth 0.5 to 500
void CMGameGL::SetDefaultViewport(MGLCLASS * params) {
	g_viewport.X = 0;
	g_viewport.Y = 0;
	g_viewport.Width = params->width;
	g_viewport.Height = params->height;
	g_viewport.MinZ = 0.0f;
	g_viewport.MaxZ = 1.0f;
	this->depthBias = 0.0f;
	this->pixelAspect = 1.0f;
	D3DDevice_SetViewport(&g_viewport);
	this->SetProjection(0x4000, 0.5f, 500.0f);
}

// Address: 0x00154250
// Status: matching
__declspec(naked) void __fastcall transpose(D3DMATRIX * mat) {
__asm {
	mov eax, dword ptr [ecx + 0x4]
	mov edx, dword ptr [ecx + 0x10]
	mov dword ptr [ecx + 0x10], eax
	mov dword ptr [ecx + 0x4], edx
	mov eax, dword ptr [ecx + 0x8]
	mov edx, dword ptr [ecx + 0x20]
	mov dword ptr [ecx + 0x20], eax
	mov dword ptr [ecx + 0x8], edx
	mov eax, dword ptr [ecx + 0xc]
	mov edx, dword ptr [ecx + 0x30]
	mov dword ptr [ecx + 0x30], eax
	mov dword ptr [ecx + 0xc], edx
	mov eax, dword ptr [ecx + 0x18]
	mov edx, dword ptr [ecx + 0x24]
	mov dword ptr [ecx + 0x24], eax
	mov dword ptr [ecx + 0x18], edx
	mov eax, dword ptr [ecx + 0x1c]
	mov edx, dword ptr [ecx + 0x34]
	mov dword ptr [ecx + 0x34], eax
	mov dword ptr [ecx + 0x1c], edx
	mov eax, dword ptr [ecx + 0x2c]
	mov edx, dword ptr [ecx + 0x38]
	mov dword ptr [ecx + 0x38], eax
	mov dword ptr [ecx + 0x2c], edx
	ret
	ALIGN 16
}
}

// Address: 0x001542A0
// Status: matching
// The projection comes from the copy kept here, not from the device.
UINT __stdcall CMGameGL::getTransform(UINT type, D3DMATRIX * out, BOOL transposed) {
	if (type != 1) {
		D3DDevice_GetTransform((D3DTRANSFORMSTATETYPE)type, out);
	} else {
		mCopy(out, &g_projectionMatrix);
	}
	if (transposed) {
		transpose(out);
	}
	return 0;
}
