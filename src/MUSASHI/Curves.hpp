/* JSRF Decompilation: MUSASHI/Curves.hpp
The curves through a table of keys: the linear one, and the cubic one through four keys, whose weights come from a table
that all cubic curves share. The routines on the table of keys are assembly.
*/

#ifndef CURVES_HPP
#define CURVES_HPP

#include "Controller.hpp"
#include <xtl.h>

#include "CurveBase.hpp"

extern int   g_linearCurveCount;


struct CLinearCurve : ICurve, CurveBase {
	virtual HRESULT __stdcall QueryInterface(REFIID riid, void * * ppvObject);
	virtual ULONG   __stdcall AddRef() { return ++refCnt; }
	virtual ULONG   __stdcall Release();
	virtual HRESULT __stdcall Initialize(void * points, UINT stride, UINT count);
	virtual UINT    __stdcall GetSegment();
	virtual void    __stdcall SelectSegment(int segment);
	virtual void    __stdcall ReplaceKeys(void * points, UINT stride, UINT count);
	virtual void    __stdcall InterpolateSegment(D3DVECTOR4 * out, float t);
	virtual void    __stdcall GetPoint(D3DVECTOR4 * out, float t);

	CLinearCurve();
	void __stdcall DecrementCurveCount();
};

// The base of the cubic curve; it can't be used by itself.

struct CCubicCurveBase : ICurve, CurveBase {
	virtual HRESULT __stdcall QueryInterface(REFIID riid, void * * ppvObject) { return E_UNEXPECTED; }
	virtual ULONG   __stdcall AddRef() { return ++refCnt; }
	virtual ULONG   __stdcall Release() { return 0; }
	virtual HRESULT __stdcall Initialize(void * points, UINT stride, UINT count) { return 0; }
	virtual UINT    __stdcall GetSegment();
	virtual void    __stdcall SelectSegment(int segment);
	virtual void    __stdcall ReplaceKeys(void * points, UINT stride, UINT count) { SetKeys(points, stride, count); }
	virtual void    __stdcall InterpolateSegment(D3DVECTOR4 * out, float t);
	virtual void    __stdcall GetPoint(D3DVECTOR4 * out, float t) { }

	CCubicCurveBase();
};

struct CCubicCurve : CCubicCurveBase {
	virtual HRESULT __stdcall QueryInterface(REFIID riid, void * * ppvObject);
	virtual ULONG   __stdcall Release();
	virtual HRESULT __stdcall Initialize(void * points, UINT stride, UINT count);
	virtual void    __stdcall GetPoint(D3DVECTOR4 * out, float t);

	CCubicCurve();
	void    __stdcall ReleaseWeights();
};

// The assembly on the table of keys
void __fastcall SetCurrentSegment(CurveKeys * keys, int segment);
void __fastcall InterpolateLinear(CurveKeys * keys, D3DVECTOR4 * out, float t);
void __fastcall CopyVector16(float * out, CurveKeys * keys);
void __fastcall CopyLastKey(float * out, CurveKeys * keys);
void __fastcall SetCubicSegment(CurveKeys * keys, int segment);
void __fastcall InterpolateCubic(CurveKeys * keys, D3DVECTOR4 * out, float t);

int __cdecl tint(float x);

extern int   g_cubicCurveCount;     // the last one frees the weights
extern float * g_cubicWeights;
extern float g_weightScratch;     // for the calculation of the weights
extern const IID IID_CLinearCurve;
extern const IID IID_CCubicCurve;

void __stdcall setVBlankCallback(D3DVBLANKCALLBACK callback);

#endif
