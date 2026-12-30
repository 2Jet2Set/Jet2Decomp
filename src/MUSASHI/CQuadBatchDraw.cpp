/* JSRF Decompilation: MUSASHI/CQuadBatchDraw.cpp
How a CQuadBatch writes and draws its quads. The vertices are built in assembly.
*/
#include "DrawObjects.hpp"

// Address: 0x0015A3A0
// Status: matching
// Writes count quads from their four corners: x, y, colour and the rest of each corner, with depth and rhw put in between
__declspec(naked) void __fastcall BuildQuads(float * dest, const float * source, float depth, float rhw, int count,
		float depthStep) {
__asm {
	mov eax, dword ptr [esp + 0xc]
	movss xmm7, dword ptr [esp + 0x10]
	shufps xmm7, xmm7, 0x45
	movss xmm0, dword ptr [esp + 4]
	movss xmm1, dword ptr [esp + 8]
	unpcklps xmm0, xmm1
	shufps xmm0, xmm0, 0x4e
L15a3c1:
	prefetchnta byte ptr [ecx]
	prefetchnta byte ptr [ecx + 0x20]
	prefetchnta byte ptr [ecx + 0x40]
	prefetchnta byte ptr [ecx + 0x60]
	movlps xmm0, qword ptr [edx]
	movlps xmm1, qword ptr [edx + 8]
	movhps xmm1, qword ptr [edx + 0x10]
	movaps [ecx], xmm0
	movaps [ecx + 0x10], xmm1
	movlps xmm0, qword ptr [edx + 0x18]
	movlps xmm1, qword ptr [edx + 0x20]
	movhps xmm1, qword ptr [edx + 0x28]
	movaps [ecx + 0x20], xmm0
	movaps [ecx + 0x30], xmm1
	movlps xmm0, qword ptr [edx + 0x30]
	movlps xmm1, qword ptr [edx + 0x38]
	movhps xmm1, qword ptr [edx + 0x40]
	movaps [ecx + 0x40], xmm0
	movaps [ecx + 0x50], xmm1
	movlps xmm0, qword ptr [edx + 0x48]
	movlps xmm1, qword ptr [edx + 0x50]
	movhps xmm1, qword ptr [edx + 0x58]
	movaps [ecx + 0x60], xmm0
	movaps [ecx + 0x70], xmm1
	addps xmm0, xmm7
	add edx, 0x60
	add ecx, 0x80
	dec eax
	jne L15a3c1
	ret 0x10
}
}

// Address: 0x0015A430
// Status: matching
// Writes count quads from two corners each, the first and the last
__declspec(naked) void __fastcall BuildCornerQuads(float * dest, const float * source, float depth, float rhw, int count,
		float depthStep) {
__asm {
	mov eax, dword ptr [esp + 0xc]
	movss xmm7, dword ptr [esp + 0x10]
	shufps xmm7, xmm7, 0x45
	movss xmm0, dword ptr [esp + 4]
	movss xmm1, dword ptr [esp + 8]
	unpcklps xmm0, xmm1
	shufps xmm0, xmm0, 0x4e
L15a451:
	prefetchnta byte ptr [ecx]
	prefetchnta byte ptr [ecx + 0x20]
	prefetchnta byte ptr [ecx + 0x40]
	movlps xmm0, qword ptr [edx]
	movlps xmm1, qword ptr [edx + 8]
	movhps xmm1, qword ptr [edx + 0x10]
	movaps [ecx], xmm0
	movaps [ecx + 0x10], xmm1
	movaps xmm2, xmm0
	movlps xmm2, qword ptr [edx + 0x18]
	movlps xmm3, qword ptr [edx + 0x20]
	movhps xmm3, qword ptr [edx + 0x28]
	movaps [ecx + 0x60], xmm2
	movaps [ecx + 0x70], xmm3
	movaps xmm4, xmm0
	movaps xmm5, xmm1
	movaps xmm6, xmm3
	shufps xmm4, xmm2, 0x44
	shufps xmm1, xmm3, 0xee
	shufps xmm4, xmm4, 0x6c
	shufps xmm1, xmm3, 0x6c
	movhps qword ptr [ecx + 0x20], xmm4
	movhps qword ptr [ecx + 0x28], xmm0
	movlps qword ptr [ecx + 0x30], xmm5
	movhps qword ptr [ecx + 0x38], xmm1
	movlps qword ptr [ecx + 0x40], xmm4
	movhps qword ptr [ecx + 0x48], xmm0
	movlps qword ptr [ecx + 0x50], xmm6
	movlps qword ptr [ecx + 0x58], xmm1
	addps xmm0, xmm7
	add edx, 0x30
	add ecx, 0x80
	dec eax
	jne L15a451
	ret 0x10
}
}

// Address: 0x0015A4D0
// Status: matching
// Writes count quads from three corners each; the third is there twice.
__declspec(naked) void __fastcall BuildTriangleQuads(float * dest, const float * source, float depth, float rhw, int count,
		float depthStep) {
__asm {
	mov eax, dword ptr [esp + 0xc]
	movss xmm7, dword ptr [esp + 0x10]
	shufps xmm7, xmm7, 0x45
	movss xmm0, dword ptr [esp + 4]
	movss xmm1, dword ptr [esp + 8]
	unpcklps xmm0, xmm1
	shufps xmm0, xmm0, 0x4e
L15a4f1:
	prefetchnta byte ptr [ecx]
	prefetchnta byte ptr [ecx + 0x20]
	prefetchnta byte ptr [ecx + 0x40]
	prefetchnta byte ptr [ecx + 0x60]
	movlps xmm0, qword ptr [edx]
	movlps xmm1, qword ptr [edx + 8]
	movhps xmm1, qword ptr [edx + 0x10]
	movaps [ecx], xmm0
	movaps [ecx + 0x10], xmm1
	movlps xmm0, qword ptr [edx + 0x18]
	movlps xmm1, qword ptr [edx + 0x20]
	movhps xmm1, qword ptr [edx + 0x28]
	movaps [ecx + 0x20], xmm0
	movaps [ecx + 0x30], xmm1
	movlps xmm0, qword ptr [edx + 0x30]
	movlps xmm1, qword ptr [edx + 0x38]
	movhps xmm1, qword ptr [edx + 0x40]
	movaps [ecx + 0x40], xmm0
	movaps [ecx + 0x50], xmm1
	movaps [ecx + 0x60], xmm0
	movaps [ecx + 0x70], xmm1
	addps xmm0, xmm7
	add edx, 0x48
	add ecx, 0x80
	dec eax
	jne L15a4f1
	ret 0x10
	ALIGN 16
}
}

// Address: 0x0015A560
// Status: matching
// Writes quads from the start of the buffer; mode is an eQUADSOURCE. The explicit else keeps the first
// return as the one that failed locks go to.
HRESULT __stdcall CQuadBatch::AppendQuads(const void * source, UINT count, UINT mode) {
	BYTE * data;
	if (mode == eQUADSOURCE_FOURCORNERS) {
		data = NULL;
		if (this->buffer->LockVertices(&data, 0) >= 0) {
			BuildQuads((float *)data, (const float *)source, this->firstDepth, this->rhw, count, this->depthStep);
			this->buffer->UnlockVertices();
		}
		return 0;
	} else if (mode == eQUADSOURCE_TWOCORNERS) {
		data = NULL;
		if (this->buffer->LockVertices(&data, 0) >= 0) {
			BuildCornerQuads((float *)data, (const float *)source, this->firstDepth, this->rhw, count, this->depthStep);
			this->buffer->UnlockVertices();
		}
		return 0;
	} else if (mode == eQUADSOURCE_THREECORNERS) {
		data = NULL;
		if (this->buffer->LockVertices(&data, 0) >= 0) {
			BuildTriangleQuads((float *)data, (const float *)source, this->firstDepth, this->rhw, count, this->depthStep);
			this->buffer->UnlockVertices();
		}
		return 0;
	} else {
		return E_INVALIDARG;
	}
}

// Address: 0x0015A660
// Status: matching
// -1 draws all.
void __stdcall CQuadBatch::DrawQuads(int quads) {
	if (quads == -1) {
		quads = this->quads;
	}
	this->buffer->SetStreamSource(0);
	this->buffer->SelectVertexShader();
	this->buffer->DrawIndexedTriangleList(quads * 2, 0);
}

// Address: 0x0015A6A0
// Status: matching
__declspec(naked) void __fastcall BuildQuad(float * dest, const float * source, float depth, float rhw) {
__asm {
	movss xmm0, dword ptr [esp + 4]
	movss xmm1, dword ptr [esp + 8]
	unpcklps xmm0, xmm1
	shufps xmm0, xmm0, 0x4e
	prefetchnta byte ptr [ecx]
	prefetchnta byte ptr [ecx + 0x20]
	prefetchnta byte ptr [ecx + 0x40]
	prefetchnta byte ptr [ecx + 0x60]
	movlps xmm0, qword ptr [edx]
	movlps xmm1, qword ptr [edx + 8]
	movhps xmm1, qword ptr [edx + 0x10]
	movaps [ecx], xmm0
	movaps [ecx + 0x10], xmm1
	movlps xmm0, qword ptr [edx + 0x18]
	movlps xmm1, qword ptr [edx + 0x20]
	movhps xmm1, qword ptr [edx + 0x28]
	movaps [ecx + 0x20], xmm0
	movaps [ecx + 0x30], xmm1
	movlps xmm0, qword ptr [edx + 0x30]
	movlps xmm1, qword ptr [edx + 0x38]
	movhps xmm1, qword ptr [edx + 0x40]
	movaps [ecx + 0x40], xmm0
	movaps [ecx + 0x50], xmm1
	movlps xmm0, qword ptr [edx + 0x48]
	movlps xmm1, qword ptr [edx + 0x50]
	movhps xmm1, qword ptr [edx + 0x58]
	movaps [ecx + 0x60], xmm0
	movaps [ecx + 0x70], xmm1
	ret 8
	ALIGN 16
}
}

// Address: 0x0015A720
// Status: matching
__declspec(naked) void __fastcall BuildCornerQuad(float * dest, const float * source, float depth, float rhw) {
__asm {
	movss xmm0, dword ptr [esp + 4]
	movss xmm1, dword ptr [esp + 8]
	unpcklps xmm0, xmm1
	shufps xmm0, xmm0, 0x4e
	prefetchnta byte ptr [ecx]
	prefetchnta byte ptr [ecx + 0x20]
	prefetchnta byte ptr [ecx + 0x40]
	movlps xmm0, qword ptr [edx]
	movlps xmm1, qword ptr [edx + 8]
	movhps xmm1, qword ptr [edx + 0x10]
	movaps [ecx], xmm0
	movaps [ecx + 0x10], xmm1
	movaps xmm2, xmm0
	movlps xmm2, qword ptr [edx + 0x18]
	movlps xmm3, qword ptr [edx + 0x20]
	movhps xmm3, qword ptr [edx + 0x28]
	movaps [ecx + 0x60], xmm2
	movaps [ecx + 0x70], xmm3
	movaps xmm4, xmm0
	movaps xmm5, xmm1
	movaps xmm6, xmm3
	shufps xmm0, xmm2, 0x44
	shufps xmm1, xmm3, 0xee
	shufps xmm0, xmm0, 0x6c
	shufps xmm1, xmm3, 0x6c
	movhps qword ptr [ecx + 0x20], xmm0
	movhps qword ptr [ecx + 0x28], xmm4
	movlps qword ptr [ecx + 0x30], xmm5
	movhps qword ptr [ecx + 0x38], xmm1
	movlps qword ptr [ecx + 0x40], xmm0
	movhps qword ptr [ecx + 0x48], xmm4
	movlps qword ptr [ecx + 0x50], xmm6
	movlps qword ptr [ecx + 0x58], xmm1
	ret 8
	ALIGN 16
}
}

// Address: 0x0015A7B0
// Status: matching
// The three corners without the fourth vertex
__declspec(naked) void __fastcall BuildTriangle(float * dest, const float * source, float depth, float rhw) {
__asm {
	movss xmm0, dword ptr [esp + 4]
	movss xmm1, dword ptr [esp + 8]
	unpcklps xmm0, xmm1
	shufps xmm0, xmm0, 0x4e
	prefetchnta byte ptr [ecx]
	prefetchnta byte ptr [ecx + 0x20]
	prefetchnta byte ptr [ecx + 0x40]
	movlps xmm0, qword ptr [edx]
	movlps xmm1, qword ptr [edx + 8]
	movhps xmm1, qword ptr [edx + 0x10]
	movaps [ecx], xmm0
	movaps [ecx + 0x10], xmm1
	movlps xmm0, qword ptr [edx + 0x18]
	movlps xmm1, qword ptr [edx + 0x20]
	movhps xmm1, qword ptr [edx + 0x28]
	movaps [ecx + 0x20], xmm0
	movaps [ecx + 0x30], xmm1
	movlps xmm0, qword ptr [edx + 0x30]
	movlps xmm1, qword ptr [edx + 0x38]
	movhps xmm1, qword ptr [edx + 0x40]
	movaps [ecx + 0x40], xmm0
	movaps [ecx + 0x50], xmm1
	ret 8
	ALIGN 16
}
}

// Address: 0x0015A810
// Status: matching
__declspec(naked) void __fastcall BuildTriangleQuad(float * dest, const float * source, float depth, float rhw) {
__asm {
	movss xmm0, dword ptr [esp + 4]
	movss xmm1, dword ptr [esp + 8]
	unpcklps xmm0, xmm1
	shufps xmm0, xmm0, 0x4e
	prefetchnta byte ptr [ecx]
	prefetchnta byte ptr [ecx + 0x20]
	prefetchnta byte ptr [ecx + 0x40]
	prefetchnta byte ptr [ecx + 0x60]
	movlps xmm0, qword ptr [edx]
	movlps xmm1, qword ptr [edx + 8]
	movhps xmm1, qword ptr [edx + 0x10]
	movaps [ecx], xmm0
	movaps [ecx + 0x10], xmm1
	movlps xmm0, qword ptr [edx + 0x18]
	movlps xmm1, qword ptr [edx + 0x20]
	movhps xmm1, qword ptr [edx + 0x28]
	movaps [ecx + 0x20], xmm0
	movaps [ecx + 0x30], xmm1
	movlps xmm0, qword ptr [edx + 0x30]
	movlps xmm1, qword ptr [edx + 0x38]
	movhps xmm1, qword ptr [edx + 0x40]
	movaps [ecx + 0x40], xmm0
	movaps [ecx + 0x50], xmm1
	movaps [ecx + 0x60], xmm0
	movaps [ecx + 0x70], xmm1
	ret 8
	ALIGN 16
}
}

static inline HRESULT nextQuad(CQuadBatch * self) {
	self->depth += self->depthStep;
	self->cursor += 0x80;
	self->written++;
	self->rhw -= self->depthStep;
	return 0;
}

// Address: 0x0015A880
// Status: matching
// Writes the next quad of a batch; mode as in AppendQuads. Each mode returns through nextQuad: one ending for all three
// would come behind the last.
HRESULT __stdcall CQuadBatch::WriteQuad(const void * source, UINT mode) {
	if (mode == eQUADSOURCE_FOURCORNERS) {
		BuildQuad((float *)this->cursor, (const float *)source, this->depth, this->rhw);
		return nextQuad(this);
	} else if (mode == eQUADSOURCE_TWOCORNERS) {
		BuildCornerQuad((float *)this->cursor, (const float *)source, this->depth, this->rhw);
		return nextQuad(this);
	} else if (mode == eQUADSOURCE_THREECORNERS) {
		BuildTriangleQuad((float *)this->cursor, (const float *)source, this->depth, this->rhw);
		return nextQuad(this);
	} else {
		return E_INVALIDARG;
	}
}

// Address: 0x0015A910
// Status: matching
// Starts a batch from its first depth. An original defect: rhw goes on from the batch before.
HRESULT __stdcall CQuadBatch::BeginBatch() {
	this->depth = this->firstDepth;
	this->written = 0;
	return this->buffer->LockVertices(&this->cursor, 0);
}

// Address: 0x0015A940
// Status: matching
// The result is the number of quads written.
UINT __stdcall CQuadBatch::EndBatch() {
	this->buffer->UnlockVertices();
	return this->written;
}

// Address: 0x0015A960
// Status: matching
// Draws a single quad; mode as in AppendQuads.
void __stdcall CQuadBatch::DrawQuad(const void * source, UINT mode) {
	BYTE * data = NULL;
	switch (mode) {
	case eQUADSOURCE_FOURCORNERS:
		if (this->buffer->LockVertices(&data, 0) >= 0) {
			BuildQuad((float *)data, (const float *)source, this->depth, this->rhw);
			this->buffer->UnlockVertices();
			this->buffer->SetStreamSource(0);
			this->buffer->SelectVertexShader();
			this->buffer->DrawTriangleStrip(2);
		}
		break;
	case eQUADSOURCE_TWOCORNERS:
		if (this->buffer->LockVertices(&data, 0) >= 0) {
			BuildCornerQuad((float *)data, (const float *)source, this->depth, this->rhw);
			this->buffer->UnlockVertices();
			this->buffer->SetStreamSource(0);
			this->buffer->SelectVertexShader();
			this->buffer->DrawTriangleStrip(2);
		}
		break;
	case eQUADSOURCE_THREECORNERS:
		if (this->buffer->LockVertices(&data, 0) >= 0) {
			BuildTriangle((float *)data, (const float *)source, this->depth, this->rhw);
			this->buffer->UnlockVertices();
			this->buffer->SetStreamSource(0);
			this->buffer->SelectVertexShader();
			this->buffer->DrawTriangleStrip(1);
		}
		break;
	}
}
