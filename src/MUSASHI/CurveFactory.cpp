// CompileFlags: /Ogityb1 /GF /Gy
/* JSRF Decompilation: MUSASHI/CurveFactory.cpp
Makes the curves and lets go of them.

Built without /GX: with it each `new` here is guarded against a constructor that throws, as the constructors are in another
object.
*/

#include "fold_CurveFactory.h"
#include "Curves.hpp"

// Address: 0x0015F1F0
// Status: matching
HRESULT __stdcall MakeLinearCurve(void * points, UINT stride, UINT count, ICurve * * out) {
	CLinearCurve * curve = new CLinearCurve;
	if (curve != NULL) {
		HRESULT hr = curve->QueryInterface(IID_CLinearCurve, (void * *)out);
		if (hr >= 0) {
			hr = curve->Initialize(points, stride, count);
			if (hr >= 0) {
				return S_OK;
			}
		}
		delete curve;
		*out = NULL;
		return hr;
	}
	*out = NULL;
	return E_OUTOFMEMORY;
}

// Address: 0x0015F280
// Status: matching
CCubicCurve::CCubicCurve() {
}

// Address: 0x0015F2A0
// Status: matching
ULONG __stdcall CLinearCurve::Release() {
	ULONG count = this->refCnt - 1;
	this->refCnt = count;
	if (count == 0) {
		this->DecrementCurveCount();
		delete this;
		count = 0;
	}
	return count;
}

// Address: 0x0015F2D0
// Status: matching
HRESULT __stdcall MakeCubicCurve(void * points, UINT stride, UINT count, ICurve * * out) {
	CCubicCurve * curve = new CCubicCurve;
	if (curve != NULL) {
		HRESULT hr = curve->QueryInterface(IID_CCubicCurve, (void * *)out);
		if (hr >= 0) {
			hr = curve->Initialize(points, stride, count);
			if (hr >= 0) {
				return S_OK;
			}
		}
		delete curve;
		*out = NULL;
		return hr;
	}
	*out = NULL;
	return E_OUTOFMEMORY;
}

// Address: 0x0015F360
// Status: matching
ULONG __stdcall CCubicCurve::Release() {
	ULONG count = this->refCnt - 1;
	this->refCnt = count;
	if (count == 0) {
		this->ReleaseWeights();
		delete this;
		count = 0;
	}
	return count;
}
