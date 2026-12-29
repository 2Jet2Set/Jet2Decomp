/* JSRF Decompilation: MUSASHI/DrawObjects.hpp
Declarations for DrawObjects.cpp (MUSASHI, 0x00156D60-): CDrawFactory, the 8-byte factory object
that CreateDrawFactory makes (vtable 0x001E13F0, reference count at +4), and the objects that
follow it: the quad (vtable 0x001E141C), the quad list CQuadBatch (vtable 0x001E144C)
and the list base class (vtable 0x001E1478) with its derived class (0x001E1498).

The vtable at 0x001E13F0 holds 11 slots for CDrawFactory; the
next vtable, 0x001E141C, begins with a second QueryInterface/AddRef/Release trio: 0x001577C0,
0x001576F0, 0x001579A0, so it belongs to the class of the objects CreateTextQuad makes).
*/

#ifndef DRAWOBJECTS_HPP
#define DRAWOBJECTS_HPP

#include <stdlib.h>
#include "GraphicsInitialize.hpp"
float * GetCurrentMatrixPointer();   // 0x001BA9B0 (MMatrix.hpp)

struct CQuadBatch;
struct CTextQuad;
struct CShadowVolumeList;
struct CLineBuffer;
struct CPointBuffer;
struct CQuadBuffer;
struct CBufferEntryList;

void CloseFile(HANDLE hFile);   // 0x00024370, closes the file

#include "CDrawFactory.hpp"

HRESULT __stdcall CreateDrawFactory(CMGameGL * graphics, CDrawFactory * * out);

// The graphics object the CDrawFactory objects draw with, set by Setup and cleared by
// Shutdown (0x00265110-0x0026511C are cleared together).
extern CMGameGL * g_drawGraphics;
extern CDrawFactory * g_setupDrawFactory;      // the CDrawFactory object that Setup set up
extern void * g_sinCosTable;            // field 1 of the library table 1 of the graphics object
extern void * g_currentMatrixSlot;            // field 1 of the library table 2
// The registry of the objects of this unit (AddToRegistry adds one, RemoveFromRegistry removes one,
// ReleaseRegistry releases them all): 0x200 entries to start with, grown by 0x200 when full.
extern void * * g_registry;
extern UINT g_registryCapacity;
// The texture transform kind of each of the (eight) texture stages, set by SetTextureTransformKind.
extern UINT g_textureTransformKinds[8];
// The texture transform SetTextureTransform builds: a 4x4 matrix of which it writes the first two columns.
// Aligned, which gives that function its frame pointer.
extern __declspec(align(32)) float g_textureTransform[16];

// The vertex buffer object that slot 0xD8 of the graphics object makes (the vtable of
// CVertexBuffer in MGameGL.hpp: +0x10 is LockVertices, the lock; +0x14 the unlock).
struct CVertexBuffer;
#include "CSurface.hpp"

// One of the four vertices of a quad (the vertex buffer InitTextQuad and the draw functions
// fill: screen position, depth and reciprocal w from the graphics object, diffuse colour,
// texture coordinates).
struct QuadVertexRec {
	float x;                   // 0x00
	float y;                   // 0x04
	float z;                   // 0x08
	float w;                   // 0x0C
	DWORD color;               // 0x10
	DWORD reserved;            // 0x14
	float u;                   // 0x18
	float v;                   // 0x1C
};

// The IIDs of two interfaces of this part of the object.
extern const IID g_iidCTextQuad; // CTextQuad
extern const IID g_iidCShadowList;     // CShadowList
extern const IID g_iidCShaderShadowList; // CShaderShadowList
extern const IID g_iidWideSegmentBuffer;  // CWideSegmentBuffer
extern const IID g_iidWideLineBuffer;        // CWideLineBuffer
extern const IID g_iidThinLineBuffer;       // CThinLineBuffer
extern const IID g_iidPointSpriteBuffer;           // CPointSpriteBuffer
extern const IID g_iidPlainPointBuffer;      // CPlainPointBuffer

// The objects CDrawFactory::CreateTextQuad makes (vtable 0x001E141C): a textured quad of four
// vertices on a render target texture.
struct CTextQuad {
	virtual HRESULT __stdcall QueryInterface(const IID * riid, void * * ppvObject);   // 0x001577C0
	virtual ULONG __stdcall AddRef();                                                 // 0x001576F0
	virtual ULONG __stdcall Release();                                                // 0x001579A0
	virtual HRESULT __stdcall LoadGlyphs(void * source, int count, DWORD mode);      // 0x00157800
	virtual void __stdcall FreeGlyphs();                                             // 0x00157960
	virtual HRESULT __stdcall FillBitRowTable(DWORD color, DWORD transparent);            // 0x00157100
	virtual HRESULT __stdcall SetQuadDepth(DWORD color, float depth);                 // 0x001571E0
	virtual HRESULT __stdcall LockSurface();                                         // 0x001572D0
	virtual void __stdcall UnlockSurface();                                         // 0x00157300
	virtual void __stdcall DrawString(int x, int y, const WORD * text);                    // 0x0015A1C0
	virtual HRESULT __stdcall DrawQuad(const RECT * dest, const RECT * source);   // 0x00157320
	virtual HRESULT __stdcall DrawQuadAt(int x, int y, const RECT * source);        // 0x001574C0

	CTextQuad();                              // 0x00157680
	~CTextQuad() {}
	// Layout: stand-in (an uncalled member whose delete places the deleting destructor)
	void DeleteThis() { delete this; }   // never called; places the deleting destructor

	BYTE storage[0x1010];                           // 0x04, registered with AddToRegistry, unregistered with RemoveFromRegistry
	CVertexBuffer * vertexBuffer;           // 0x1014
	CSurfaceBase * surface;                       // 0x1018, the surface of the texture
	int textureIndex;                                // 0x101C
	float size;                                      // 0x1020
	WORD (* bitRows)[8];                          // 0x1024, 0x10 aligned inside storage: 256 rows of eight words
	void * data;                                     // 0x1028
	int count;                                       // 0x102C
	void * bits;                                // 0x1030, the locked surface (LockSurface)
	int pitch;                                // 0x1034
	DWORD transparent;                             // 0x1038, bit 0 of FillBitRowTable's last argument: the background is left as it is
	ULONG refCnt;                                    // 0x103C
};
HRESULT __stdcall InitTextQuad(CTextQuad * self, int textureIndex, UINT size, DWORD unused); // 0x00156E70
void __stdcall ReleaseTextQuad(CTextQuad * self);                                         // 0x001570B0
HRESULT __stdcall AddToRegistry(void * node, void * self);     // 0x00159E90, adds self to the registry (node is not used)
HRESULT __stdcall RemoveFromRegistry(void * node, void * self);     // 0x00159F30, removes it (1 without a registry, E_NOINTERFACE when not found)
void __stdcall ReleaseRegistry(void * node);                      // 0x00159E20, releases every object in the registry and frees it

#include "CQuadBatch.hpp"
void __stdcall ReleaseBuffer(CQuadBatch * self);                                             // 0x00157BB0

// The unit normal of the triangle (a, b, c) (0x00186AD0).
void __fastcall TriangleNormal(D3DVECTOR * out, const D3DVECTOR * a, const D3DVECTOR * b, const D3DVECTOR * c);

// A 16-byte vector.
struct DwordVector4 {
	DWORD x;
	DWORD y;
	DWORD z;
	DWORD w;
};

#include "MeshDescription.hpp"
// One triangle of the edge search table MakeEntry builds (the plane normal comes from
// TriangleNormal).
struct EdgeTriangle {
	WORD index[3];                                   // 0x00
	WORD wrapIndex;                                   // 0x06, the first index again
	D3DVECTOR normal;                                // 0x08
};
#include "CShadowVolumeList.hpp"

// The list of vtable 0x001E1498: entries are meshes that MakeEntry turns into a vertex buffer
// and the shadow tables above.
struct CShadowList : CShadowVolumeList {
	virtual HRESULT __stdcall QueryInterface(const IID * riid, void * * ppvObject);   // 0x00157DE0
	virtual ULONG __stdcall Release();                                                // 0x00158430
	virtual MeshEntry * __stdcall MakeEntry(const MeshDescription * mesh);            // 0x00158030
	virtual void __stdcall FreeEntry(MeshEntry * entry);                       // 0x001583F0
	virtual void __stdcall DrawShadowVolume(MeshEntry * entry, float length);          // 0x0015AD10
	virtual void __stdcall SetCaps(DWORD caps);                               // 0x0015AE70
	virtual void __stdcall RedrawShadowVolume(MeshEntry * entry);                       // 0x0015AE20

	inline CShadowList();
	inline ~CShadowList();
	inline void DeleteThis();   // never called; places the deleting destructor

	DWORD caps;                                  // 0x10
};

// The list of vtable 0x001E14B8.
struct CShaderShadowList : CShadowVolumeList {
	virtual HRESULT __stdcall QueryInterface(const IID * riid, void * * ppvObject);   // 0x0015B010
	virtual ULONG __stdcall Release();                                                // 0x00158460
	virtual MeshEntry * __stdcall MakeEntry(const MeshDescription * mesh);            // 0x0015B0B0
	virtual void __stdcall FreeEntry(MeshEntry * entry);                       // 0x0015B210
	virtual void __stdcall DrawShadowVolume(MeshEntry * entry, float length);          // 0x0015B240
	virtual void __stdcall RedrawShadowVolume(MeshEntry * entry);                       // 0x0015B2E0

	inline CShaderShadowList();
	inline ~CShaderShadowList();
	inline void DeleteThis();   // never called; places the deleting destructor
	void __stdcall ReleaseEntries();                                                    // 0x0015B370
};
HRESULT __stdcall AllocateEntries(CShaderShadowList * self, UINT count, DWORD unused); // 0x0015B300

// The base of the line buffers (vtable 0x001E14D8, 0x128 bytes, reference count at +0x124): a
// vertex buffer of `count` points with the texture coordinates of the two edges and a saved copy
// in the aligned area at +4. Its QueryInterface and the stubs are shared bodies; the three classes below derive from
// it (the interface ids 0x001E16C8, 0x001E16D8 and 0x001E16E8).
struct CLineBuffer {
	virtual HRESULT __stdcall QueryInterface(const IID * riid, void * * ppvObject);   // 0x00157F00 (shared body)
	virtual ULONG __stdcall AddRef();                                                 // 0x00158A30
	virtual ULONG __stdcall Release();                                                // 0x0014D080 (shared body)
	virtual HRESULT __stdcall BeginWrite();                                         // 0x001588F0
	virtual DWORD __stdcall EndWrite();                                           // 0x00158960
	virtual HRESULT __stdcall AppendVector(const DWORD * vector);                     // 0x00158A50
	virtual HRESULT __stdcall WriteVertices(const void * source, UINT rows, int stride);   // 0x00158A60
	virtual void __stdcall Clear();                                            // 0x00158780
	virtual void __stdcall SetLineWidth(float lineWidth, DWORD unused);                  // 0x001587F0
	virtual void __stdcall SetTexCoords(const DWORD * state, DWORD flags);      // 0x00158810
	virtual void __stdcall DrawStrip(UINT vertexCount);                                    // 0x00157F20
	virtual void __stdcall DrawList(UINT vertexCount);                                    // 0x00157F20

	CLineBuffer();                                  // 0x001589D0
	inline ~CLineBuffer();                                 // 0x00158A70
	HRESULT __stdcall CreateVertexBuffer(UINT count, DWORD flags);                          // 0x001585D0
	void __stdcall ReleaseBuffer();                                                    // 0x00158750
	void __stdcall Destroy();                                                    // 0x0015B3E0

	BYTE stateStorage[0x100];                            // 0x04, the 16 byte aligned states at +0x114 and +0x118 lie inside
	CVertexBuffer * buffer;                 // 0x104
	UINT count;                                      // 0x108
	float lineWidth;                                     // 0x10C
	DWORD advanceTexCoords;                                 // 0x110
	DWORD * texCoords;                               // 0x114, 8 words
	DWORD * savedTexCoords;                          // 0x118, 4 words used
	DWORD * locked;                                  // 0x11C
	DWORD appendCount;                                 // 0x120
	ULONG refCnt;                                    // 0x124
};
HRESULT __stdcall InitLineBuffer(CLineBuffer * self, UINT count, DWORD flags);         // 0x0015B600

// The classes of vtables 0x001E1508, 0x001E1538 and 0x001E1568; the slots they override are
// QueryInterface and Release (the same body three times, folded by the linker) and the ones in
// the next range.
struct CThinLineBuffer : CLineBuffer {
	virtual HRESULT __stdcall QueryInterface(const IID * riid, void * * ppvObject);   // 0x0015B5C0
	virtual ULONG __stdcall Release();                                                // 0x00158C80
	virtual HRESULT __stdcall AppendVector(const DWORD * vector);                     // 0x0015B570
	virtual HRESULT __stdcall WriteVertices(const void * source, UINT rows, int stride);   // 0x0015B400
	virtual void __stdcall DrawStrip(UINT vertexCount);                                // 0x0015B460
	virtual void __stdcall DrawList(UINT vertexCount);                                // 0x0015B4E0

	inline CThinLineBuffer();
	inline ~CThinLineBuffer();
	inline void DeleteThis();   // never called; places the deleting destructor
};
struct CWideLineBuffer : CLineBuffer {
	virtual HRESULT __stdcall QueryInterface(const IID * riid, void * * ppvObject);   // 0x0015B9A0
	virtual ULONG __stdcall Release();                                                // 0x00158C80 (folded)
	virtual HRESULT __stdcall AppendVector(const DWORD * vector);                     // 0x0015B8B0
	virtual HRESULT __stdcall WriteVertices(const void * source, UINT rows, int stride);   // 0x0015BC20
	virtual void __stdcall SetLineWidth(float lineWidth, DWORD widenVertically);              // 0x0015B630
	virtual void __stdcall DrawStrip(UINT vertexCount);                                // 0x0015B650
	virtual void __stdcall DrawList(UINT vertexCount);                                // 0x0015B6E0

	inline CWideLineBuffer();
	inline ~CWideLineBuffer();
	inline void DeleteThis();   // never called; places the deleting destructor

	DWORD widenVertically;                             // 0x128
};
struct CWideSegmentBuffer : CLineBuffer {
	virtual HRESULT __stdcall QueryInterface(const IID * riid, void * * ppvObject);   // 0x0015BDF0
	virtual ULONG __stdcall Release();                                                // 0x00158C80 (folded)
	virtual HRESULT __stdcall BeginWrite();                                         // 0x00150FD0 (shared body)
	virtual DWORD __stdcall EndWrite();                                           // 0x0014D080 (shared body)
	virtual HRESULT __stdcall AppendVector(const DWORD * vector);                     // 0x001504B0 (shared body)
	virtual HRESULT __stdcall WriteVertices(const void * source, UINT rows, int stride);   // 0x0015C040
	virtual void __stdcall DrawStrip(UINT vertexCount);                                // 0x0015BCD0
	virtual void __stdcall DrawList(UINT vertexCount);                                // 0x0015BD60

	inline CWideSegmentBuffer();
	inline ~CWideSegmentBuffer();
	inline void DeleteThis();   // never called; places the deleting destructor
};

// The base of the vector buffers (vtable 0x001E1598, 0x1C bytes, reference count at +0x18): a
// vertex buffer of `count` 16-byte vectors that BeginAppend locks and AppendVector appends to.
// Derived: 0x001E15C0 and 0x001E15E8 (interface ids 0x001E1708 and 0x001E16F8).
struct CPointBuffer {
	virtual HRESULT __stdcall QueryInterface(const IID * riid, void * * ppvObject);   // 0x00157F00 (shared body)
	virtual ULONG __stdcall AddRef();                                                 // 0x00158EE0
	virtual ULONG __stdcall Release();                                                // 0x0014D080 (shared body)
	virtual HRESULT __stdcall BeginAppend();                                         // 0x00158D70
	virtual UINT __stdcall EndAppend();                                            // 0x00158D90
	virtual HRESULT __stdcall AppendVector(const DWORD * vector);                     // 0x00158DB0
	virtual HRESULT __stdcall WriteVectors(const void * source, UINT rows, int stride);   // 0x00158E30
	virtual void __stdcall Clear();                                            // 0x00158E80
	virtual void __stdcall SetPointSize(float pointSize);                                 // 0x00158ED0
	virtual void __stdcall DrawPoints(UINT vectorCount);                                    // 0x00157F20

	inline CPointBuffer();
	inline ~CPointBuffer();                                  // 0x00158EF0
	HRESULT __stdcall CreateVectors(UINT count, DWORD flags);                          // 0x00158CB0
	void __stdcall Destroy();                                                    // 0x0015C190

	CVertexBuffer * buffer;                 // 0x04
	UINT count;                                      // 0x08
	float pointSize;                                     // 0x0C
	DwordVector4 * cursor;                            // 0x10, the locked memory, advanced by AppendVector
	UINT used;                                       // 0x14
	ULONG refCnt;                                    // 0x18
};
HRESULT __stdcall InitPointBuffer(CPointBuffer * self, UINT count, DWORD flags);           // 0x0015C160
struct CPlainPointBuffer : CPointBuffer {
	virtual HRESULT __stdcall QueryInterface(const IID * riid, void * * ppvObject);   // 0x0015C120
	virtual ULONG __stdcall Release();                                                // 0x00159050
	virtual void __stdcall DrawPoints(UINT vectorCount);                                // 0x0015C0C0

	inline CPlainPointBuffer();
	inline ~CPlainPointBuffer();
	inline void DeleteThis();   // never called; places the deleting destructor
};
struct CPointSpriteBuffer : CPointBuffer {
	virtual HRESULT __stdcall QueryInterface(const IID * riid, void * * ppvObject);   // 0x0015C240
	virtual ULONG __stdcall Release();                                                // 0x00159050 (folded)
	virtual void __stdcall DrawPoints(UINT vectorCount);                                // 0x0015C1C0

	inline CPointSpriteBuffer();
	inline ~CPointSpriteBuffer();
	inline void DeleteThis();   // never called; places the deleting destructor
};

// VirtualProtect (0x00145A99), not in the headers.

// The IIDs of the two classes below.
extern const IID g_iidCQuadBuffer;     // CQuadBuffer
extern const IID g_iidCBufferEntryList;     // CBufferEntryList

// What the quad buffers CQuadBuffer are handed for one quad (0x20 bytes, read by BuildQuadVertices):
// a position, the rotation as an angle index into the table g_sinCosTable, the colour, the index of
// the block of the memory copy that the quad is built from (0x60 bytes each) and its scale.
struct QuadDesc {
	float x;                                         // 0x00
	float y;                                         // 0x04
	float z;                                         // 0x08
	DWORD angle;                                     // 0x0C, zero: no rotation; (angle >> 1) & 0x7FF8 is the byte offset of a (sin, cos) pair in g_sinCosTable
	DWORD color;                                     // 0x10
	UINT block;                                      // 0x14
	float scaleX;                                    // 0x18
	float scaleY;                                    // 0x1C
};
// BuildQuadVertices (SSE, naked): builds the four vertices (0x18 bytes) of a quad at `dest` from block
// desc->block of `memory` (the model matrix of g_currentMatrixSlot applied to the position, the offsets
// scaled and rotated).
void __fastcall BuildQuadVertices(DWORD * dest, const QuadDesc * desc, const BYTE * memory);   // 0x0015C280

#include "CQuadBuffer.hpp"
HRESULT __stdcall CreateBuffers(CQuadBuffer * self, DWORD count, UINT blocks, DWORD flags);   // 0x001591C0
void __stdcall FreeBuffers(CQuadBuffer * self);                                            // 0x001592D0

#include "CBufferEntryList.hpp"
HRESULT __stdcall AllocEntries(CBufferEntryList * self, UINT count, DWORD unused);              // 0x00159BB0
void __stdcall FreeEntries(CBufferEntryList * self);                                            // 0x00159C20

// Hand written SSE helpers of the slots 0x0015CE20-0x0015D1C0 (cdecl, nothing kept in registers):
// `count` vertices of `stride` bytes. The first four transform the position (and the direction
// vectors at +0xC) of each vertex by the 0x40 byte matrix its bone index (the low byte of the word
// at +0xC or +0x10, the second index in bits 8-15) selects from `matrices`, and blend the two
// by the weight; the last three interpolate two vertex arrays by `t` (the second normalises the
// direction at `directionOffset`).
void SkinVertices(float * dest, const float * source, const float * matrices, UINT count, int stride);   // 0x0015CBF0
void SkinPositions(float * dest, const float * source, const float * matrices, UINT count, int stride);   // 0x0015CD40
void TransformVerticesByBone(float * dest, const float * source, const float * matrices, UINT count, int stride);   // 0x0015CEC0
void TransformPositionsByBone(float * dest, const float * source, const float * matrices, UINT count, int stride);   // 0x0015CF80
void InterpolatePositions(float * dest, const float * from, const float * to, UINT count, int stride, float t);   // 0x0015D0A0
void InterpolateVertices(float * dest, const float * from, const float * to, UINT count, int stride, float t, int directionOffset);   // 0x0015D100
HRESULT __fastcall IsLayoutSupported(DWORD flags);                                                // 0x0015D3F0 (the vertex layout flags in ecx)

HRESULT __stdcall WriteOutlineVertices(CBufferEntryList * self, float * dest, DWORD destFlags, const MeshDescription * mesh, DWORD color, float width);   // 0x0015D450
HRESULT __stdcall ConvertMeshVertices(CBufferEntryList * self, DWORD * dest, DWORD destFlags, const MeshDescription * mesh, DWORD flags);   // 0x0015DCE0
HRESULT __stdcall WriteTangents(void * unused, CVertexBuffer * buffer, DWORD format, const MeshDescription * mesh);        // 0x0015EB70

// Helpers of this part
ULONG ChangeProtection(LPVOID address, SIZE_T size, DWORD protect);                              // 0x00159140 (cdecl), returns the old protection
HRESULT __stdcall SetGraphicsObject(void * node, CMGameGL * graphics, CDrawFactory * com);         // 0x00159F80
void __fastcall CopyGlyphColours(float * dest, const BYTE * indices, const float * table, int stride);   // 0x0015A170 (SSE, naked)
// The set-up and shut-down steps of the CDrawFactory object that lie in the next range, and the
// folded empty function the original calls for the others.
HRESULT __stdcall InitShadowLight(CDrawFactory * self);                                           // 0x0015AA70
HRESULT __stdcall InitDrawPart2(CDrawFactory * self);         // empty in this build: CMGameGL::BeginScene, folded
HRESULT __stdcall InitDrawPart4(CDrawFactory * self);         // empty in this build: CMGameGL::BeginScene, folded
HRESULT __stdcall InitDrawPart5(CDrawFactory * self);         // empty in this build: CMGameGL::BeginScene, folded
HRESULT __stdcall InitDrawPart6(CDrawFactory * self);         // empty in this build: CMGameGL::BeginScene, folded
HRESULT __stdcall InitDrawPart7(CDrawFactory * self);         // empty in this build: CMGameGL::BeginScene, folded
HRESULT __stdcall InitDrawPart8(CDrawFactory * self);         // empty in this build: CMGameGL::BeginScene, folded
void __stdcall ReleaseDrawPart2(CDrawFactory * self);         // empty in this build: folded with CActBase::DrawListDefault
void __stdcall ReleaseDrawPart4(CDrawFactory * self);         // empty in this build: folded with CActBase::DrawListDefault
void __stdcall ReleaseDrawPart5(CDrawFactory * self);         // empty in this build: folded with CActBase::DrawListDefault
void __stdcall ReleaseDrawPart6(CDrawFactory * self);         // empty in this build: folded with CActBase::DrawListDefault
void __stdcall ReleaseDrawPart7(CDrawFactory * self);         // empty in this build: folded with CActBase::DrawListDefault
void __stdcall ReleaseDrawPart8(CDrawFactory * self);         // empty in this build: folded with CActBase::DrawListDefault
void __stdcall ReleaseShadowShader(CDrawFactory * self);                                              // 0x0015AAB0
HRESULT CreateShadowVolumeShader(CMGameGL * graphics);                                                    // 0x0015AE80 (cdecl)
void ReleaseShadowVolumeShader();                                                                         // 0x0015AFF0

// The shadow volume code (the lists of vtable 0x001E1498 and 0x001E14B8): the light vector (a
// 16 byte aligned vector inside g_lightVectorStorage, set by InitShadowLight and SetLightVector) and the
// object that g_shadowVolumeShader holds (made by CreateShadowVolumeShader with a table of a header word and ten instructions of
// four words).
extern float * g_lightVector;
extern float g_lightVectorStorage[8];
#include "CVertexShader.hpp"
extern CVertexShader * g_shadowVolumeShader;
extern UINT g_mxcsr;   // the SSE control/status word InitKeys stores
// The constants CShaderShadowList::DrawShadowVolume hands to the shader object: the second float is the length of the
// shadow volume. Aligned, which gives that function its frame pointer.
extern __declspec(align(32)) float g_shadowLengthConstant[4];

// An entry of the list of vtable 0x001E14B8 (0x10 bytes, free while the vertex buffer is NULL).
struct ShaderShadowEntry {
	CVertexBuffer * buffer;                 // 0x00
	DWORD primitiveKind;                                  // 0x04, the mesh's last field; bit 0 selects the draw call
	float lastLength;                                 // 0x08, the length of the last shadow volume
	DWORD unused_0x0C;                                  // 0x0C
};

// Hand written SSE helpers of the shadow volume code and the quad lists (register conventions)
void __fastcall BuildQuads(float * dest, const float * source, float depth, float rhw, int count, float depthStep);   // 0x0015A3A0
void __fastcall BuildCornerQuads(float * dest, const float * source, float depth, float rhw, int count, float depthStep);   // 0x0015A430
void __fastcall BuildTriangleQuads(float * dest, const float * source, float depth, float rhw, int count, float depthStep);   // 0x0015A4D0
void __fastcall BuildQuad(float * dest, const float * source, float depth, float rhw);                         // 0x0015A6A0
void __fastcall BuildCornerQuad(float * dest, const float * source, float depth, float rhw);                         // 0x0015A720
void __fastcall BuildTriangle(float * dest, const float * source, float depth, float rhw);                         // 0x0015A7B0
void __fastcall BuildTriangleQuad(float * dest, const float * source, float depth, float rhw);                         // 0x0015A810
void __fastcall ExtrudeVertices(float * dest, const float * source, int vertexCount);                               // 0x0015AAC0
void __fastcall MarkFacingTriangles(ShadowTriangle * triangles, UINT count);                                   // 0x0015AAF0
void __fastcall SetLightVector(const float * vector, const float * matrix, float length);                     // 0x0015AC40
// The vertex builders of the draw buffers CWideLineBuffer and CWideSegmentBuffer (hand written SSE, cdecl,
// no registers kept): the lines through `count` points (the 16 byte vectors `source`, `stride`
// bytes apart), 0x30 bytes a point; `table` holds the texture coordinates of the two edges, `width`
// is the width of the line. The first four write the single entries of AppendVector (selector: 0 or 1).
void WriteWidePointX(float * dest, const float * source, UINT selector, const float * table, float width);       // 0x0015B770
void WriteWidePointY(float * dest, const float * source, UINT selector, const float * table, float width);              // 0x0015B7C0
void WriteWidePointAdvanceX(float * dest, const float * source, UINT selector, const float * table, float width);       // 0x0015B810
void WriteWidePointAdvanceY(float * dest, const float * source, UINT selector, const float * table, float width);              // 0x0015B860
void WriteWidePointsX(float * dest, const float * source, UINT count, int stride, const float * table, float width);       // 0x0015B9E0
void WriteWidePointsY(float * dest, const float * source, UINT count, int stride, const float * table, float width);              // 0x0015BA70
void WriteWidePointsAdvanceX(float * dest, const float * source, UINT count, int stride, const float * table, float width);       // 0x0015BB00
void WriteWidePointsAdvanceY(float * dest, const float * source, UINT count, int stride, const float * table, float width);              // 0x0015BB90
void WriteWideSegments(float * dest, const float * source, UINT count, int stride, const float * table, float width);   // 0x0015BE30
void WriteWideSegmentsAdvance(float * dest, const float * source, UINT count, int stride, const float * table, float width);   // 0x0015BF30
// The constants those builders read (in the original each has its own copy in .rdata after
// CDrawFactory::iid): half sizes 0.5f and the mask of the sign bit.
extern const float g_halfWriteWidePointX;
extern const float g_halfWriteWidePointY;
extern const float g_halfWriteWidePointAdvanceX;
extern const float g_halfWriteWidePointAdvanceY;
extern const float g_halfWriteWidePointsX;
extern const float g_halfWriteWidePointsY;
extern const float g_halfWriteWidePointsAdvanceX;
extern const float g_halfWriteWidePointsAdvanceY;
extern const DWORD g_absMaskWriteWideSegments;
extern const float g_halfWriteWideSegments;
extern const DWORD g_absMaskWriteWideSegmentsAdvance;
extern const float g_halfWriteWideSegmentsAdvance;

#endif
