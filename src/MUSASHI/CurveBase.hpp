/* JSRF Decompilation: MUSASHI/CurveBase.hpp
The interface of the curve objects (Curves.hpp) that MakeLinearCurve and MakeCubicCurve hand out: a table of keys,
segments of it and points on it. Both curve classes have its slots in this order. */

#ifndef CURVEBASE_HPP
#define CURVEBASE_HPP

#include <xtl.h>

struct D3DVECTOR4; // MMatrix.hpp

// The table of keys
struct CurveKeys {
	float *  weights;    // 0x00 cubic curves only: 256 sets of four weights
	int      last;       // 0x04 the index of the last key
	BYTE *   first;      // 0x08 the first key
	UINT     stride;     // 0x0C from one key to the next
	BYTE *   key0;       // 0x10 the keys of the current segment: the two ends of a linear curve's, the four
	BYTE *   key1;       // 0x14 around a cubic one's
	BYTE *   key2;       // 0x18
	BYTE *   key3;       // 0x1C
};

// What the curves share. InitKeys puts the table into keyBuffer, at a multiple of 32 bytes.
struct CurveBase {
	BYTE       keyBuffer[sizeof(CurveKeys) + 32];
	CurveKeys * keys;      // 0x44
	float      scale;     // 0x48 a parameter from 0 to 1 times this is a position in segments
	LONG       refCnt;    // 0x4C

	CurveBase() : keys(NULL), scale(0), refCnt(0) { }

	HRESULT __stdcall InitKeys(void * points, UINT stride, UINT count);

	void SetKeys(void * points, UINT stride, UINT count) {
		this->keys->first = (BYTE *)points;
		this->keys->stride = stride;
		this->keys->last = count - 1;
	}
};

struct __declspec(novtable) ICurve {
	virtual HRESULT __stdcall QueryInterface(REFIID riid, void * * ppvObject) = 0;
	virtual ULONG   __stdcall AddRef() = 0;
	virtual ULONG   __stdcall Release() = 0;
	virtual HRESULT __stdcall Initialize(void * points, UINT stride, UINT count) = 0;
	virtual UINT    __stdcall GetSegment() = 0;
	virtual void    __stdcall SelectSegment(int segment) = 0;
	virtual void    __stdcall ReplaceKeys(void * points, UINT stride, UINT count) = 0;
	virtual void    __stdcall InterpolateSegment(D3DVECTOR4 * out, float t) = 0;                     // t from 0 to 1 along the segment
	virtual void    __stdcall GetPoint(D3DVECTOR4 * out, float t) = 0;                 // t from 0 to 1 along the curve

	ICurve() { }
};

// Make a curve through the keys.
HRESULT __stdcall MakeLinearCurve(void * points, UINT stride, UINT count, ICurve * * out);
HRESULT __stdcall MakeCubicCurve(void * points, UINT stride, UINT count, ICurve * * out);

#endif
