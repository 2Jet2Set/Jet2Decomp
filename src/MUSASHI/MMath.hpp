/* JSRF Decompilation: MUSASHI/MMath.hpp
The mathematics library: vectors, random numbers and the table of sines and cosines.
*/

#ifndef MMATH_HPP
#define MMATH_HPP

#include <xtl.h>
#include "MMatrix.hpp"

// What the library hands to another copy of itself (MMath_ExportLibrary, MMath_ImportLibrary)
struct SMMathExport {
	SMVersion     version;
	MGLSINCOS *   m_lpSinCosTable;
	unsigned int  m_reserved;             // no code reads it
};

// [.rdata] Address: 0x001E0EA0, 0x001E0EA4, 0x001E0EA8
// 65536 / (2 pi): from radians to angles of 16 bits; ASin, ACos and ATan have one each
extern const float g_radToU16Angle1;
extern const float g_radToU16Angle2;
extern const float g_radToU16Angle3;
// Address: 0x001E0EBC, 0x001E0EC0
extern const float epsilon_neg;
extern const float epsilon_pos;

// [.data] Address: 0x0022E58C
extern unsigned int g_dwRandom;

// [.bss]
// Address: 0x00264BA4
extern MGLSINCOS * s_lpSinCosTable;
// Address: 0x00264BA8
extern SMMathExport g_MMathExport;
// Address: 0x00264BB4
// The functions that return a float store it here and load it onto the x87 stack.
extern float g_floatResults[8];

void           __cdecl SeedRandom(unsigned int seed);
unsigned int   __cdecl Random();
float          __cdecl FRandom();
void        __fastcall vSum(D3DVECTOR * out, D3DVECTOR * u, D3DVECTOR * v);
void        __fastcall vAdd(D3DVECTOR * u, D3DVECTOR * v);
void        __fastcall vProd(D3DVECTOR * out, D3DVECTOR * v, float a);
void        __fastcall vVecProd(D3DVECTOR * out, D3DVECTOR * u, D3DVECTOR * v);
void        __fastcall vNormalized(D3DVECTOR * out, D3DVECTOR * v);
float       __fastcall vNormalizedEx(D3DVECTOR * out, D3DVECTOR * v);
void        __fastcall vDiff(D3DVECTOR * out, D3DVECTOR * u, D3DVECTOR * v);
void        __fastcall vSub(D3DVECTOR * u, D3DVECTOR * v);
float       __fastcall vDist(D3DVECTOR * u, D3DVECTOR * v);
float       __fastcall vDistSquared(D3DVECTOR * u, D3DVECTOR * v);
float       __fastcall DistanceXZ(D3DVECTOR * u, D3DVECTOR * v);
void        __fastcall vMultNorm(D3DVECTOR * out, D3DVECTOR * v, float a);
float       __fastcall Sin(int x);
float       __fastcall Cos(int x);
float       __fastcall Tan(int x);
int            __cdecl rint(float x);
int            __cdecl tint(float x);
float       __fastcall vNorm(D3DVECTOR * v);
float       __fastcall vNormSquared(D3DVECTOR * v);
void        __fastcall vAddProd(D3DVECTOR * u, D3DVECTOR * v, float a);
int            __cdecl ASin(float x);
int            __cdecl ACos(float x);
int            __cdecl ATan(float x, float y);
float          __cdecl FAbs(float x);
float       __fastcall vDot(D3DVECTOR * u, D3DVECTOR * v);
float          __cdecl FSqrt(float x);
#undef max   // windef.h's macro; the library has a function of that name
int         __fastcall max(int x, int y);
float          __cdecl fmax(float x, float y);
float          __cdecl fmin(float x, float y);
float          __cdecl Lerp(float x, float y, float z);
void        __fastcall vLerp(D3DVECTOR * out, D3DVECTOR * u, D3DVECTOR * v, float a);
// Turns v by angle (0x4000 is a quarter turn) about the y axis into out
void        __fastcall RotateVectorY(D3DVECTOR * out, D3DVECTOR * v, int angle);
int            __cdecl InitializeSinCos();
int            __cdecl MMath_Initialize();
void           __cdecl UninitializeSinCos();
SMVersion *    __stdcall MMath_ExportLibrary();
unsigned int   __stdcall MMath_ImportLibrary(SMMathExport * lib);
int         __fastcall clamp(int x, int min, int max);
float       __cdecl  FSat(float x, float min, float max);
void        __fastcall vNegate(D3DVECTOR * out, D3DVECTOR * v);

// Copies a vector as three words, never through the x87 stack
#define vCopy(out, v) \
	(((DWORD *)(out))[0] = ((DWORD *)(v))[0], \
	 ((DWORD *)(out))[1] = ((DWORD *)(v))[1], \
	 ((DWORD *)(out))[2] = ((DWORD *)(v))[2])

// Clears a vector the same way
#define vZero(v) \
	(((DWORD *)(v))[0] = 0, \
	 ((DWORD *)(v))[1] = 0, \
	 ((DWORD *)(v))[2] = 0)

// Copies four floats (a colour, a row of a matrix) the same way
#define v4Copy(out, v) \
	(((DWORD *)(out))[0] = ((DWORD *)(v))[0], \
	 ((DWORD *)(out))[1] = ((DWORD *)(v))[1], \
	 ((DWORD *)(out))[2] = ((DWORD *)(v))[2], \
	 ((DWORD *)(out))[3] = ((DWORD *)(v))[3])

// Copies a matrix the same way
#define mCopy(out, m) \
	(((DWORD *)(out))[0] = ((DWORD *)(m))[0], ((DWORD *)(out))[1] = ((DWORD *)(m))[1], \
	 ((DWORD *)(out))[2] = ((DWORD *)(m))[2], ((DWORD *)(out))[3] = ((DWORD *)(m))[3], \
	 ((DWORD *)(out))[4] = ((DWORD *)(m))[4], ((DWORD *)(out))[5] = ((DWORD *)(m))[5], \
	 ((DWORD *)(out))[6] = ((DWORD *)(m))[6], ((DWORD *)(out))[7] = ((DWORD *)(m))[7], \
	 ((DWORD *)(out))[8] = ((DWORD *)(m))[8], ((DWORD *)(out))[9] = ((DWORD *)(m))[9], \
	 ((DWORD *)(out))[10] = ((DWORD *)(m))[10], ((DWORD *)(out))[11] = ((DWORD *)(m))[11], \
	 ((DWORD *)(out))[12] = ((DWORD *)(m))[12], ((DWORD *)(out))[13] = ((DWORD *)(m))[13], \
	 ((DWORD *)(out))[14] = ((DWORD *)(m))[14], ((DWORD *)(out))[15] = ((DWORD *)(m))[15])

#endif
