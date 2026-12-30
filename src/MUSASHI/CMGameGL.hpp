/* JSRF Decompilation: MUSASHI/CMGameGL.hpp
The graphics object of MUSASHI, which the game calls through g_pMGameGLInterface. */

#ifndef CMGAMEGL_HPP
#define CMGAMEGL_HPP

#include <xtl.h>
#include "SGraphicsPerformanceCounters.hpp"
#include "MMatrix.hpp"
#include "MGLCLASS.hpp"

struct CMGameGLFont;
struct CGammaRamp;
struct MGLCaps;
struct CVertexBuffer;
struct CWrappedBuffer;
struct CVertexShader;
struct CSurface;
struct CDeviceLights;
struct CPixelShader;
struct TextureDesc;
struct ViewDesc;

// What the graphics object and the lights (CDeviceLights) have in common: the packing of a colour
struct CColourPacker {
	DWORD PackColour(D3DVECTOR4 * v);
	DWORD PackColourRGB(D3DVECTOR * v);
};

// What WrapBuffers makes a buffer from
struct WrapDescription {
	DWORD vertexMemory;
	DWORD format;
	UINT vertexCount;
	DWORD indexMemory;
	UINT indexCount;
	DWORD reserved;
};

// The faces SetCullMode leaves out; any value but the three is taken as eCULLMODE_CCW
enum eCULLMODE {
	eCULLMODE_NONE = 0,
	eCULLMODE_CCW  = 1,
	eCULLMODE_CW   = 2
};

// SetAddressMode, for all of a stage's coordinates
enum eADDRESSMODE {
	eADDRESSMODE_CLAMP  = 0,
	eADDRESSMODE_WRAP   = 1,
	eADDRESSMODE_MIRROR = 2,
	eADDRESSMODE_AXES   = 0x700  // the coordinates it is for, which aren't looked at
};

// setTextureOps: how a stage puts its texture on the colour it is given. The operations named after the colour let
// the alpha through.
enum eTEXTUREOP {
	eTEXTUREOP_DISABLE           = 0,
	eTEXTUREOP_MODULATECOLOUR    = 1,
	eTEXTUREOP_MODULATE          = 2,
	eTEXTUREOP_ADDCOLOUR         = 3,
	eTEXTUREOP_ADD               = 4,
	eTEXTUREOP_SELECTTEXTURE     = 5,
	eTEXTUREOP_BLENDTEXTUREALPHA = 6, // the colour alone
	eTEXTUREOP_BUMPENVMAP        = 7, // the colour alone
	eTEXTUREOP_BLENDFACTORCOLOUR = 8,
	eTEXTUREOP_BLENDFACTOR       = 9
};

// The part of a material SetMaterialPart and GetMaterialPart take
enum eMATERIALPART {
	eMATERIALPART_DIFFUSE     = 0x1,
	eMATERIALPART_SPECULAR    = 0x2,
	eMATERIALPART_AMBIENT     = 0x4,
	eMATERIALPART_EMISSIVE    = 0x8,
	eMATERIALPART_POWER       = 0x10,
	eMATERIALPART_PACKED      = 0x20, // all of it as a PackedMaterial
	eMATERIALPART_D3DMATERIAL = 0x100 // all of it as a D3DMATERIAL8
};

// StoreMaterial: what is given, and which slot takes it
enum eSTOREMATERIAL {
	eSTOREMATERIAL_FIND        = 0x1,   // one that has the same material, or a free one
	eSTOREMATERIAL_FINDCOLOURS = 0x2,   // the same, but only the diffuse and the specular colour are compared
	eSTOREMATERIAL_D3DMATERIAL = 0x100  // a D3DMATERIAL8, else a PackedMaterial
};

// SetFillMode
enum eFILLMODE {
	eFILLMODE_WIREFRAME = 0,
	eFILLMODE_SOLID     = 1,
	eFILLMODE_POINT     = 2
};

// SetStencilTestState: draw where the stencil is set, or where it isn't
enum eSTENCILTEST {
	eSTENCILTEST_SET   = 1,
	eSTENCILTEST_CLEAR = 2
};

// WaitForVBlank
enum eVBLANK {
	eVBLANK_BEGIN       = 0,
	eVBLANK_END         = 1,
	eVBLANK_NEXTPICTURE = 2  // the first line after the next one
};

// GetProperty
enum ePROPERTY {
	ePROPERTY_DIRECT3D       = 0,
	ePROPERTY_DEVICE         = 1,
	ePROPERTY_BACKBUFFER     = 2,
	ePROPERTY_DEPTHBUFFER    = 3,
	ePROPERTY_TEXTURE        = 4,
	ePROPERTY_LIGHT          = 5,  // the D3DLIGHT8 of the scene
	ePROPERTY_MATERIAL       = 6,  // the D3DMATERIAL8 in use
	ePROPERTY_LIGHTDIRECTION = 7,
	ePROPERTY_HALFVECTOR     = 8,
	ePROPERTY_LIGHTCOLOUR    = 9,
	ePROPERTY_AMBIENT        = 10,
	ePROPERTY_NEARZ          = 11,
	ePROPERTY_FARZ           = 12,
	ePROPERTY_FOCALLENGTH    = 13,
	ePROPERTY_FIELDOFVIEW    = 14
};

// ImportLibrary and ExportLibrary
enum eLIBRARY {
	eLIBRARY_GRAPHICS = 0,  // only to export
	eLIBRARY_MATH     = 1,
	eLIBRARY_MATRIX   = 2
};

// QueryCaps, by the member of D3DCAPS8 or the bit in it that answers; where it takes a value, what that is
enum eCAPS {
	eCAPS_DISPLAYMODE               = 0,     // the mode, as PackDisplayMode packs it
	eCAPS_FULLSCREENGAMMA           = 1,
	eCAPS_HWTRANSFORMANDLIGHT       = 2,
	eCAPS_NPATCHES                  = 3,
	eCAPS_DITHER                    = 4,
	eCAPS_FOGTABLE                  = 5,
	eCAPS_WBUFFER                   = 6,
	eCAPS_MASKZ                     = 7,
	eCAPS_ZCMP                      = 8,     // the test, D3DCMP_*
	eCAPS_SRCBLEND                  = 9,     // the factor, D3DBLEND_*
	eCAPS_DESTBLEND                 = 10,    // the same
	eCAPS_CULL                      = 11,    // eCULLMODE
	eCAPS_TEXTUREALPHA              = 12,
	eCAPS_CUBEMAP                   = 13,
	eCAPS_MIPMAP                    = 14,
	eCAPS_VOLUMEMAP                 = 15,
	eCAPS_MAGFLINEAR                = 16,
	eCAPS_MIPFPOINT                 = 17,
	eCAPS_MIPFLINEAR                = 18,
	eCAPS_TEXTUREADDRESS            = 19,    // eADDRESSMODE
	eCAPS_MAXTEXTUREWIDTH           = 20,
	eCAPS_MAXTEXTUREREPEAT          = 21,
	eCAPS_STENCILOP                 = 22,    // D3DSTENCILOP_*
	eCAPS_TEXTUREOP                 = 23,    // D3DTOP_*
	eCAPS_MAXSIMULTANEOUSTEXTURES   = 24,
	eCAPS_MAXACTIVELIGHTS           = 25,
	eCAPS_MAXVERTEXBLENDMATRICES    = 26,
	eCAPS_MAXVERTEXBLENDMATRIXINDEX = 27,
	eCAPS_MAXPRIMITIVECOUNT         = 28,
	eCAPS_MAXVERTEXINDEX            = 29,
	eCAPS_TWEENING                  = 30,
	eCAPS_POINTSIZE                 = 31,    // above 1
	eCAPS_MAXSTREAMS                = 32,
	eCAPS_MAXSTREAMSTRIDE           = 33,
	eCAPS_VERTEXSHADERVERSION       = 34,
	eCAPS_PIXELSHADERVERSION        = 35,
	eCAPS_PROJECTED                 = 36,
	eCAPS_MAXVOLUMEEXTENT           = 37,
	eCAPS_VOLUMETEXTUREADDRESS      = 38,    // eADDRESSMODE
	eCAPS_VOLUMEMAGFLINEAR          = 39,
	eCAPS_VOLUMEMIPFPOINT           = 40,
	eCAPS_VOLUMEMIPFLINEAR          = 41,
	eCAPS_DIRECTIONALLIGHTS         = 42,
	eCAPS_POSITIONALLIGHTS          = 43,
	eCAPS_MATERIALSOURCE7           = 44,
	eCAPS_TEXGEN                    = 45,
	eCAPS_TEXTUREFILTER             = 46     // as SetTextureFilter takes it
};

// Where the data is that a shader, a font or the glyphs of a text are loaded from
enum eLOAD {
	eLOAD_MEMORY      = 1,
	eLOAD_FILE        = 2,     // of that name
	eLOAD_HANDLE      = 4,     // an open file; only glyphs
	eLOAD_STREAMSMASK = 0xF00  // of a vertex shader: the number of its streams, 0 for one
};

// CreateBuffers
enum eBUFFERFLAG {
	eBUFFERFLAG_DYNAMIC      = 0x1,
	eBUFFERFLAG_POINTS       = 0x8,
	eBUFFERFLAG_UNUSED_0x100 = 0x100  // the game asks for it, and nothing looks at it
};

// A bit of a vertex shader's format beside Direct3D's: the last blend weight is four bytes (D3DVSDT_PBYTE4)
enum eVERTEXFORMAT {
	eVERTEXFORMAT_LASTBETAPBYTE4 = 0x1000
};

struct CMGameGL : CColourPacker {
	SGraphicsPerformanceCounters   perfCounters;           // 0x04
	UINT                           cumulativeTriangleCount; // 0x1C
	float                          perfFreq;               // 0x20
	D3DSurface *                   backBuffer;             // 0x24
	D3DSurface *                   depthStencil;           // 0x28
	DWORD                          window;                 // 0x2C
	int                            viewportWidth;          // 0x30
	int                            viewportHeight;         // 0x34
	DWORD                          backBufferFormat;       // 0x38
	DWORD                          depthStencilFormat;     // 0x3C
	float                          nearZ;                  // 0x40
	float                          farZ;                   // 0x44
	int                            fieldOfView;            // 0x48
	float                          depthBias;              // 0x4C
	float                          focalLength;            // 0x50 half the width of the viewport over halfFovTangent
	float                          halfFovTangent;         // 0x54 of half the field of view
	float                          depthScale;             // 0x58 farZ / (farZ - nearZ)
	float                          inverseFarZ;            // 0x5C
	float                          pixelAspect;            // 0x60 the vertical scale of a pixel over the horizontal one
	float * *                      m_lplpMMatrixCurrentMatrix; // 0x64 the world matrix is *m_lplpMMatrixCurrentMatrix
	DWORD                          vertexStride;           // 0x68 of the vertices that DrawTriangleStrip and its like take
	int                            renderTargetIndex;      // 0x6C
	RECT                           viewportCorners;        // 0x70
	BOOL                           includeStencilForClearing; // 0x80
	DWORD                          maxStreams;             // 0x84 1 at least
	DWORD                          pointSizeSupported;     // 0x88
	DWORD                          vertexShadersSupported; // 0x8C
	DWORD                          pixelShadersSupported;  // 0x90
	DWORD                          indexedVertexBlendSupported; // 0x94
	DWORD                          bumpMapSupported;       // 0x98
	DWORD                          volumeTextureSupported; // 0x9C
	DWORD                          projectedTextureSupported; // 0xA0
	DWORD                          tableFogSupported;      // 0xA4
	MGLCLASS                       savedParams;            // 0xA8 as given to Initialize or SetDisplayMode
	ULONG                          refCnt;                 // 0xE0

	CMGameGL() throw();
	~CMGameGL() {}

	virtual HRESULT __stdcall QueryInterface(REFIID riid, void * * ppvObject);
	virtual ULONG   __stdcall AddRef();
	virtual ULONG   __stdcall Release();
	virtual MGLCaps * __stdcall getCapabilities(DWORD unused);
	virtual void    __stdcall FreeCapabilities(void * allocation);
	virtual UINT    __stdcall QueryCaps(D3DCAPS8 * caps, UINT query, UINT value);
	virtual HRESULT __stdcall Initialize(MGLCLASS * params);
	virtual HRESULT __stdcall ImportLibrary(UINT which, void * library);
	virtual void *  __stdcall ExportLibrary(UINT which);
	virtual DWORD   __stdcall GetProperty(UINT type, void * outOrIndex);
	virtual HRESULT __stdcall SetDisplayMode(MGLCLASS * params, BOOL recreate);
	virtual UINT    __stdcall getPerfCounters(SGraphicsPerformanceCounters * out);
	virtual void    __stdcall WaitForVBlank(UINT mode);
	virtual BOOL    __stdcall isTextureFormatSupported(UINT index);
	virtual HRESULT __stdcall LoadTexture(UINT slot, TextureDesc * desc);
	virtual void    __stdcall FreeTextures(int index);
	virtual UINT    __stdcall StoreMaterial(UINT index, void * data, UINT flags);
	virtual HRESULT __stdcall FreeMaterials(int index);
	virtual int     __stdcall setMaterial(UINT index);
	virtual HRESULT __stdcall SetLight(D3DVECTOR * direction, D3DCOLOR colour);
	virtual HRESULT __stdcall setLightDirection(D3DVECTOR * direction);
	virtual HRESULT __stdcall setLightColour(D3DCOLOR colour);
	virtual void    __stdcall setAmbient(D3DCOLOR colour);
	virtual HRESULT __stdcall ComputeVertexLighting(DWORD * out, D3DVECTOR * position, D3DVECTOR * normal, DWORD * colours);
	virtual void    __stdcall setClearColour(D3DCOLOR colour);
	virtual HRESULT __stdcall clear(DWORD flags);
	virtual UINT    __stdcall getTransform(UINT type, D3DMATRIX * out, BOOL transposed);
	virtual UINT    __stdcall setTransform(UINT type, D3DMATRIX * matrix);
	virtual UINT    __stdcall setWorldTransform(UINT index, D3DMATRIX * matrix);
	virtual UINT    __stdcall setTextureTransform(UINT index, D3DMATRIX * matrix);
	virtual HRESULT __stdcall setViewport(D3DRECT * region);
	virtual HRESULT __stdcall SetProjection(int angle, float nearZ, float farZ);
	virtual HRESULT __stdcall SetViewDesc(ViewDesc * desc);
	virtual HRESULT __stdcall SetDepthBias(float value);
	virtual float   __stdcall ProjectDepth(float z);
	virtual float   __stdcall ProjectRhw(float z);
	virtual void    __stdcall ProjectToScreen(float * out, D3DVECTOR * v);
	virtual void    __stdcall UnprojectFromScreen(D3DVECTOR * out, float * position, float depth);
	virtual UINT    __stdcall PointVisibility(D3DVECTOR4 * point);
	virtual UINT    __stdcall SphereVisibility(Sphere * sphere);
	virtual UINT    __stdcall WorldPointVisibility(D3DVECTOR4 * point);
	virtual UINT    __stdcall WorldSphereVisibility(Sphere * sphere);
	virtual HRESULT __stdcall setRenderTargetFromArray(int index);
	virtual HRESULT __stdcall GetRenderTargetIndex(int * out);
	virtual HRESULT      __stdcall BeginScene();
	virtual HRESULT      __stdcall EndScene();
	virtual HRESULT __stdcall swapDefault();
	virtual HRESULT __stdcall SetVertexShader(DWORD shader, DWORD stride);
	virtual HRESULT __stdcall DrawTriangleStrip(PVOID vertices, UINT vertexCount);
	virtual HRESULT __stdcall DrawTriangleList(PVOID vertices, UINT vertexCount);
	virtual HRESULT __stdcall DrawIndexedTriangleList(PVOID vertices, DWORD unused, PVOID indices, UINT indexCount);
	virtual HRESULT __stdcall DrawLineStrip(PVOID vertices, UINT vertexCount);
	virtual HRESULT __stdcall DrawLineList(PVOID vertices, UINT vertexCount);
	virtual HRESULT __stdcall DrawPoints(PVOID vertices, UINT vertexCount);
	virtual HRESULT __stdcall CreateBuffers(DWORD format, UINT vertexCount, UINT indexCount, DWORD flags,
			struct CVertexBuffer * * out);
	virtual HRESULT __stdcall CreateVertexShader(DWORD declaration, DWORD * function, DWORD mode, CVertexShader * * out);
	virtual HRESULT __stdcall CreatePixelShader(DWORD * data, int mode, struct CPixelShader * * out);
	virtual HRESULT __stdcall CreateLights(UINT count, CDeviceLights * * out);
	virtual HRESULT __stdcall CreateSurface(UINT width, UINT height, DWORD format, int type, CSurface * * out);
	virtual HRESULT __stdcall NotSupportedPair(DWORD a, DWORD b);
	virtual HRESULT __stdcall CreateGammaRamp(CGammaRamp * * out);
	virtual HRESULT __stdcall CreateFont(int index, char * fontPath, int mode, CMGameGLFont * * out);
	virtual HRESULT __stdcall setRenderState(int state, DWORD val);
	virtual HRESULT __stdcall getRenderState(int state, DWORD * out);
	virtual HRESULT __stdcall SetFillMode(int mode);
	virtual HRESULT __stdcall SetSmoothShading(BOOL value);
	virtual HRESULT __stdcall SetCullMode(int mode);
	virtual HRESULT __stdcall SetDitherEnable(DWORD value);
	virtual HRESULT __stdcall setSpecularEnable(BOOL value);
	virtual HRESULT __stdcall SetEdgeAntiAlias(DWORD value);
	virtual HRESULT __stdcall IgnoreSetting(DWORD unused);
	virtual HRESULT __stdcall setLighting(BOOL value);
	virtual HRESULT __stdcall SetColorVertex(DWORD value);
	virtual HRESULT __stdcall setAlphaBlendEnabled(BOOL value);
	virtual HRESULT __stdcall SetBlendFunc(DWORD src, DWORD dst);
	virtual HRESULT __stdcall SetTextureFactor(DWORD factor);
	virtual HRESULT __stdcall SetDepthWriteEnable(DWORD value);
	virtual HRESULT __stdcall SetDepthFunc(DWORD value);
	virtual HRESULT __stdcall setFogEnable(BOOL value);
	virtual HRESULT __stdcall SetFogColour(D3DCOLOR colour);
	virtual HRESULT __stdcall SetFogTable(DWORD start, DWORD end, float density);
	virtual HRESULT __stdcall setTextureByIndex(UINT stage, int index);
	virtual HRESULT __stdcall setTextureOps(UINT stage, DWORD setting);
	virtual HRESULT __stdcall setTexCoordIndex(DWORD stage, DWORD value);
	virtual HRESULT __stdcall SetTexCoordGen(DWORD stage, DWORD value);
	virtual HRESULT __stdcall SetAddressMode(UINT stage, UINT value);
	virtual HRESULT __stdcall SetTextureFilter(UINT stage, UINT value);
	virtual HRESULT __stdcall SetMipFilterPoint(UINT stage, BOOL value);
	virtual HRESULT __stdcall SetMipFilterLinear(UINT stage, BOOL value);
	virtual HRESULT __stdcall SetVertexBlend(int value);
	virtual HRESULT __stdcall NotSupported(DWORD unused);
	virtual HRESULT __stdcall NotSupportedAlt(DWORD unused);
	virtual HRESULT __stdcall SetNormalizeNormals(DWORD value);
	virtual HRESULT __stdcall SetBumpEnvMatrix(DWORD stage, DWORD * matrix);
	virtual HRESULT __stdcall setStencilEnable(BOOL value);
	virtual HRESULT __stdcall setStencilSettings(DWORD pass, DWORD func, DWORD ref);
	virtual HRESULT __stdcall SetShadowColour(DWORD packed);
	virtual HRESULT __stdcall setReverseCull(DWORD value);
	virtual HRESULT __stdcall DrawScreenQuad(RECT * rect);
	virtual HRESULT __stdcall SetStencilIncrementState();
	virtual HRESULT __stdcall SetStencilDecrementState();
	virtual HRESULT __stdcall EnableStencil();
	virtual HRESULT __stdcall DisableStencil();
	virtual HRESULT __stdcall SetStencilReplaceState();
	virtual HRESULT __stdcall SetStencilTestState(int mode);
	virtual HRESULT __stdcall SetLineWidth(DWORD value);
	virtual HRESULT __stdcall EnablePointSprites(float pointSize);
	virtual HRESULT __stdcall DisablePointSprites();
	virtual HRESULT __stdcall NotSupportedNoArgs();
	virtual HRESULT __stdcall NotSupportedNoArgsAlt();
	virtual HRESULT __stdcall SetMaterialPart(int index, UINT what, UINT data);
	virtual HRESULT __stdcall GetMaterialPart(int index, UINT what, DWORD * out);
	virtual HRESULT __stdcall SetTextureState(DWORD stage, int type, DWORD value);
	virtual HRESULT __stdcall SetAlphaTestEnable(DWORD value);
	virtual HRESULT __stdcall setMipMapLODBias(UINT stage, float value);
	virtual HRESULT __stdcall EnableLight(BOOL enable);
	virtual UINT    __stdcall TextureDataSize(TextureDesc * desc);
	virtual HRESULT __stdcall setShaderConstantMode(DWORD mode);
	virtual HRESULT __stdcall WrapBuffers(WrapDescription * desc, struct CWrappedBuffer * * out);
	virtual HRESULT __stdcall SwapBuffers(UINT * out, DWORD unused);
	virtual void    __stdcall swapFinish();

	DWORD   ResetSelectedShader(MGLCLASS * params);
	void    ClearVertexShaderHandle();
	HRESULT ChooseTextureFormats(DWORD slot, TextureDesc * desc, int * memoryFormat, int * surfaceFormat);
	void    FreeTexture(UINT index);
	HRESULT ResetLighting(void * unused);
	void    ClearLight();
	void    ClearDefaultViewport();                                        // empty in this build
	HRESULT FreeMaterial(UINT index);
	HRESULT AllocMaterials(MGLCLASS * params);
	HRESULT ResetShadowColour(MGLCLASS * params);
	HRESULT SaveGammaRamp(MGLCLASS * params);
	void    UpdateViewVolume();
	HRESULT UpdateProjection();
	void    SetDefaultViewport(MGLCLASS * params);
	void    ClearDefaultState();

	DWORD FormatFromIndex(DWORD format, BOOL linear);
	BOOL  IsLinearFormat(DWORD format);
	UINT  IndexFromFormat(DWORD format);
	BOOL  IsVolumeTexture(UINT index);
	void  GetTransposedCurrentMatrix(float * out);
	HRESULT AddResource(void * object);
	HRESULT RemoveResource(void * object);
	HRESULT ReleaseDevice();
	void  calculatePerformance();
	void  resetPerfCounters();

	void FreeTextureArrays();
	void FreeMaterialSlots();
	HRESULT InitializeLibraries(MGLCLASS * params);
	HRESULT AllocTextureArrays(MGLCLASS * params, DWORD format);
	HRESULT StoreParams(MGLCLASS * params);
	HRESULT AllocResourceTable(MGLCLASS * params);
	void ReleaseResources();
	int FindDisplayFormat(MGLCLASS * params);
	int FindDepthFormat(MGLCLASS * params, DWORD format, BOOL * stencil);
	HRESULT CreateOrResetDevice(MGLCLASS * params, BOOL create);
	HRESULT SetDefaultState(MGLCLASS * params);
};

extern CMGameGL * g_pMGameGLInterface;

#endif
