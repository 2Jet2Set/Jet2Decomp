/* JSRF Decompilation: MUSASHI/CQuadBufferDraw.cpp
How a CQuadBuffer writes and draws its quads. The vertices are built in assembly.
*/
#include "DrawObjects.hpp"

// Address: 0x0015C280
// Status: matching
// The corners of the block are scaled, turned by the angle when there is one, and moved to the place of the quad, which
// goes through the current matrix. The colour is that of desc, the texture coordinates those of the block.
__declspec(naked) void __fastcall BuildQuadVertices(DWORD * dest, const QuadDesc * desc, const BYTE * memory) {
__asm {
	mov eax, g_currentMatrixSlot
	mov eax, dword ptr [eax]
	movss xmm0, dword ptr [edx]
	movss xmm1, dword ptr [edx + 4]
	movss xmm2, dword ptr [edx + 8]
	shufps xmm0, xmm0, 0
	shufps xmm1, xmm1, 0
	shufps xmm2, xmm2, 0
	mulps xmm0, xmmword ptr [eax]
	mulps xmm1, xmmword ptr [eax + 0x10]
	mulps xmm2, xmmword ptr [eax + 0x20]
	addps xmm0, xmmword ptr [eax + 0x30]
	addps xmm2, xmm1
	addps xmm2, xmm0
	movss xmm0, xmm2
	shufps xmm2, xmm2, 0xf9
	movaps xmm1, xmm2
	shufps xmm2, xmm2, 0xf9
	push ebx
	push esi
	push edi
	push ebp
	mov eax, dword ptr [edx + 0x14]
	mov ebx, 0x18
	mov esi, dword ptr [esp + 0x14]
	imul eax, ebx
	lea esi, [esi + eax*4]
	mov edi, dword ptr [edx + 0xc]
	test edi, edi
	jne L15C410
	mov ebp, dword ptr [edx + 0x10]
	movss xmm3, dword ptr [edx + 0x18]
	movss xmm4, dword ptr [edx + 0x1c]
	movss xmm5, dword ptr [esi]
	movss xmm6, dword ptr [esi + 4]
	movss xmm7, dword ptr [esi + 8]
	mulss xmm5, xmm3
	mulss xmm6, xmm4
	addss xmm5, xmm0
	addss xmm6, xmm1
	addss xmm7, xmm2
	movss dword ptr [ecx], xmm5
	movss dword ptr [ecx + 4], xmm6
	movss dword ptr [ecx + 8], xmm7
	mov dword ptr [ecx + 0xc], ebp
	mov eax, dword ptr [esi + 0xc]
	mov ebx, dword ptr [esi + 0x10]
	mov dword ptr [ecx + 0x10], eax
	mov dword ptr [ecx + 0x14], ebx
	add esi, 0x18
	add ecx, 0x18
	movss xmm5, dword ptr [esi]
	movss xmm6, dword ptr [esi + 4]
	movss xmm7, dword ptr [esi + 8]
	mulss xmm5, xmm3
	mulss xmm6, xmm4
	addss xmm5, xmm0
	addss xmm6, xmm1
	addss xmm7, xmm2
	movss dword ptr [ecx], xmm5
	movss dword ptr [ecx + 4], xmm6
	movss dword ptr [ecx + 8], xmm7
	mov dword ptr [ecx + 0xc], ebp
	mov eax, dword ptr [esi + 0xc]
	mov ebx, dword ptr [esi + 0x10]
	mov dword ptr [ecx + 0x10], eax
	mov dword ptr [ecx + 0x14], ebx
	add esi, 0x18
	add ecx, 0x18
	movss xmm5, dword ptr [esi]
	movss xmm6, dword ptr [esi + 4]
	movss xmm7, dword ptr [esi + 8]
	mulss xmm5, xmm3
	mulss xmm6, xmm4
	addss xmm5, xmm0
	addss xmm6, xmm1
	addss xmm7, xmm2
	movss dword ptr [ecx], xmm5
	movss dword ptr [ecx + 4], xmm6
	movss dword ptr [ecx + 8], xmm7
	mov dword ptr [ecx + 0xc], ebp
	mov eax, dword ptr [esi + 0xc]
	mov ebx, dword ptr [esi + 0x10]
	mov dword ptr [ecx + 0x10], eax
	mov dword ptr [ecx + 0x14], ebx
	add esi, 0x18
	add ecx, 0x18
	movss xmm5, dword ptr [esi]
	movss xmm6, dword ptr [esi + 4]
	movss xmm7, dword ptr [esi + 8]
	mulss xmm5, xmm3
	mulss xmm6, xmm4
	addss xmm5, xmm0
	addss xmm6, xmm1
	addss xmm7, xmm2
	movss dword ptr [ecx], xmm5
	movss dword ptr [ecx + 4], xmm6
	movss dword ptr [ecx + 8], xmm7
	mov dword ptr [ecx + 0xc], ebp
	mov eax, dword ptr [esi + 0xc]
	mov ebx, dword ptr [esi + 0x10]
	mov dword ptr [ecx + 0x10], eax
	mov dword ptr [ecx + 0x14], ebx
	add esi, 0x18
	add ecx, 0x18
	pop ebp
	pop edi
	pop esi
	pop ebx
	ret 4
	mov edi, edi
L15C410:
	sar edi, 1
	and edi, 0x7ff8
	add edi, g_sinCosTable
	mov ebp, dword ptr [edx + 0x10]
	movss xmm5, dword ptr [esi]
	movss xmm6, dword ptr [esi + 4]
	movss xmm7, dword ptr [esi + 8]
	mulss xmm5, dword ptr [edx + 0x18]
	mulss xmm6, dword ptr [edx + 0x1c]
	movss xmm3, xmm5
	movss xmm4, xmm6
	mulss xmm5, dword ptr [edi + 4]
	mulss xmm6, dword ptr [edi + 4]
	mulss xmm4, dword ptr [edi]
	mulss xmm3, dword ptr [edi]
	subss xmm5, xmm4
	addss xmm6, xmm3
	addss xmm5, xmm0
	addss xmm6, xmm1
	addss xmm7, xmm2
	movss dword ptr [ecx], xmm5
	movss dword ptr [ecx + 4], xmm6
	movss dword ptr [ecx + 8], xmm7
	mov dword ptr [ecx + 0xc], ebp
	mov eax, dword ptr [esi + 0xc]
	mov ebx, dword ptr [esi + 0x10]
	mov dword ptr [ecx + 0x10], eax
	mov dword ptr [ecx + 0x14], ebx
	add esi, 0x18
	add ecx, 0x18
	movss xmm5, dword ptr [esi]
	movss xmm6, dword ptr [esi + 4]
	movss xmm7, dword ptr [esi + 8]
	mulss xmm5, dword ptr [edx + 0x18]
	mulss xmm6, dword ptr [edx + 0x1c]
	movss xmm3, xmm5
	movss xmm4, xmm6
	mulss xmm5, dword ptr [edi + 4]
	mulss xmm6, dword ptr [edi + 4]
	mulss xmm4, dword ptr [edi]
	mulss xmm3, dword ptr [edi]
	subss xmm5, xmm4
	addss xmm6, xmm3
	addss xmm5, xmm0
	addss xmm6, xmm1
	addss xmm7, xmm2
	movss dword ptr [ecx], xmm5
	movss dword ptr [ecx + 4], xmm6
	movss dword ptr [ecx + 8], xmm7
	mov dword ptr [ecx + 0xc], ebp
	mov eax, dword ptr [esi + 0xc]
	mov ebx, dword ptr [esi + 0x10]
	mov dword ptr [ecx + 0x10], eax
	mov dword ptr [ecx + 0x14], ebx
	add esi, 0x18
	add ecx, 0x18
	movss xmm5, dword ptr [esi]
	movss xmm6, dword ptr [esi + 4]
	movss xmm7, dword ptr [esi + 8]
	mulss xmm5, dword ptr [edx + 0x18]
	mulss xmm6, dword ptr [edx + 0x1c]
	movss xmm3, xmm5
	movss xmm4, xmm6
	mulss xmm5, dword ptr [edi + 4]
	mulss xmm6, dword ptr [edi + 4]
	mulss xmm4, dword ptr [edi]
	mulss xmm3, dword ptr [edi]
	subss xmm5, xmm4
	addss xmm6, xmm3
	addss xmm5, xmm0
	addss xmm6, xmm1
	addss xmm7, xmm2
	movss dword ptr [ecx], xmm5
	movss dword ptr [ecx + 4], xmm6
	movss dword ptr [ecx + 8], xmm7
	mov dword ptr [ecx + 0xc], ebp
	mov eax, dword ptr [esi + 0xc]
	mov ebx, dword ptr [esi + 0x10]
	mov dword ptr [ecx + 0x10], eax
	mov dword ptr [ecx + 0x14], ebx
	add esi, 0x18
	add ecx, 0x18
	movss xmm5, dword ptr [esi]
	movss xmm6, dword ptr [esi + 4]
	movss xmm7, dword ptr [esi + 8]
	mulss xmm5, dword ptr [edx + 0x18]
	mulss xmm6, dword ptr [edx + 0x1c]
	movss xmm3, xmm5
	movss xmm4, xmm6
	mulss xmm5, dword ptr [edi + 4]
	mulss xmm6, dword ptr [edi + 4]
	mulss xmm4, dword ptr [edi]
	mulss xmm3, dword ptr [edi]
	subss xmm5, xmm4
	addss xmm6, xmm3
	addss xmm5, xmm0
	addss xmm6, xmm1
	addss xmm7, xmm2
	movss dword ptr [ecx], xmm5
	movss dword ptr [ecx + 4], xmm6
	movss dword ptr [ecx + 8], xmm7
	mov dword ptr [ecx + 0xc], ebp
	mov eax, dword ptr [esi + 0xc]
	mov ebx, dword ptr [esi + 0x10]
	mov dword ptr [ecx + 0x10], eax
	mov dword ptr [ecx + 0x14], ebx
	add esi, 0x18
	add ecx, 0x18
	pop ebp
	pop edi
	pop esi
	pop ebx
	ret 4
	ALIGN 16
}
}

// Address: 0x0015C5D0
// Status: matching
HRESULT __stdcall CQuadBuffer::AddQuad(const QuadDesc * desc) {
	this->used++;
	BuildQuadVertices(this->cursor, desc, this->mem);
	this->cursor += 0x18;
	return 0;
}

// Address: 0x0015C600
// Status: matching
// The descriptions are stride bytes apart.
HRESULT __stdcall CQuadBuffer::FillQuads(const QuadDesc * desc, UINT count, UINT stride) {
	DWORD * vertices = NULL;
	if (this->buffer->LockVertices((BYTE * *)&vertices, 0) >= 0) {
		const BYTE * source = (const BYTE *)desc;
		for (UINT i = 0; i < count; i++) {
			BuildQuadVertices(vertices, (const QuadDesc *)source, this->mem);
			vertices += 0x18;
			source += stride;
		}
		this->used = count;
		this->buffer->UnlockVertices();
	}
	return 0;
}

// Address: 0x0015C670
// Status: matching
HRESULT __stdcall CQuadBuffer::DrawOneQuad(const QuadDesc * desc) {
	this->cursor = NULL;
	HRESULT res = this->buffer->LockVertices((BYTE * *)&this->cursor, 0);
	if (res >= 0) {
		BuildQuadVertices(this->cursor, desc, this->mem);
		this->buffer->UnlockVertices();
		g_drawGraphics->setTransform(D3DTS_WORLD, 0);
		this->buffer->SelectVertexShader();
		this->buffer->SetStreamSource(0);
		res = this->buffer->DrawQuadList(1);
	}
	return res;
}

// Address: 0x0015C6E0
// Status: matching
// -1 draws those that were written last.
HRESULT __stdcall CQuadBuffer::DrawQuads(UINT count) {
	g_drawGraphics->setTransform(D3DTS_WORLD, 0);
	this->buffer->SelectVertexShader();
	this->buffer->SetStreamSource(0);
	if (count == -1) {
		count = this->used;
	}
	return this->buffer->DrawQuadList(count);
}
