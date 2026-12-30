/* JSRF Decompilation: MUSASHI/CShadowList.cpp
How a CShadowList draws its shadow volumes: the vertices and the faces are written anew each time, in assembly.
*/
#include "fold_CShadowList.h"
#include "DrawObjects.hpp"

// Address: 0x00265128
float * g_lightVector = 0;

// Address: 0x0026512C
float g_lightVectorStorage[8] = { 0 };

// Address: 0x0015AA70
// Status: matching
// The light comes from (1, -1, 1) until SetLightVector changes it.
HRESULT __stdcall InitShadowLight(CDrawFactory * self) {
	g_lightVector = (float *)(((DWORD)g_lightVectorStorage + 15) & ~15);
	g_lightVector[0] = 1.0f;
	g_lightVector[1] = -1.0f;
	g_lightVector[2] = 1.0f;
	return CreateShadowVolumeShader(g_drawGraphics);
}

// Address: 0x0015AAB0
// Status: matching
void __stdcall ReleaseShadowShader(CDrawFactory * self) {
	ReleaseShadowVolumeShader();
}

// Address: 0x0015AAC0
// Status: matching
// Moves every second vertex from its place in source along the light.
__declspec(naked) void __fastcall ExtrudeVertices(float * dest, const float * source, int vertexCount) {
__asm {
	mov eax, g_lightVector
	movaps xmm1, [eax]
	mov eax, dword ptr [esp + 4]
	add ecx, 0x10
	sar eax, 1
L15aad1:
	movaps xmm0, [edx]
	addps xmm0, xmm1
	movaps [ecx], xmm0
	add edx, 0x10
	add ecx, 0x20
	dec eax
	jne L15aad1
	ret 4
	ALIGN 16
}
}

// Address: 0x0015AAF0
// Status: matching
// Sets facing to 0 for the triangles that the light goes with, and to -1 for the others.
__declspec(naked) void __fastcall MarkFacingTriangles(ShadowTriangle * triangles, UINT count) {
__asm {
	push ebx
	mov eax, g_lightVector
	movss xmm4, dword ptr [eax]
	movss xmm5, dword ptr [eax + 4]
	movss xmm6, dword ptr [eax + 8]
	xorps xmm7, xmm7
	mov ebx, 0xffffffff
L15ab0c:
	movss xmm0, dword ptr [ecx + 0x10]
	mulss xmm0, xmm4
	movss xmm1, dword ptr [ecx + 0x14]
	mulss xmm1, xmm5
	movss xmm2, dword ptr [ecx + 0x18]
	mulss xmm2, xmm6
	addss xmm0, xmm1
	addss xmm0, xmm2
	xor eax, eax
	comiss xmm0, xmm7
	cmovbe eax, ebx
	mov dword ptr [ecx + 0x1c], eax
	add ecx, 0x20
	dec edx
	jne L15ab0c
	pop ebx
	ret
	ALIGN 16
}
}

// Address: 0x0015AB50
// Status: matching
// Writes the sides of the shadow volume and returns the number of their triangles: two for every edge between a triangle
// with facing 0 and one without, from the edge to the same edge moved by the light.
__declspec(naked) int __fastcall WriteSideFaces(WORD * out, const ShadowTriangle * t, UINT count) {
__asm {
	push ebx
	push esi
	push edi
	push ebp
	mov esi, edx
	mov edi, ecx
	mov ecx, [esp + 0x14]
	xor ebx, ebx
next:
	mov eax, [edx + 0x1c]
	test eax, eax
	jne skip
	movzx eax, word ptr [edx + 8]
	shl eax, 5
	mov eax, [esi + eax + 0x1c]
	test eax, eax
	je edge1
	mov eax, [edx]
	mov [edi], eax
	inc eax
	mov [edi + 4], eax
	rol eax, 0x10
	inc eax
	mov [edi + 8], eax
	add edi, 0xc
	add ebx, 2
edge1:
	movzx eax, word ptr [edx + 0xa]
	shl eax, 5
	mov eax, [esi + eax + 0x1c]
	test eax, eax
	je edge2
	movzx eax, word ptr [edx + 4]
	movzx ebp, word ptr [edx + 2]
	shl eax, 0x10
	or eax, ebp
	mov [edi], eax
	inc eax
	mov [edi + 4], eax
	rol eax, 0x10
	inc eax
	mov [edi + 8], eax
	add edi, 0xc
	add ebx, 2
edge2:
	movzx eax, word ptr [edx + 0xc]
	shl eax, 5
	mov eax, [esi + eax + 0x1c]
	test eax, eax
	je skip
	mov eax, [edx + 4]
	mov [edi], eax
	inc eax
	mov [edi + 4], eax
	rol eax, 0x10
	inc eax
	mov [edi + 8], eax
	add edi, 0xc
	add ebx, 2
skip:
	add edx, 0x20
	dec ecx
	jne next
	mov eax, ebx
	pop ebp
	pop edi
	pop esi
	pop ebx
	ret 4
}
}

// Address: 0x0015ABF0
// Status: matching
// Closes one end of the volume and returns the number of triangles: a fan over the sides' edges at that end, from the first
// of edges on.
__declspec(naked) int __fastcall WriteCap(WORD * out, const WORD * edges) {
__asm {
	push ebx
	push esi
	push edi
	push ebp
	mov edi, ecx
	mov ebx, [edx]
	mov ecx, ebx
	and ebx, 0xffff
	shr ecx, 0x10
	xor eax, eax
	lea ebp, [edx + 0xc]
again:
	mov esi, ebp
search:
	mov edx, [esi]
	cmp dx, cx
	je found
	add esi, 0xc
	jmp search
found:
	shr edx, 0x10
	cmp dx, bx
	je done
	mov [edi], bx
	mov [edi + 2], dx
	mov [edi + 4], cx
	mov ecx, edx
	inc eax
	add edi, 6
	jmp again
done:
	pop ebp
	pop edi
	pop esi
	pop ebx
	ret
	ALIGN 16
}
}

// Address: 0x0015AC40
// Status: matching
// The light, turned into the space of the mesh and made length long
__declspec(naked) void __fastcall SetLightVector(const float * vector, const float * matrix, float length) {
__asm {
	mov eax, g_lightVector
	movss xmm5, dword ptr [ecx]
	movss xmm6, dword ptr [ecx + 4]
	movss xmm7, dword ptr [ecx + 8]
	movss xmm0, dword ptr [edx]
	mulss xmm0, xmm5
	movss xmm1, dword ptr [edx + 4]
	mulss xmm1, xmm6
	movss xmm2, dword ptr [edx + 8]
	mulss xmm2, xmm7
	addss xmm0, xmm1
	addss xmm0, xmm2
	movss xmm1, dword ptr [edx + 0x10]
	mulss xmm1, xmm5
	movss xmm2, dword ptr [edx + 0x14]
	mulss xmm2, xmm6
	movss xmm3, dword ptr [edx + 0x18]
	mulss xmm3, xmm7
	addss xmm1, xmm2
	addss xmm1, xmm3
	movss xmm2, dword ptr [edx + 0x20]
	mulss xmm2, xmm5
	movss xmm3, dword ptr [edx + 0x24]
	mulss xmm3, xmm6
	movss xmm4, dword ptr [edx + 0x28]
	mulss xmm4, xmm7
	addss xmm2, xmm3
	addss xmm2, xmm4
	movss xmm4, xmm0
	movss xmm5, xmm1
	movss xmm6, xmm2
	mulss xmm4, xmm4
	mulss xmm5, xmm5
	mulss xmm6, xmm6
	addss xmm4, xmm5
	addss xmm4, xmm6
	rcpss xmm4, xmm4
	mulss xmm4, dword ptr [esp + 4]
	mulss xmm0, xmm4
	mulss xmm1, xmm4
	mulss xmm2, xmm4
	movss dword ptr [eax], xmm0
	movss dword ptr [eax + 4], xmm1
	movss dword ptr [eax + 8], xmm2
	ret 4
	ALIGN 16
}
}

// Address: 0x0015AD10
// Status: matching
// The light is that of the scene. Two locals with their own blocks hold the locked memory, or one of them takes a place of
// its own.
void __stdcall CShadowList::DrawShadowVolume(MeshEntry * entry, float length) {
	CVertexBuffer * buffer = entry->buffer;
	float * light = (float *)g_drawGraphics->GetProperty(ePROPERTY_LIGHTDIRECTION, 0);
	SetLightVector(light, GetCurrentMatrixPointer(), length);
	{
		BYTE * data = NULL;
		if (buffer->LockVertices(&data, 0) >= 0) {
			ExtrudeVertices((float *)data, (const float *)entry->vertices, buffer->GetBufferProperty(eBUFFERPROPERTY_VERTEXCOUNT));
			buffer->UnlockVertices();
		}
	}
	MarkFacingTriangles(entry->block, entry->triangleCount);
	int triangles = 0;
	{
		WORD * indices;
		if (entry->buffer->GetIndexData(&indices, 0) >= 0) {
			triangles = WriteSideFaces(indices, entry->block, entry->triangleCount);
			if (this->caps & eSHADOWCAP_MESH) {
				triangles += WriteCap(indices + triangles * 3, indices);
			}
			if (this->caps & eSHADOWCAP_END) {
				triangles += WriteCap(indices + triangles * 3, indices + 4);
			}
			entry->buffer->UnlockIndices();
		}
	}
	g_drawGraphics->setTransform(D3DTS_WORLD, (D3DMATRIX *)-1);
	g_drawGraphics->setLighting(0);
	buffer->SelectVertexShader();
	buffer->SetStreamSource(0);
	buffer->DrawIndexedTriangleList(triangles, 0);
	entry->drawnTriangleCount = triangles;
}

// Address: 0x0015AE20
// Status: matching
void __stdcall CShadowList::RedrawShadowVolume(MeshEntry * entry) {
	g_drawGraphics->setTransform(D3DTS_WORLD, (D3DMATRIX *)-1);
	g_drawGraphics->setLighting(0);
	CVertexBuffer * buffer = entry->buffer;
	buffer->SelectVertexShader();
	buffer->SetStreamSource(0);
	buffer->DrawIndexedTriangleList(entry->drawnTriangleCount, 0);
}

// Address: 0x0015AE70
// Status: matching
void __stdcall CShadowList::SetCaps(DWORD caps) {
	this->caps = caps;
}
