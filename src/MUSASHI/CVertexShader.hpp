/* JSRF Decompilation: MUSASHI/CVertexShader.hpp
A vertex shader of the device, and the constants that it can take from the graphics object.
*/

#ifndef CVERTEXSHADER_HPP
#define CVERTEXSHADER_HPP

#include <xtl.h>
#include "VertexFormat.hpp"

// SetShaderConstant without data: what the graphics object has for the constants
enum eSHADERCONSTANT {
	eSHADERCONSTANT_TRANSFORMPROJECTION = 0x1,    // the current matrix times the projection
	eSHADERCONSTANT_TRANSFORM           = 0x2,    // the current matrix
	eSHADERCONSTANT_PROJECTION          = 0x3,
	eSHADERCONSTANT_WORLD               = 0x4,
	eSHADERCONSTANT_WORLD1              = 0x5,
	eSHADERCONSTANT_WORLD2              = 0x6,
	eSHADERCONSTANT_WORLD3              = 0x7,

	eSHADERCONSTANT_LIGHTING            = 0x10,   // the colours of the light, its direction and the half vector
	eSHADERCONSTANT_MODELLIGHTING       = 0x20,   // the same, with the directions in the space of the model
	eSHADERCONSTANT_LIGHTDIRECTION      = 0x30,
	eSHADERCONSTANT_HALFVECTOR          = 0x40,
	eSHADERCONSTANT_MODELLIGHTDIRECTION = 0x50,
	eSHADERCONSTANT_MODELHALFVECTOR     = 0x60,
	eSHADERCONSTANT_LIGHTCOLOUR         = 0x70,
	eSHADERCONSTANT_AMBIENT             = 0x80,

	eSHADERCONSTANT_MATERIAL            = 0x100,
	eSHADERCONSTANT_LITMATERIAL         = 0x200,  // times the light

	eSHADERCONSTANT_TRANSFORMX          = 0x1000, // a column of the current matrix
	eSHADERCONSTANT_TRANSFORMY          = 0x2000,
	eSHADERCONSTANT_TRANSFORMZ          = 0x3000,
	eSHADERCONSTANT_DIRECTIONX          = 0x4000, // the same without the translation, with a length of 1
	eSHADERCONSTANT_DIRECTIONY          = 0x5000,
	eSHADERCONSTANT_DIRECTIONZ          = 0x6000
};

struct VertexDeclaration : VertexFormat {
	DWORD handle;
	VertexDeclaration() : handle(0) {}
	HRESULT WriteVertexDeclaration(DWORD format, DWORD * out, DWORD streams);
};

struct CVertexShader {
	VertexDeclaration        sub;    // 0x04
	DWORD                    declaration;  // 0x08 a flexible vertex format, or the address of a declaration
	DWORD                    vertexSize;   // 0x0C 0 when the declaration is an address
	int                      streamCount;  // 0x10
	int                      refCount;  // 0x14

	CVertexShader() : declaration(0), vertexSize(0), streamCount(1), refCount(0) {
	}
	~CVertexShader() {}

	virtual HRESULT __stdcall QueryInterface(REFIID iid, void * * out);
	virtual ULONG   __stdcall AddRef();
	virtual ULONG   __stdcall Release();
	virtual HRESULT __stdcall SelectShader();
	virtual void    __stdcall ClearShaderHandle();
	virtual HRESULT __stdcall SetShaderConstant(INT Register, const void * pConstantData, DWORD mode);
	HRESULT CreateVertexShader(DWORD * out, DWORD * function);
	HRESULT LoadShader(DWORD declaration, DWORD * function, DWORD mode);
};

#endif
