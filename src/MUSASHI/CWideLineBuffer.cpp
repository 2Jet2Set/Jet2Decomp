/* JSRF Decompilation: MUSASHI/CWideLineBuffer.cpp
The wide line through all its points, CWideLineBuffer (DrawObjects.hpp), which is widened along x or along y. The vertices
are built in assembly, by functions that have a constant each.
*/
#include "DrawObjects.hpp"

// Address: 0x001E1768
const float g_halfWriteWidePointX = 0.5f;

// Address: 0x001E176C
const float g_halfWriteWidePointY = 0.5f;

// Address: 0x001E1770
const float g_halfWriteWidePointAdvanceX = 0.5f;

// Address: 0x001E1774
const float g_halfWriteWidePointAdvanceY = 0.5f;

// Address: 0x001E1778
const float g_halfWriteWidePointsX = 0.5f;

// Address: 0x001E177C
const float g_halfWriteWidePointsY = 0.5f;

// Address: 0x001E1780
const float g_halfWriteWidePointsAdvanceX = 0.5f;

// Address: 0x001E1784
const float g_halfWriteWidePointsAdvanceY = 0.5f;

// Address: 0x0015B630
// Status: matching
// widenVertically 1 widens the line along y, everything else along x.
void __stdcall CWideLineBuffer::SetLineWidth(float lineWidth, DWORD widenVertically) {
	this->lineWidth = lineWidth;
	this->widenVertically = widenVertically;
}

// Address: 0x0015B650
// Status: matching
void __stdcall CWideLineBuffer::DrawStrip(UINT vertexCount) {
	g_drawGraphics->SetCullMode(0);
	g_drawGraphics->setLighting(0);
	g_drawGraphics->setWorldTransform(0, (D3DMATRIX *)-1);
	this->buffer->SetStreamSource(0);
	this->buffer->SelectVertexShader();
	if (vertexCount == -1) {
		vertexCount = this->count;
	}
	this->buffer->DrawTriangleStrip(vertexCount * 2 - 2);
	g_drawGraphics->SetCullMode(1);
}

// Address: 0x0015B6E0
// Status: matching
void __stdcall CWideLineBuffer::DrawList(UINT vertexCount) {
	g_drawGraphics->SetCullMode(0);
	g_drawGraphics->setLighting(0);
	g_drawGraphics->setWorldTransform(0, (D3DMATRIX *)-1);
	this->buffer->SetStreamSource(0);
	this->buffer->SelectVertexShader();
	if (vertexCount == -1) {
		vertexCount = this->count;
	}
	this->buffer->DrawIndexedTriangleList(vertexCount & ~1, 0);
	g_drawGraphics->SetCullMode(1);
}

// Address: 0x0015B770
// Status: matching
// The two vertices of a point, half the width to each side of it
__declspec(naked) void WriteWidePointX(float * dest, const float * source, UINT selector, const float * table,
		float width) {
__asm {
	mov ecx, dword ptr [esp + 0xc]
	mov eax, dword ptr [esp + 0x10]
	and ecx, 1
	shl ecx, 4
	movaps xmm5, xmmword ptr [eax + ecx]
	mov edx, dword ptr [esp + 4]
	mov ecx, dword ptr [esp + 8]
	movss xmm7, dword ptr [esp + 0x14]
	mulss xmm7, g_halfWriteWidePointX
	movaps xmm0, xmmword ptr [ecx]
	movaps xmm1, xmm0
	subps xmm0, xmm7
	addps xmm1, xmm7
	movlps qword ptr [edx], xmm0
	movhps qword ptr [edx + 8], xmm0
	movlps qword ptr [edx + 0x10], xmm5
	movlps qword ptr [edx + 0x18], xmm1
	movhps qword ptr [edx + 0x20], xmm1
	movhps qword ptr [edx + 0x28], xmm5
	ret
	ALIGN 16
}
}

// Address: 0x0015B7C0
// Status: matching
__declspec(naked) void WriteWidePointY(float * dest, const float * source, UINT selector, const float * table,
		float width) {
__asm {
	mov ecx, dword ptr [esp + 0xc]
	mov eax, dword ptr [esp + 0x10]
	and ecx, 1
	shl ecx, 4
	movaps xmm5, xmmword ptr [eax + ecx]
	mov edx, dword ptr [esp + 4]
	mov ecx, dword ptr [esp + 8]
	movss xmm7, dword ptr [esp + 0x14]
	mulss xmm7, g_halfWriteWidePointY
	shufps xmm7, xmm7, 0xe1
	movaps xmm0, xmmword ptr [ecx]
	movaps xmm1, xmm0
	subps xmm0, xmm7
	addps xmm1, xmm7
	movlps qword ptr [edx], xmm0
	movhps qword ptr [edx + 8], xmm0
	movlps qword ptr [edx + 0x10], xmm5
	movlps qword ptr [edx + 0x18], xmm1
	movhps qword ptr [edx + 0x20], xmm1
	movhps qword ptr [edx + 0x28], xmm5
	ret
}
}

// Address: 0x0015B810
// Status: matching
// The same, where the texture goes on from point to point
__declspec(naked) void WriteWidePointAdvanceX(float * dest, const float * source, UINT selector, const float * table,
		float width) {
__asm {
	mov eax, dword ptr [esp + 0x10]
	mov edx, dword ptr [esp + 4]
	mov ecx, dword ptr [esp + 8]
	movaps xmm5, xmmword ptr [eax]
	movss xmm7, dword ptr [esp + 0x14]
	mulss xmm7, g_halfWriteWidePointAdvanceX
	movaps xmm0, xmmword ptr [ecx]
	addps xmm6, xmm5
	movaps xmm1, xmm0
	subps xmm0, xmm7
	addps xmm1, xmm7
	movlps qword ptr [edx], xmm0
	movhps qword ptr [edx + 8], xmm0
	movlps qword ptr [edx + 0x10], xmm5
	movlps qword ptr [edx + 0x18], xmm1
	movhps qword ptr [edx + 0x20], xmm1
	movhps qword ptr [edx + 0x28], xmm5
	addps xmm5, xmmword ptr [eax + 0x10]
	movaps xmmword ptr [eax], xmm5
	ret
	ALIGN 16
}
}

// Address: 0x0015B860
// Status: matching
__declspec(naked) void WriteWidePointAdvanceY(float * dest, const float * source, UINT selector, const float * table,
		float width) {
__asm {
	mov eax, dword ptr [esp + 0x10]
	mov edx, dword ptr [esp + 4]
	mov ecx, dword ptr [esp + 8]
	movaps xmm5, xmmword ptr [eax]
	movss xmm7, dword ptr [esp + 0x14]
	mulss xmm7, g_halfWriteWidePointAdvanceY
	shufps xmm7, xmm7, 0xe1
	movaps xmm0, xmmword ptr [ecx]
	movaps xmm1, xmm0
	subps xmm0, xmm7
	addps xmm1, xmm7
	movlps qword ptr [edx], xmm0
	movhps qword ptr [edx + 8], xmm0
	movlps qword ptr [edx + 0x10], xmm5
	movlps qword ptr [edx + 0x18], xmm1
	movhps qword ptr [edx + 0x20], xmm1
	movhps qword ptr [edx + 0x28], xmm5
	addps xmm5, xmmword ptr [eax + 0x10]
	movaps xmmword ptr [eax], xmm5
	ret
	ALIGN 16
}
}

// Address: 0x0015B8B0
// Status: matching
HRESULT __stdcall CWideLineBuffer::AppendVector(const DWORD * vector) {
	if (this->advanceTexCoords == 0) {
		if (this->widenVertically == 1) {
			WriteWidePointY((float *)this->locked, (const float *)vector, this->appendCount, this->texCoords,
					this->lineWidth);
		} else {
			WriteWidePointX((float *)this->locked, (const float *)vector, this->appendCount, this->texCoords,
					this->lineWidth);
		}
	} else {
		if (this->widenVertically == 1) {
			WriteWidePointAdvanceY((float *)this->locked, (const float *)vector, this->appendCount, this->texCoords,
					this->lineWidth);
		} else {
			WriteWidePointAdvanceX((float *)this->locked, (const float *)vector, this->appendCount, this->texCoords,
					this->lineWidth);
		}
	}
	this->appendCount++;
	this->locked += 12;
	return 0;
}

// Address: 0x0015B9A0
// Status: matching
HRESULT __stdcall CWideLineBuffer::QueryInterface(REFIID riid, void * * ppvObject) {
	if (IsEqualIID(riid, IID_CWideLineBuffer)) {
		*ppvObject = this;
		this->AddRef();
		return S_OK;
	}
	*ppvObject = 0;
	return E_NOINTERFACE;
}

// Address: 0x0015B9E0
// Status: matching
__declspec(naked) void WriteWidePointsX(float * dest, const float * source, UINT count, int stride, const float * table,
		float width) {
__asm {
	push esi
	push edi
	mov edi, dword ptr [esp + 0xc]
	mov esi, dword ptr [esp + 0x10]
	mov ecx, dword ptr [esp + 0x14]
	mov edx, dword ptr [esp + 0x18]
	mov eax, dword ptr [esp + 0x1c]
	movss xmm7, dword ptr [esp + 0x20]
	mulss xmm7, g_halfWriteWidePointsX
	movaps xmm5, xmmword ptr [eax]
	movaps xmm6, xmmword ptr [eax + 0x10]
L15BA0B:
	movaps xmm0, xmmword ptr [esi]
	movaps xmm1, xmm0
	subps xmm0, xmm7
	addps xmm1, xmm7
	movlps qword ptr [edi], xmm0
	movhps qword ptr [edi + 8], xmm0
	movlps qword ptr [edi + 0x10], xmm5
	movlps qword ptr [edi + 0x18], xmm1
	movhps qword ptr [edi + 0x20], xmm1
	movhps qword ptr [edi + 0x28], xmm5
	add esi, edx
	add edi, 0x30
	dec ecx
	je L15BA61
	movaps xmm0, xmmword ptr [esi]
	movaps xmm1, xmm0
	subps xmm0, xmm7
	addps xmm1, xmm7
	movlps qword ptr [edi], xmm0
	movhps qword ptr [edi + 8], xmm0
	movlps qword ptr [edi + 0x10], xmm6
	movlps qword ptr [edi + 0x18], xmm1
	movhps qword ptr [edi + 0x20], xmm1
	movhps qword ptr [edi + 0x28], xmm6
	add esi, edx
	add edi, 0x30
	dec ecx
	jne L15BA0B
L15BA61:
	pop edi
	pop esi
	ret
	ALIGN 16
}
}

// Address: 0x0015BA70
// Status: matching
__declspec(naked) void WriteWidePointsY(float * dest, const float * source, UINT count, int stride, const float * table,
		float width) {
__asm {
	push esi
	push edi
	mov edi, dword ptr [esp + 0xc]
	mov esi, dword ptr [esp + 0x10]
	mov ecx, dword ptr [esp + 0x14]
	mov edx, dword ptr [esp + 0x18]
	mov eax, dword ptr [esp + 0x1c]
	movss xmm7, dword ptr [esp + 0x20]
	mulss xmm7, g_halfWriteWidePointsY
	shufps xmm7, xmm7, 0xe1
	movaps xmm5, xmmword ptr [eax]
	movaps xmm6, xmmword ptr [eax + 0x10]
L15BA9F:
	movaps xmm0, xmmword ptr [esi]
	movaps xmm1, xmm0
	subps xmm0, xmm7
	addps xmm1, xmm7
	movlps qword ptr [edi], xmm0
	movhps qword ptr [edi + 8], xmm0
	movlps qword ptr [edi + 0x10], xmm5
	movlps qword ptr [edi + 0x18], xmm1
	movhps qword ptr [edi + 0x20], xmm1
	movhps qword ptr [edi + 0x28], xmm5
	add esi, edx
	add edi, 0x30
	dec ecx
	je L15BAF5
	movaps xmm0, xmmword ptr [esi]
	movaps xmm1, xmm0
	subps xmm0, xmm7
	addps xmm1, xmm7
	movlps qword ptr [edi], xmm0
	movhps qword ptr [edi + 8], xmm0
	movlps qword ptr [edi + 0x10], xmm6
	movlps qword ptr [edi + 0x18], xmm1
	movhps qword ptr [edi + 0x20], xmm1
	movhps qword ptr [edi + 0x28], xmm6
	add esi, edx
	add edi, 0x30
	dec ecx
	jne L15BA9F
L15BAF5:
	pop edi
	pop esi
	ret
	ALIGN 16
}
}

// Address: 0x0015BB00
// Status: matching
__declspec(naked) void WriteWidePointsAdvanceX(float * dest, const float * source, UINT count, int stride,
		const float * table, float width) {
__asm {
	push esi
	push edi
	mov edi, dword ptr [esp + 0xc]
	mov esi, dword ptr [esp + 0x10]
	mov ecx, dword ptr [esp + 0x14]
	mov edx, dword ptr [esp + 0x18]
	mov eax, dword ptr [esp + 0x1c]
	movss xmm7, dword ptr [esp + 0x20]
	mulss xmm7, g_halfWriteWidePointsAdvanceX
	movaps xmm5, xmmword ptr [eax]
	movaps xmm6, xmmword ptr [eax + 0x10]
L15BB2B:
	movaps xmm0, xmmword ptr [esi]
	movaps xmm1, xmm0
	subps xmm0, xmm7
	addps xmm1, xmm7
	movlps qword ptr [edi], xmm0
	movhps qword ptr [edi + 8], xmm0
	movlps qword ptr [edi + 0x10], xmm5
	movlps qword ptr [edi + 0x18], xmm1
	movhps qword ptr [edi + 0x20], xmm1
	movhps qword ptr [edi + 0x28], xmm5
	addps xmm5, xmm6
	add esi, edx
	add edi, 0x30
	dec ecx
	je L15BB87
	movaps xmm0, xmmword ptr [esi]
	movaps xmm1, xmm0
	subps xmm0, xmm7
	addps xmm1, xmm7
	movlps qword ptr [edi], xmm0
	movhps qword ptr [edi + 8], xmm0
	movlps qword ptr [edi + 0x10], xmm5
	movlps qword ptr [edi + 0x18], xmm1
	movhps qword ptr [edi + 0x20], xmm1
	movhps qword ptr [edi + 0x28], xmm5
	addps xmm5, xmm6
	add esi, edx
	add edi, 0x30
	dec ecx
	jne L15BB2B
L15BB87:
	pop edi
	pop esi
	ret
	ALIGN 16
}
}

// Address: 0x0015BB90
// Status: matching
__declspec(naked) void WriteWidePointsAdvanceY(float * dest, const float * source, UINT count, int stride,
		const float * table, float width) {
__asm {
	push esi
	push edi
	mov edi, dword ptr [esp + 0xc]
	mov esi, dword ptr [esp + 0x10]
	mov ecx, dword ptr [esp + 0x14]
	mov edx, dword ptr [esp + 0x18]
	mov eax, dword ptr [esp + 0x1c]
	movss xmm7, dword ptr [esp + 0x20]
	mulss xmm7, g_halfWriteWidePointsAdvanceY
	shufps xmm7, xmm7, 0xe1
	movaps xmm5, xmmword ptr [eax]
	movaps xmm6, xmmword ptr [eax + 0x10]
L15BBBF:
	movaps xmm0, xmmword ptr [esi]
	movaps xmm1, xmm0
	subps xmm0, xmm7
	addps xmm1, xmm7
	movlps qword ptr [edi], xmm0
	movhps qword ptr [edi + 8], xmm0
	movlps qword ptr [edi + 0x10], xmm5
	movlps qword ptr [edi + 0x18], xmm1
	movhps qword ptr [edi + 0x20], xmm1
	movhps qword ptr [edi + 0x28], xmm5
	addps xmm5, xmm6
	add esi, edx
	add edi, 0x30
	dec ecx
	je L15BC1B
	movaps xmm0, xmmword ptr [esi]
	movaps xmm1, xmm0
	subps xmm0, xmm7
	addps xmm1, xmm7
	movlps qword ptr [edi], xmm0
	movhps qword ptr [edi + 8], xmm0
	movlps qword ptr [edi + 0x10], xmm5
	movlps qword ptr [edi + 0x18], xmm1
	movhps qword ptr [edi + 0x20], xmm1
	movhps qword ptr [edi + 0x28], xmm5
	addps xmm5, xmm6
	add esi, edx
	add edi, 0x30
	dec ecx
	jne L15BBBF
L15BC1B:
	pop edi
	pop esi
	ret
	ALIGN 16
}
}

// Address: 0x0015BC20
// Status: matching
HRESULT __stdcall CWideLineBuffer::WriteVertices(const void * source, UINT rows, int stride) {
	BYTE * data = NULL;
	HRESULT res = this->buffer->LockVertices(&data, 0);
	if (res >= 0) {
		if (this->advanceTexCoords == 0) {
			if (this->widenVertically == 1) {
				WriteWidePointsY((float *)data, (const float *)source, rows, stride, this->texCoords, this->lineWidth);
			} else {
				WriteWidePointsX((float *)data, (const float *)source, rows, stride, this->texCoords, this->lineWidth);
			}
		} else {
			if (this->widenVertically == 1) {
				WriteWidePointsAdvanceY((float *)data, (const float *)source, rows, stride, this->texCoords,
						this->lineWidth);
			} else {
				WriteWidePointsAdvanceX((float *)data, (const float *)source, rows, stride, this->texCoords,
						this->lineWidth);
			}
		}
		this->buffer->UnlockVertices();
		res = 0;
	}
	return res;
}
