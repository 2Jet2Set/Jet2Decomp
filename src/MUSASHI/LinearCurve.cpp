/* JSRF Decompilation: MUSASHI/LinearCurve.cpp
The members of the curves (Curves.hpp), the count of vertical blanks and the time stamp counter.
*/

#include "Curves.hpp"
#include "CEventGroup.hpp"
#include "MMatrix.hpp" // D3DVECTOR4

#pragma intrinsic(_InterlockedIncrement, _InterlockedDecrement)

#include <xtl.h>

extern UINT g_vblankCount;

// Address: 0x0015F390
// Status: matching
HRESULT __stdcall CLinearCurve::Initialize(void * points, UINT stride, UINT count) {
	HRESULT hr = this->InitKeys(points, stride, count);
	if (hr >= 0) {
		g_linearCurveCount++;
	}
	return hr;
}

// Address: 0x0015F3C0
// Status: matching
void __stdcall CLinearCurve::DecrementCurveCount() {
	g_linearCurveCount--;
}

// Address: 0x0015F3D0
// Status: matching
// Takes the two keys of a segment, if there are that many.
__declspec(naked) void __fastcall SetCurrentSegment(CurveKeys * keys, int segment) {
__asm {
	mov eax, dword ptr [ecx+4]
	cmp eax, edx
	jle done
	push ebx
	mov eax, dword ptr [ecx+0xC]
	mov ebx, dword ptr [ecx+8]
	imul edx, eax
	add ebx, edx
	add eax, ebx
	mov dword ptr [ecx+0x10], ebx
	mov dword ptr [ecx+0x14], eax
	pop ebx
done:
	ret
}
}

// Address: 0x0015F3F0
// Status: matching
// out = key0 + (key1 - key0) * t, the keys themselves for 0 and 1
__declspec(naked) void __fastcall InterpolateLinear(CurveKeys * keys, D3DVECTOR4 * out, float t) {
__asm {
	mov eax, dword ptr [esp+4]
	cmp eax, 0
	je atstart
	cmp eax, 0x3f800000
	je atend
	movss xmm7, dword ptr [esp+4]
	mov eax, dword ptr [ecx+0x10]
	movaps xmm0, [eax]
	mov eax, dword ptr [ecx+0x14]
	movaps xmm1, [eax]
	shufps xmm7, xmm7, 0
	subps xmm1, xmm0
	mulps xmm1, xmm7
	addps xmm0, xmm1
	movaps [edx], xmm0
	ret 4
	ALIGN 16
atstart:
	mov eax, dword ptr [ecx+0x10]
	movaps xmm0, [eax]
	movaps [edx], xmm0
	ret 4
	ALIGN 16
atend:
	mov eax, dword ptr [ecx+0x14]
	movaps xmm0, [eax]
	movaps [edx], xmm0
	ret 4
	ALIGN 16
}
}

// Address: 0x0015F450
// Status: matching
// The table itself is made by Initialize.
void __stdcall CLinearCurve::ReplaceKeys(void * points, UINT stride, UINT count) {
	SetKeys(points, stride, count);
}

// Address: 0x0015F480
// Status: matching
UINT __stdcall CLinearCurve::GetSegment() {
	CurveKeys * keys = this->keys;
	return (UINT)(keys->key0 - keys->first) / keys->stride;
}

// Address: 0x0015F4A0
// Status: matching
void __stdcall CLinearCurve::SelectSegment(int segment) {
	SetCurrentSegment(this->keys, segment);
}

// Address: 0x0015F4C0
// Status: matching
void __stdcall CLinearCurve::InterpolateSegment(D3DVECTOR4 * out, float t) {
	InterpolateLinear(this->keys, out, t);
}

static inline void CopyKey(D3DVECTOR4 * out, const BYTE * key) {
	const D3DVECTOR * k = (const D3DVECTOR *)key;
	out->x = k->x;
	out->y = k->y;
	out->z = k->z;
}

// Address: 0x0015F4E0
// Status: matching
// The keys are copied by an inline function: written here, the case t == 0 gets other registers.
void __stdcall CLinearCurve::GetPoint(D3DVECTOR4 * out, float t) {
	if (t != 0.0f) {
		if (t != 1.0f) {
			float position = t * this->scale;
			int segment = tint(position);
			SetCurrentSegment(this->keys, segment);
			InterpolateLinear(this->keys, out, position - segment);
		} else {
			CopyKey(out, this->keys->first + this->keys->stride * this->keys->last);
		}
	} else {
		CopyKey(out, this->keys->first);
	}
}

// Address: 0x0015F580
// Status: matching
HRESULT __stdcall CLinearCurve::QueryInterface(REFIID riid, void * * ppvObject) {
	if (IsEqualIID(riid, IID_CLinearCurve) || IsEqualIID(riid, IID_IUnknown)) {
		*ppvObject = this;
		this->AddRef();
		return S_OK;
	}
	*ppvObject = NULL;
	return E_NOINTERFACE;
}

// Address: 0x0015F5E0
// Status: matching
// The segment starts at the second of its four keys.
UINT __stdcall CCubicCurveBase::GetSegment() {
	CurveKeys * keys = this->keys;
	return (UINT)(keys->key1 - keys->first) / keys->stride;
}

// Address: 0x0015F600
// Status: matching
__declspec(naked) void __fastcall CopyVector16(float * out, const float * src) {
__asm {
	movaps xmm0, [edx]
	movaps [ecx], xmm0
	ret
}
}

// Address: 0x0015F610
// Status: matching
__declspec(naked) void __fastcall CopyLastKey(float * out, CurveKeys * keys) {
__asm {
	mov eax, dword ptr [edx+4]
	imul eax, dword ptr [edx+0xC]
	mov edx, dword ptr [edx+8]
	add eax, edx
	movaps xmm0, [eax]
	movaps [ecx], xmm0
	ret
}
}

// Address: 0x0015F630
// Status: matching
// Takes the four keys around a segment; the first and the last segment have their end key twice.
__declspec(naked) void __fastcall SetCubicSegment(CurveKeys * keys, int segment) {
__asm {
	push ebx
	mov eax, dword ptr [ecx+4]
	test edx, edx
	je atstart
	dec eax
	cmp eax, edx
	je atend
	jl done
	mov eax, dword ptr [ecx+0xC]
	mov ebx, dword ptr [ecx+8]
	imul edx, eax
	add ebx, edx
	mov edx, ebx
	add edx, eax
	mov dword ptr [ecx+0x14], ebx
	mov dword ptr [ecx+0x18], edx
	sub ebx, eax
	add edx, eax
	mov dword ptr [ecx+0x10], ebx
	mov dword ptr [ecx+0x1C], edx
	pop ebx
	ret
atstart:
	mov eax, dword ptr [ecx+0xC]
	mov ebx, dword ptr [ecx+8]
	imul edx, eax
	add ebx, edx
	mov edx, ebx
	add edx, eax
	mov dword ptr [ecx+0x10], ebx
	mov dword ptr [ecx+0x14], ebx
	mov dword ptr [ecx+0x18], edx
	add edx, eax
	mov dword ptr [ecx+0x1C], edx
	pop ebx
	ret
	ALIGN 16
atend:
	mov eax, dword ptr [ecx+0xC]
	mov ebx, dword ptr [ecx+8]
	imul edx, eax
	add ebx, edx
	mov edx, ebx
	add edx, eax
	mov dword ptr [ecx+0x14], ebx
	mov dword ptr [ecx+0x18], edx
	mov dword ptr [ecx+0x1C], edx
	sub ebx, eax
	mov dword ptr [ecx+0x10], ebx
	pop ebx
	ret
	ALIGN 16
done:
	pop ebx
	ret
}
}

// Address: 0x0015F6B0
// Status: matching
// out = the sum of the four keys times their weights at 255 * t
__declspec(naked) void __fastcall InterpolateCubic(CurveKeys * keys, D3DVECTOR4 * out, float t) {
__asm {
	push ebx
	mov eax, 0xff
	cvtsi2ss xmm7, eax
	mulss xmm7, dword ptr [esp+8]
	cvttss2si eax, xmm7
	mov ebx, dword ptr [ecx]
	shl eax, 4
	movss xmm0, dword ptr [ebx+eax]
	movss xmm1, dword ptr [ebx+eax+4]
	movss xmm2, dword ptr [ebx+eax+8]
	movss xmm3, dword ptr [ebx+eax+0xC]
	shufps xmm0, xmm0, 0
	shufps xmm1, xmm1, 0
	shufps xmm2, xmm2, 0
	shufps xmm3, xmm3, 0
	mov eax, dword ptr [ecx+0x10]
	mov ebx, dword ptr [ecx+0x14]
	movaps xmm4, [eax]
	movaps xmm5, [ebx]
	mov eax, dword ptr [ecx+0x18]
	mov ebx, dword ptr [ecx+0x1C]
	movaps xmm6, [eax]
	movaps xmm7, [ebx]
	prefetchnta [edx]
	mulps xmm4, xmm0
	mulps xmm5, xmm1
	mulps xmm6, xmm2
	mulps xmm7, xmm3
	addps xmm4, xmm5
	addps xmm6, xmm7
	addps xmm4, xmm6
	movaps [edx], xmm4
	pop ebx
	ret 4
	ALIGN 16
}
}

// Address: 0x0015F730
// Status: matching
void __stdcall CCubicCurveBase::SelectSegment(int segment) {
	SetCubicSegment(this->keys, segment);
}

// Address: 0x0015F750
// Status: matching
void __stdcall CCubicCurveBase::InterpolateSegment(D3DVECTOR4 * out, float t) {
	InterpolateCubic(this->keys, out, t);
}

// Address: 0x0015F770
// Status: matching
// An original defect: for 0 it copies the head of the table of keys, not the first key.
void __stdcall CCubicCurve::GetPoint(D3DVECTOR4 * out, float t) {
	if (t != 0.0f) {
		if (t != 1.0f) {
			float position = t * this->scale;
			int segment = tint(position);
			SetCubicSegment(this->keys, segment);
			InterpolateCubic(this->keys, out, position - segment);
		} else {
			CopyLastKey((float *)out, this->keys);
		}
	} else {
		CopyVector16((float *)out, (const float *)this->keys);
	}
}

// Address: 0x0015F800
// Status: matching
HRESULT __stdcall CCubicCurve::QueryInterface(REFIID riid, void * * ppvObject) {
	if (IsEqualIID(riid, IID_CCubicCurve) || IsEqualIID(riid, IID_IUnknown)) {
		*ppvObject = this;
		this->AddRef();
		return S_OK;
	}
	*ppvObject = NULL;
	return E_NOINTERFACE;
}

// Address: 0x0015F860
// Status: matching
// The first curve makes the weights: 256 sets for the cubic through the points at -1, 0, 1 and 2, for i / 256. The bits of
// 1 + i / 256 are put together from the integer.
HRESULT __stdcall CCubicCurve::Initialize(void * points, UINT stride, UINT count) {
	HRESULT hr = this->InitKeys(points, stride, count);
	if (hr < 0) {
		return hr;
	}
	if (g_cubicCurveCount == 0) {
		float (*weights)[4] = (float (*)[4])VirtualAlloc(NULL, 256 * sizeof(*weights), MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
		if (weights != NULL) {
			memset(weights, 0, 256 * sizeof(*weights));
		}
		g_cubicWeights = (float *)weights;
		if (weights != NULL) {
			float (*w)[4] = weights;
			for (UINT i = 0; i < 256; w++, i++) {
				*(DWORD *)&g_weightScratch = (i | 0x7F00) << 15;
				g_weightScratch = g_weightScratch - 1.0f;
				float a = g_weightScratch - 1.0f;
				float b = g_weightScratch - 2.0f;
				float c = g_weightScratch + 1.0f;
				float w0 = -(g_weightScratch * b * a);
				(*w)[0] = w0 * 0.16666667f;
				(*w)[1] = c * b * a * 0.5f;
				float w2 = -(g_weightScratch * c * b);
				(*w)[2] = w2 * 0.5f;
				(*w)[3] = g_weightScratch * c * a * 0.16666667f;
			}
		} else {
			return E_OUTOFMEMORY;
		}
	}
	this->keys->weights = g_cubicWeights;
	g_cubicCurveCount++;
	return S_OK;
}

// Address: 0x0015F9A0
// Status: matching
void __stdcall CCubicCurve::ReleaseWeights() {
	if (--g_cubicCurveCount == 0 && g_cubicWeights != NULL) {
		VirtualFree(g_cubicWeights, 0, MEM_RELEASE);
		g_cubicWeights = NULL;
	}
}

// Address: 0x0015F9D0
// Status: matching
void __stdcall IncrementVblankCount() {
	g_vblankCount++;
}

// Address: 0x0015F9E0
// Status: matching
// NULL counts the blanks, -1 takes the callback away.
void __stdcall setVBlankCallback(D3DVBLANKCALLBACK callback) {
	if (callback == NULL) {
		callback = (D3DVBLANKCALLBACK)IncrementVblankCount;
	} else if (callback == (D3DVBLANKCALLBACK)-1) {
		callback = NULL;
	}
	D3DDevice_SetVerticalBlankCallback(callback);
}

// Address: 0x0015FA10
// Status: matching
UINT __cdecl getVblankCount() {
	return g_vblankCount;
}

// Address: 0x0015FA20
// Status: matching
// Assembly: the fill behind its ret is the assembler's (a jmp over a lea).
__declspec(naked) ULONGLONG __cdecl rdtsc() {
__asm {
	rdtsc
	ret
	ALIGN 16
}
}

// Address: 0x001E1804
const IID IID_CCubicCurve = { 0xc0399bc9, 0x594e, 0x4d5d, { 0xa8, 0x31, 0xf8, 0x9f, 0x9d, 0xee, 0x3a, 0x95 } };

// Address: 0x001E1814
const IID IID_CLinearCurve = { 0x7a333cdb, 0x8a29, 0x4b21, { 0xa3, 0x7f, 0x75, 0x3, 0x10, 0x83, 0x88, 0x3 } };

// Address: 0x00265154
int g_linearCurveCount = 0;

// Address: 0x00265158
int g_unusedInts[4] = {0};

// Address: 0x00265168
int g_cubicCurveCount = 0;

// Address: 0x0026516C
float * g_cubicWeights = 0;

// Address: 0x00265170
float g_weightScratch = 0.0f;

// Address: 0x00265174
UINT g_vblankCount = 0;
