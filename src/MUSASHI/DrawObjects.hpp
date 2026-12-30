/* JSRF Decompilation: MUSASHI/DrawObjects.hpp
The drawing objects of the graphics library, which CDrawFactory makes: the text quad, the quad batch, the lists of shadow
volumes, the line and point buffers, the quad buffer and the entry list.
*/

#ifndef DRAWOBJECTS_HPP
#define DRAWOBJECTS_HPP

#include <stdlib.h>
#include "GraphicsInitialize.hpp"
float * GetCurrentMatrixPointer();   // MMatrix.hpp

struct CQuadBatch;
struct CTextQuad;
struct CShadowVolumeList;
struct CLineBuffer;
struct CPointBuffer;
struct CQuadBuffer;
struct CBufferEntryList;

#include "CDrawFactory.hpp"

HRESULT __stdcall CreateDrawFactory(CMGameGL * graphics, CDrawFactory * * out);

extern CMGameGL * g_drawGraphics;              // the graphics object that the drawing objects draw with
extern CDrawFactory * g_setupDrawFactory;
extern void * g_sinCosTable;            // of the game's mathematics (ImportLibrary)
extern void * g_currentMatrixSlot;            // the same of the matrices
// The drawing objects alive; the table grows by 512 places when it is full
extern void * * g_registry;
extern UINT g_registryCapacity;
extern UINT g_textureTransformKinds[8];
// SetTextureTransform writes only the first two columns of the matrix. Aligned, which gives that function its frame
// pointer.
extern __declspec(align(32)) float g_textureTransform[16];

struct CVertexBuffer;
#include "CSurface.hpp"

// A corner of a quad on the screen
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

extern const IID IID_CTextQuad;
extern const IID IID_CShadowList;
extern const IID IID_CShaderShadowList;
extern const IID IID_CWideSegmentBuffer;
extern const IID IID_CWideLineBuffer;
extern const IID IID_CThinLineBuffer;
extern const IID IID_CPointSpriteBuffer;
extern const IID IID_CPlainPointBuffer;

// Text from a font of bits: LoadGlyphs keeps the glyphs, DrawString draws them into the locked texture, and DrawQuad puts
// parts of the texture on the screen.
struct CTextQuad {
	virtual HRESULT __stdcall QueryInterface(REFIID riid, void * * ppvObject);
	virtual ULONG __stdcall AddRef();
	virtual ULONG __stdcall Release();
	virtual HRESULT __stdcall LoadGlyphs(void * source, int count, DWORD mode);
	virtual void __stdcall FreeGlyphs();
	virtual HRESULT __stdcall FillBitRowTable(DWORD color, DWORD transparent);
	virtual HRESULT __stdcall SetQuadDepth(DWORD color, float depth);
	virtual HRESULT __stdcall LockSurface();
	virtual void __stdcall UnlockSurface();
	virtual void __stdcall DrawString(int x, int y, const WORD * text);
	virtual HRESULT __stdcall DrawQuad(const RECT * dest, const RECT * source);
	virtual HRESULT __stdcall DrawQuadAt(int x, int y, const RECT * source);

	CTextQuad();
	~CTextQuad() {}

	BYTE storage[0x1010];                           // 0x04 the table of bitRows, before its alignment
	CVertexBuffer * vertexBuffer;           // 0x1014
	CSurfaceBase * surface;                       // 0x1018 of the texture
	int textureIndex;                                // 0x101C
	float size;                                      // 0x1020
	WORD (* bitRows)[8];                          // 0x1024 the pixels of each byte of a glyph
	void * data;                                     // 0x1028 the glyphs
	int count;                                       // 0x102C
	void * bits;                                // 0x1030 of the locked texture
	int pitch;                                // 0x1034
	DWORD transparent;                             // 0x1038 the background of the text stays as it is
	ULONG refCnt;                                    // 0x103C
};
HRESULT __stdcall InitTextQuad(CTextQuad * self, int textureIndex, UINT size, DWORD unused);
void __stdcall ReleaseTextQuad(CTextQuad * self);
HRESULT __stdcall AddToRegistry(void * node, void * self);
HRESULT __stdcall RemoveFromRegistry(void * node, void * self);
void __stdcall ReleaseRegistry(void * node);

#include "CQuadBatch.hpp"
void __stdcall ReleaseBuffer(CQuadBatch * self);

// The unit normal of the triangle
void __fastcall TriangleNormal(D3DVECTOR * out, const D3DVECTOR * a, const D3DVECTOR * b, const D3DVECTOR * c);

struct DwordVector4 {
	DWORD x;
	DWORD y;
	DWORD z;
	DWORD w;
};

#include "MeshDescription.hpp"
// A triangle of the search for the edges that two triangles share
struct EdgeTriangle {
	WORD index[3];                                   // 0x00
	WORD wrapIndex;                                   // 0x06 the first index again
	D3DVECTOR normal;                                // 0x08
};
#include "CShadowVolumeList.hpp"

// The shadow volumes that the processor makes and extends in the vertex buffer
struct CShadowList : CShadowVolumeList {
	virtual HRESULT __stdcall QueryInterface(REFIID riid, void * * ppvObject);
	virtual ULONG __stdcall Release();
	virtual MeshEntry * __stdcall MakeEntry(const MeshDescription * mesh);
	virtual void __stdcall FreeEntry(MeshEntry * entry);
	virtual void __stdcall DrawShadowVolume(MeshEntry * entry, float length);
	virtual void __stdcall SetCaps(DWORD caps);
	virtual void __stdcall RedrawShadowVolume(MeshEntry * entry);

	inline CShadowList();
	inline ~CShadowList();

	DWORD caps;                                  // 0x10
};

// The shadow volumes that a vertex shader extends
struct CShaderShadowList : CShadowVolumeList {
	virtual HRESULT __stdcall QueryInterface(REFIID riid, void * * ppvObject);
	virtual ULONG __stdcall Release();
	virtual MeshEntry * __stdcall MakeEntry(const MeshDescription * mesh);
	virtual void __stdcall FreeEntry(MeshEntry * entry);
	virtual void __stdcall DrawShadowVolume(MeshEntry * entry, float length);
	virtual void __stdcall RedrawShadowVolume(MeshEntry * entry);

	inline CShaderShadowList();
	inline ~CShaderShadowList();
	void __stdcall ReleaseEntries();
};
HRESULT __stdcall AllocateEntries(CShaderShadowList * self, UINT count, DWORD unused);

// A line through points, which are appended one by one or written at once; the classes below make its vertices.
struct CLineBuffer {
	virtual HRESULT __stdcall QueryInterface(REFIID riid, void * * ppvObject);
	virtual ULONG __stdcall AddRef();
	virtual ULONG __stdcall Release();
	virtual HRESULT __stdcall BeginWrite();
	virtual DWORD __stdcall EndWrite();
	virtual HRESULT __stdcall AppendVector(const DWORD * vector);
	virtual HRESULT __stdcall WriteVertices(const void * source, UINT rows, int stride);
	virtual void __stdcall Clear();
	virtual void __stdcall SetLineWidth(float lineWidth, DWORD unused);
	virtual void __stdcall SetTexCoords(const float * coords, DWORD flags);
	virtual void __stdcall DrawStrip(UINT vertexCount);
	virtual void __stdcall DrawList(UINT vertexCount);

	CLineBuffer();
	inline ~CLineBuffer();
	HRESULT __stdcall CreateVertexBuffer(UINT count, DWORD flags);
	void __stdcall ReleaseBuffer();
	void __stdcall Destroy();

	BYTE stateStorage[0x100];                            // 0x04 texCoords and savedTexCoords, before their alignment
	CVertexBuffer * buffer;                 // 0x104
	UINT count;                                      // 0x108
	float lineWidth;                                     // 0x10C
	DWORD advanceTexCoords;                                 // 0x110 with the step in the second half of texCoords
	float * texCoords;                               // 0x114 of both edges at the even points and at the odd ones
	float * savedTexCoords;                          // 0x118 the first half, before it is advanced
	DWORD * locked;                                  // 0x11C the vertices, while they are written
	DWORD appendCount;                                 // 0x120
	ULONG refCnt;                                    // 0x124
};
HRESULT __stdcall InitLineBuffer(CLineBuffer * self, UINT count, DWORD flags);

struct CThinLineBuffer : CLineBuffer {
	virtual HRESULT __stdcall QueryInterface(REFIID riid, void * * ppvObject);
	virtual ULONG __stdcall Release();
	virtual HRESULT __stdcall AppendVector(const DWORD * vector);
	virtual HRESULT __stdcall WriteVertices(const void * source, UINT rows, int stride);
	virtual void __stdcall DrawStrip(UINT vertexCount);
	virtual void __stdcall DrawList(UINT vertexCount);

	inline CThinLineBuffer();
	inline ~CThinLineBuffer();
};
struct CWideLineBuffer : CLineBuffer {
	virtual HRESULT __stdcall QueryInterface(REFIID riid, void * * ppvObject);
	virtual ULONG __stdcall Release();
	virtual HRESULT __stdcall AppendVector(const DWORD * vector);
	virtual HRESULT __stdcall WriteVertices(const void * source, UINT rows, int stride);
	virtual void __stdcall SetLineWidth(float lineWidth, DWORD widenVertically);
	virtual void __stdcall DrawStrip(UINT vertexCount);
	virtual void __stdcall DrawList(UINT vertexCount);

	inline CWideLineBuffer();
	inline ~CWideLineBuffer();

	DWORD widenVertically;                             // 0x128
};
struct CWideSegmentBuffer : CLineBuffer {
	virtual HRESULT __stdcall QueryInterface(REFIID riid, void * * ppvObject);
	virtual ULONG __stdcall Release();
	virtual HRESULT __stdcall BeginWrite();
	virtual DWORD __stdcall EndWrite();
	virtual HRESULT __stdcall AppendVector(const DWORD * vector);
	virtual HRESULT __stdcall WriteVertices(const void * source, UINT rows, int stride);
	virtual void __stdcall DrawStrip(UINT vertexCount);
	virtual void __stdcall DrawList(UINT vertexCount);

	inline CWideSegmentBuffer();
	inline ~CWideSegmentBuffer();
};

// Points that are appended one by one or written at once
struct CPointBuffer {
	virtual HRESULT __stdcall QueryInterface(REFIID riid, void * * ppvObject);
	virtual ULONG __stdcall AddRef();
	virtual ULONG __stdcall Release();
	virtual HRESULT __stdcall BeginAppend();
	virtual UINT __stdcall EndAppend();
	virtual HRESULT __stdcall AppendVector(const DWORD * vector);
	virtual HRESULT __stdcall WriteVectors(const void * source, UINT rows, int stride);
	virtual void __stdcall Clear();
	virtual void __stdcall SetPointSize(float pointSize);
	virtual void __stdcall DrawPoints(UINT vectorCount);

	inline CPointBuffer();
	inline ~CPointBuffer();
	HRESULT __stdcall CreateVectors(UINT count, DWORD flags);
	void __stdcall Destroy();

	CVertexBuffer * buffer;                 // 0x04
	UINT count;                                      // 0x08
	float pointSize;                                     // 0x0C
	DwordVector4 * cursor;                            // 0x10 where the next point goes, while they are written
	UINT used;                                       // 0x14
	ULONG refCnt;                                    // 0x18
};
HRESULT __stdcall InitPointBuffer(CPointBuffer * self, UINT count, DWORD flags);
struct CPlainPointBuffer : CPointBuffer {
	virtual HRESULT __stdcall QueryInterface(REFIID riid, void * * ppvObject);
	virtual ULONG __stdcall Release();
	virtual void __stdcall DrawPoints(UINT vectorCount);

	inline CPlainPointBuffer();
	inline ~CPlainPointBuffer();
};
struct CPointSpriteBuffer : CPointBuffer {
	virtual HRESULT __stdcall QueryInterface(REFIID riid, void * * ppvObject);
	virtual ULONG __stdcall Release();                                                // folded
	virtual void __stdcall DrawPoints(UINT vectorCount);

	inline CPointSpriteBuffer();
	inline ~CPointSpriteBuffer();
};


extern const IID IID_CQuadBuffer;
extern const IID IID_CBufferEntryList;

// A quad for a quad buffer
struct QuadDesc {
	float x;                                         // 0x00
	float y;                                         // 0x04
	float z;                                         // 0x08
	DWORD angle;                                     // 0x0C 0x10000 a turn, 0 leaves the quad as it is
	DWORD color;                                     // 0x10
	UINT block;                                      // 0x14 of the corners the buffer has
	float scaleX;                                    // 0x18
	float scaleY;                                    // 0x1C
};
// Writes the four vertices of a quad: the position by the current matrix, and the corners turned and scaled
void __fastcall BuildQuadVertices(DWORD * dest, const QuadDesc * desc, const BYTE * memory);

#include "CQuadBuffer.hpp"
HRESULT __stdcall CreateBuffers(CQuadBuffer * self, DWORD count, UINT blocks, DWORD flags);
void __stdcall FreeBuffers(CQuadBuffer * self);

#include "CBufferEntryList.hpp"
HRESULT __stdcall AllocEntries(CBufferEntryList * self, UINT count, DWORD unused);
void __stdcall FreeEntries(CBufferEntryList * self);

// Vertices by the matrix of a bone, or by two that are blended by the weight of the vertex; and vertices between those of
// two meshes. The functions with Positions in their names have no normals.
void SkinVertices(float * dest, const float * source, const float * matrices, UINT count, int stride);
void SkinPositions(float * dest, const float * source, const float * matrices, UINT count, int stride);
void TransformVerticesByBone(float * dest, const float * source, const float * matrices, UINT count, int stride);
void TransformPositionsByBone(float * dest, const float * source, const float * matrices, UINT count, int stride);
void InterpolatePositions(float * dest, const float * from, const float * to, UINT count, int stride, float t);
void InterpolateVertices(float * dest, const float * from, const float * to, UINT count, int stride, float t,
		int directionOffset);
HRESULT __fastcall IsLayoutSupported(DWORD flags);

HRESULT __stdcall WriteOutlineVertices(CBufferEntryList * self, float * dest, DWORD destFlags, const MeshDescription * mesh,
		DWORD color, float width);
HRESULT __stdcall ConvertMeshVertices(CBufferEntryList * self, DWORD * dest, DWORD destFlags, const MeshDescription * mesh,
		DWORD flags);
HRESULT __stdcall WriteTangents(void * unused, CVertexBuffer * buffer, DWORD format, const MeshDescription * mesh);

void CopyRows(void * dest, const void * source, UINT rows, int stride);
ULONG ChangeProtection(LPVOID address, SIZE_T size, DWORD protect);
HRESULT __stdcall SetGraphicsObject(void * node, CMGameGL * graphics, CDrawFactory * com);
void __fastcall CopyGlyphColours(float * dest, const BYTE * indices, const float * table, int stride);
// The steps of the factory's Setup and Shutdown. Those with a number are empty in this build.
HRESULT __stdcall InitShadowLight(CDrawFactory * self);
HRESULT __stdcall InitDrawPart2(CDrawFactory * self);
HRESULT __stdcall InitDrawPart4(CDrawFactory * self);
HRESULT __stdcall InitDrawPart5(CDrawFactory * self);
HRESULT __stdcall InitDrawPart6(CDrawFactory * self);
HRESULT __stdcall InitDrawPart7(CDrawFactory * self);
HRESULT __stdcall InitDrawPart8(CDrawFactory * self);
void __stdcall ReleaseDrawPart2(CDrawFactory * self);
void __stdcall ReleaseDrawPart4(CDrawFactory * self);
void __stdcall ReleaseDrawPart5(CDrawFactory * self);
void __stdcall ReleaseDrawPart6(CDrawFactory * self);
void __stdcall ReleaseDrawPart7(CDrawFactory * self);
void __stdcall ReleaseDrawPart8(CDrawFactory * self);
void __stdcall ReleaseShadowShader(CDrawFactory * self);
HRESULT CreateShadowVolumeShader(CMGameGL * graphics);
void ReleaseShadowVolumeShader();

// The light that throws the shadows, in the space of the mesh; the storage is its place before the alignment
extern float * g_lightVector;
extern float g_lightVectorStorage[8];
#include "CVertexShader.hpp"
extern CVertexShader * g_shadowVolumeShader;
extern UINT g_mxcsr;
// For the shader of the shadow volumes: the second float is their length. Aligned, which gives
// CShaderShadowList::DrawShadowVolume its frame pointer.
extern __declspec(align(32)) float g_shadowLengthConstant[4];

// Free when it has no buffer
struct ShaderShadowEntry {
	CVertexBuffer * buffer;                 // 0x00
	DWORD primitiveKind;                                  // 0x04 bit 0: a strip
	float lastLength;                                 // 0x08 of the shadow volume drawn last
	DWORD unused_0x0C;
};

// The vertices of quads and shadow volumes, written in assembly
void __fastcall BuildQuads(float * dest, const float * source, float depth, float rhw, int count, float depthStep);
void __fastcall BuildCornerQuads(float * dest, const float * source, float depth, float rhw, int count, float depthStep);
void __fastcall BuildTriangleQuads(float * dest, const float * source, float depth, float rhw, int count, float depthStep);
void __fastcall BuildQuad(float * dest, const float * source, float depth, float rhw);
void __fastcall BuildCornerQuad(float * dest, const float * source, float depth, float rhw);
void __fastcall BuildTriangle(float * dest, const float * source, float depth, float rhw);
void __fastcall BuildTriangleQuad(float * dest, const float * source, float depth, float rhw);
void __fastcall ExtrudeVertices(float * dest, const float * source, int vertexCount);
void __fastcall MarkFacingTriangles(ShadowTriangle * triangles, UINT count);
void __fastcall SetLightVector(const float * vector, const float * matrix, float length);
// The vertices of the wide lines, written in assembly: of one point, whose number is selector, or of count points. table is
// texCoords.
void WriteWidePointX(float * dest, const float * source, UINT selector, const float * table, float width);
void WriteWidePointY(float * dest, const float * source, UINT selector, const float * table, float width);
void WriteWidePointAdvanceX(float * dest, const float * source, UINT selector, const float * table, float width);
void WriteWidePointAdvanceY(float * dest, const float * source, UINT selector, const float * table, float width);
void WriteWidePointsX(float * dest, const float * source, UINT count, int stride, const float * table, float width);
void WriteWidePointsY(float * dest, const float * source, UINT count, int stride, const float * table, float width);
void WriteWidePointsAdvanceX(float * dest, const float * source, UINT count, int stride, const float * table, float width);
void WriteWidePointsAdvanceY(float * dest, const float * source, UINT count, int stride, const float * table, float width);
void WriteWideSegments(float * dest, const float * source, UINT count, int stride, const float * table, float width);
void WriteWideSegmentsAdvance(float * dest, const float * source, UINT count, int stride, const float * table, float width);
// Each function has its constants for itself.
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
