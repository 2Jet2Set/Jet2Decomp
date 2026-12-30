/* JSRF Decompilation: MUSASHI/CWideSegmentBuffer.cpp
The wide line with a quad for each piece between two points, CWideSegmentBuffer (DrawObjects.hpp). The vertices are built
in assembly, by functions that have their own constants.
*/
#include "DrawObjects.hpp"

// Address: 0x001E1788
const DWORD g_absMaskWriteWideSegments = 0x7fffffff;

// Address: 0x001E178C
const float g_halfWriteWideSegments = 0.5f;

// Address: 0x001E1790
const DWORD g_absMaskWriteWideSegmentsAdvance = 0x7fffffff;

// Address: 0x001E1794
const float g_halfWriteWideSegmentsAdvance = 0.5f;

// Address: 0x0015BCD0
// Status: matching
void __stdcall CWideSegmentBuffer::DrawStrip(UINT pointCount) {
	g_drawGraphics->SetCullMode(0);
	g_drawGraphics->setLighting(0);
	g_drawGraphics->setWorldTransform(0, (D3DMATRIX *)-1);
	this->buffer->SetStreamSource(0);
	this->buffer->SelectVertexShader();
	if (pointCount == -1) {
		pointCount = this->count;
	}
	this->buffer->DrawTriangleStrip(pointCount * 4 - 6);
	g_drawGraphics->SetCullMode(1);
}

// Address: 0x0015BD60
// Status: matching
void __stdcall CWideSegmentBuffer::DrawList(UINT pointCount) {
	g_drawGraphics->SetCullMode(0);
	g_drawGraphics->setLighting(0);
	g_drawGraphics->setWorldTransform(0, (D3DMATRIX *)-1);
	this->buffer->SetStreamSource(0);
	this->buffer->SelectVertexShader();
	if (pointCount == -1) {
		pointCount = this->count;
	}
	this->buffer->DrawIndexedTriangleList(pointCount * 2 - 2, 0);
	g_drawGraphics->SetCullMode(1);
}

// Address: 0x0015BDF0
// Status: matching
HRESULT __stdcall CWideSegmentBuffer::QueryInterface(REFIID riid, void * * ppvObject) {
	if (IsEqualIID(riid, IID_CWideSegmentBuffer)) {
		*ppvObject = this;
		this->AddRef();
		return S_OK;
	}
	*ppvObject = 0;
	return E_NOINTERFACE;
}

// Address: 0x0015BE30
// Status: matching
__declspec(naked) void WriteWideSegments(float * dest, const float * source, UINT count, int stride, const float * table,
		float width) {
__asm {
	push esi
	push edi
	mov edi, dword ptr [esp + 0xc]
	mov esi, dword ptr [esp + 0x10]
	mov ecx, dword ptr [esp + 0x14]
	mov edx, dword ptr [esp + 0x18]
	mov eax, dword ptr [esp + 0x1c]
	dec ecx
	movss xmm7, dword ptr [esp + 0x20]
	mulss xmm7, g_halfWriteWideSegments
	movaps xmm6, xmm7
	shufps xmm6, xmm6, 0xe1
	movaps xmm4, xmmword ptr [eax]
	movaps xmm5, xmmword ptr [eax + 0x10]
	movss xmm3, g_absMaskWriteWideSegments
L15BE6B:
	movss xmm0, dword ptr [esi + edx]
	movss xmm1, dword ptr [esi + edx + 4]
	subss xmm0, dword ptr [esi]
	subss xmm1, dword ptr [esi + 4]
	andps xmm0, xmm3
	andps xmm1, xmm3
	comiss xmm0, xmm1
	ja L15BED4
	movaps xmm0, xmmword ptr [esi]
	movaps xmm1, xmm0
	subps xmm0, xmm7
	addps xmm1, xmm7
	movlps qword ptr [edi], xmm0
	movhps qword ptr [edi + 8], xmm0
	movlps qword ptr [edi + 0x10], xmm4
	movlps qword ptr [edi + 0x18], xmm1
	movhps qword ptr [edi + 0x20], xmm1
	movhps qword ptr [edi + 0x28], xmm4
	movaps xmm0, xmmword ptr [esi + edx]
	movaps xmm1, xmm0
	subps xmm0, xmm7
	addps xmm1, xmm7
	movlps qword ptr [edi + 0x30], xmm0
	movhps qword ptr [edi + 0x38], xmm0
	movlps qword ptr [edi + 0x40], xmm5
	movlps qword ptr [edi + 0x48], xmm1
	movhps qword ptr [edi + 0x50], xmm1
	movhps qword ptr [edi + 0x58], xmm5
	jmp L15BF1C
L15BED4:
	movaps xmm0, xmmword ptr [esi]
	movaps xmm1, xmm0
	subps xmm0, xmm6
	addps xmm1, xmm6
	movlps qword ptr [edi], xmm0
	movhps qword ptr [edi + 8], xmm0
	movlps qword ptr [edi + 0x10], xmm4
	movlps qword ptr [edi + 0x18], xmm1
	movhps qword ptr [edi + 0x20], xmm1
	movhps qword ptr [edi + 0x28], xmm4
	movaps xmm0, xmmword ptr [esi + edx]
	movaps xmm1, xmm0
	subps xmm0, xmm6
	addps xmm1, xmm6
	movlps qword ptr [edi + 0x30], xmm0
	movhps qword ptr [edi + 0x38], xmm0
	movlps qword ptr [edi + 0x40], xmm5
	movlps qword ptr [edi + 0x48], xmm1
	movhps qword ptr [edi + 0x50], xmm1
	movhps qword ptr [edi + 0x58], xmm5
L15BF1C:
	add esi, edx
	add edi, 0x60
	dec ecx
	jne L15BE6B
	pop edi
	pop esi
	ret
	ALIGN 16
}
}

// Address: 0x0015BF30
// Status: matching
__declspec(naked) void WriteWideSegmentsAdvance(float * dest, const float * source, UINT count, int stride,
		const float * table, float width) {
__asm {
	push esi
	push edi
	mov edi, dword ptr [esp + 0xc]
	mov esi, dword ptr [esp + 0x10]
	mov ecx, dword ptr [esp + 0x14]
	mov edx, dword ptr [esp + 0x18]
	mov eax, dword ptr [esp + 0x1c]
	dec ecx
	movss xmm7, dword ptr [esp + 0x20]
	mulss xmm7, g_halfWriteWideSegmentsAdvance
	movaps xmm6, xmm7
	shufps xmm6, xmm6, 0xe1
	movaps xmm4, xmmword ptr [eax]
	movaps xmm5, xmmword ptr [eax + 0x10]
	movss xmm3, g_absMaskWriteWideSegmentsAdvance
L15BF6B:
	movss xmm0, dword ptr [esi + edx]
	movss xmm1, dword ptr [esi + edx + 4]
	subss xmm0, dword ptr [esi]
	subss xmm1, dword ptr [esi + 4]
	andps xmm0, xmm3
	andps xmm1, xmm3
	comiss xmm0, xmm1
	ja L15BFDA
	movaps xmm0, xmmword ptr [esi]
	movaps xmm1, xmm0
	subps xmm0, xmm7
	addps xmm1, xmm7
	movlps qword ptr [edi], xmm0
	movhps qword ptr [edi + 8], xmm0
	movlps qword ptr [edi + 0x10], xmm4
	movlps qword ptr [edi + 0x18], xmm1
	movhps qword ptr [edi + 0x20], xmm1
	movhps qword ptr [edi + 0x28], xmm4
	addps xmm4, xmm5
	movaps xmm0, xmmword ptr [esi + edx]
	movaps xmm1, xmm0
	subps xmm0, xmm7
	addps xmm1, xmm7
	movlps qword ptr [edi + 0x30], xmm0
	movhps qword ptr [edi + 0x38], xmm0
	movlps qword ptr [edi + 0x40], xmm4
	movlps qword ptr [edi + 0x48], xmm1
	movhps qword ptr [edi + 0x50], xmm1
	movhps qword ptr [edi + 0x58], xmm4
	addps xmm4, xmm5
	jmp L15C028
L15BFDA:
	movaps xmm0, xmmword ptr [esi]
	movaps xmm1, xmm0
	subps xmm0, xmm6
	addps xmm1, xmm6
	movlps qword ptr [edi], xmm0
	movhps qword ptr [edi + 8], xmm0
	movlps qword ptr [edi + 0x10], xmm4
	movlps qword ptr [edi + 0x18], xmm1
	movhps qword ptr [edi + 0x20], xmm1
	movhps qword ptr [edi + 0x28], xmm4
	addps xmm4, xmm5
	movaps xmm0, xmmword ptr [esi + edx]
	movaps xmm1, xmm0
	subps xmm0, xmm6
	addps xmm1, xmm6
	movlps qword ptr [edi + 0x30], xmm0
	movhps qword ptr [edi + 0x38], xmm0
	movlps qword ptr [edi + 0x40], xmm4
	movlps qword ptr [edi + 0x48], xmm1
	movhps qword ptr [edi + 0x50], xmm1
	movhps qword ptr [edi + 0x58], xmm4
	addps xmm4, xmm5
L15C028:
	add esi, edx
	add edi, 0x60
	dec ecx
	jne L15BF6B
	pop edi
	pop esi
	ret
	ALIGN 16
}
}

// Address: 0x0015C040
// Status: matching
HRESULT __stdcall CWideSegmentBuffer::WriteVertices(const void * source, UINT rows, int stride) {
	BYTE * data = NULL;
	HRESULT res = this->buffer->LockVertices(&data, 0);
	if (res >= 0) {
		if (this->advanceTexCoords == 0) {
			WriteWideSegments((float *)data, (const float *)source, rows, stride, this->texCoords, this->lineWidth);
		} else {
			WriteWideSegmentsAdvance((float *)data, (const float *)source, rows, stride, this->texCoords, this->lineWidth);
		}
		this->buffer->UnlockVertices();
		res = 0;
	}
	return res;
}
