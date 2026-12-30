/* The part of the graphics library that starts it and that keeps its resources, on top of MGameGL.hpp */
#ifndef GRAPHICSINITIALIZE_HPP
#define GRAPHICSINITIALIZE_HPP
#include "MGameGL.hpp"
int __cdecl rint(float x);

#include "MGLCLASS.hpp"
// Aligned to 32 bytes: a function that uses it and reads a parameter from the stack keeps a frame pointer (setTransform).
extern __declspec(align(32)) D3DMATRIX g_identityMatrix;
extern DWORD g_memoryFormats[16];
extern DWORD g_linearFormats[16];
extern BYTE g_volumeFormatSupported[22];
extern DWORD g_recreating;
extern void ** g_resources;
extern UINT g_resourceCount;

// The capabilities as getCapabilities hands them out, with the display modes packed by PackDisplayMode
struct MGLCaps : D3DCAPS8 {
	UINT  modeCount;        // 0xD4
	DWORD modes[1];         // 0xD8
};
// A constant of Direct3D and the bit that says that it is supported (QueryCaps)
struct CapBit { DWORD mask; DWORD value; };
extern CapBit g_textureOpCapBits[26];
extern CapBit g_stencilOpCapBits[8];
extern CapBit g_addressCapBits[3];
extern CapBit g_textureFilterCapBits[4];
extern CapBit g_blendCapBits[10];
extern CapBit g_compareCapBits[8];
extern CapBit g_cullCapBits[3];

typedef HRESULT (__stdcall * AdapterModeCallback)(D3DDISPLAYMODE * mode, UINT index, void * context);
HRESULT __cdecl EnumerateDisplayModes(IDirect3D8 * direct3D, AdapterModeCallback callback, void * context);
HRESULT __stdcall CountDisplayMode(D3DDISPLAYMODE * mode, UINT index, void * context);
HRESULT __stdcall PackDisplayMode(D3DDISPLAYMODE * mode, UINT index, void * context);


#include "MMath.hpp"
#include "MMatrix.hpp"
float __cdecl fmax(float a, float b);
float __cdecl FloatPow(float x, float exponent);
void __fastcall vProd(D3DVECTOR * out, D3DVECTOR * vector, float scalar);
void __fastcall vSum(D3DVECTOR * out, D3DVECTOR * a, D3DVECTOR * b);
void __fastcall vDiff(D3DVECTOR * out, D3DVECTOR * a, D3DVECTOR * b);
float __fastcall vNorm(D3DVECTOR * vector);
void __fastcall vAddProd(D3DVECTOR * out, D3DVECTOR * vector, float scalar);
void __fastcall TransformNormal(D3DVECTOR * out, D3DVECTOR * vector);
int ROUND(float value);
#endif
