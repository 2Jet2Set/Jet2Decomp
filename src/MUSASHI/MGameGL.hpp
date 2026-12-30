/* JSRF Decompilation: MUSASHI/MGameGL.hpp
What the files of the graphics object share: the state of the device and the objects that CMGameGL makes. The callers in the
game include CMGameGL.hpp alone.
*/

#ifndef MGAMEGL_HPP
#define MGAMEGL_HPP

#include <string.h>
#include <stdlib.h>
#include <xtl.h>
#include <xgraphics.h>
#include <stddef.h>
#include "MMatrix.hpp"
#include "MeshDescription.hpp"
#include "Memory.hpp"

// The viewport and the projection, for SetViewDesc
struct ViewDesc {
	D3DRECT region;     // 0x00
	int     angle;      // 0x10 the field of view
	float   nearZ;      // 0x14
	float   farZ;       // 0x18
};

// D3DMATERIAL8 is aligned to 16 bytes here
struct MaterialSlot {
	D3DMATERIAL8 material;
	DWORD        inUse;
	DWORD        unused_0x48[2];
};

// The operations of a stage, which setTextureOps takes as well as an eTEXTUREOP
struct TextureOpSetting {
	DWORD colorArg1;
	DWORD colorArg2;
	DWORD colorOp;
	DWORD alphaArg1;
	DWORD alphaArg2;
	DWORD alphaOp;
};

// A depth buffer that is tiled
struct TiledSurface {
	D3DSurface * surface;
	UINT         size;   // the width and the height
	UINT         format;
	UINT         refCount;
};

// The formats of a texture, as isTextureFormatSupported counts them and as the low bits of TextureDesc::flags have them.
// The compressed ones are made from the first six.
enum eTEXTUREFORMAT {
	eTEXTUREFORMAT_X1R5G5B5 = 1,
	eTEXTUREFORMAT_R5G6B5   = 2,
	eTEXTUREFORMAT_A1R5G5B5 = 3,
	eTEXTUREFORMAT_A4R4G4B4 = 4,
	eTEXTUREFORMAT_X8R8G8B8 = 5,
	eTEXTUREFORMAT_A8R8G8B8 = 6,
	eTEXTUREFORMAT_DXT1     = 7,
	eTEXTUREFORMAT_DXT2     = 8,
	eTEXTUREFORMAT_DXT3     = 9,
	eTEXTUREFORMAT_DXT4     = 10,
	eTEXTUREFORMAT_DXT5     = 11,
	eTEXTUREFORMAT_V8U8     = 12,
	eTEXTUREFORMAT_L6V5U5   = 13,
	eTEXTUREFORMAT_L8       = 15
};

// The rest of TextureDesc::flags
enum eTEXTURE {
	eTEXTURE_FORMATMASK   = 0xF,
	eTEXTURE_TYPEMASK     = 0xFFFF00,
	eTEXTURE_DXT1         = 0x100,      // DXT2 when the format has an alpha of more than a bit
	eTEXTURE_DXT2         = 0x200,
	eTEXTURE_LEVELS       = 0x400,      // the description has the number of levels
	eTEXTURE_EMPTY        = 0x800,      // nothing is loaded
	eTEXTURE_RENDERTARGET = 0x1000,
	eTEXTURE_BUMPMAP      = 0x4000,
	eTEXTURE_VOLUME       = 0x8000,
	eTEXTURE_SWIZZLED     = 0x10000,    // the given texels are swizzled already
	eTEXTURE_LINEAR       = 0x20000,    // the texture isn't swizzled
	eTEXTURE_DXT3         = 0x40000,
	eTEXTURE_DXT4         = 0x80000,
	eTEXTURE_DXT5         = 0x100000,
	eTEXTURE_COMPRESSED   = eTEXTURE_DXT1 | eTEXTURE_DXT2 | eTEXTURE_DXT3 | eTEXTURE_DXT4 | eTEXTURE_DXT5,

	eTEXTURE_SOURCEMASK   = 0xF000000,  // what is 0 when linear texels are in memory
	eTEXTURE_DEVICELAYOUT = 0x1000000,  // they are as the device has them
	eTEXTURE_FILE         = 0x2000000,  // they are in the file
	eTEXTURE_TOMEMORY     = 0x3000000   // the levels are written to memory
};

// What a texture is made from
struct TextureDesc {
	void * data;      // 0x00 the pixels, or the handle of a file
	union {
		struct {
			WORD width;   // 0x04
			WORD height;  // 0x06 the depth of a volume texture
		};
		DWORD dimensions; // 0x04 both
	};
	DWORD  flags;     // 0x08 an eTEXTUREFORMAT and eTEXTURE_*
	UINT   levels;    // 0x0C
};

// Where a copy into or out of the swizzled layout of a texture is: for each axis the bits that it takes in the address, and
// its part of the current address
struct SwizzleCursor {
	UINT width;    // 0x00
	UINT height;   // 0x04
	UINT depth;    // 0x08
	UINT maskX;    // 0x0C
	UINT maskY;    // 0x10
	UINT maskZ;    // 0x14
	UINT curX;     // 0x18
	UINT curY;     // 0x1C
	UINT curZ;     // 0x20

	SwizzleCursor(UINT width, UINT height, UINT depth);
};

// The light of the scene and what follows from it
struct SceneLighting {
	D3DLIGHT8     light;            // 0x00
	D3DVECTOR4    direction;        // 0x68 a constant of the shaders, as is the next
	D3DVECTOR4    halfVector;       // 0x78
	D3DCOLORVALUE diffuse;          // 0x88
	D3DVECTOR4    ambient;          // 0x98
};

extern BYTE           g_textureFormatSupported[22];       // 16 used
extern int            g_linearFormatPairs[7][2];      // a swizzled format and the linear one
extern D3DTexture * * g_textures;
extern D3DSurface * * g_depthSurfaces;
extern UINT           g_textureCount;
extern TiledSurface   g_tiles[8];
extern MaterialSlot * g_materialSlots;
extern UINT           g_materialSlotCount;
extern D3DCAPS8       g_caps;
extern IDirect3DDevice8 * g_device;
extern IDirect3D8 *      g_direct3D;
extern D3DCOLOR       g_clearColour;
extern DWORD          g_selectedShader;                 // the vertex shader set last
extern DWORD          g_currentShader;                 // the one the device has
extern SceneLighting  g_sceneLighting;
extern D3DMATERIAL8 * g_material;
extern D3DVECTOR4     g_shadowColour;
extern BOOL           g_reverseCull;
extern char           g_buf[256];             // the text that the font prints
extern D3DGAMMARAMP * g_savedGammaRamp;
extern D3DVIEWPORT8   g_viewport;
extern float          g_viewportScaleX;
extern float          g_viewportCentreX;
extern float          g_viewportScaleY;
extern float          g_viewportCentreY;
extern D3DMATRIX      g_projectionMatrix;
extern float          g_viewNearZ;
extern float          g_viewFarZ;
extern D3DMATRIX      g_projectionBuffer;           // the projection matrix while it is made
// A secant and a slope for each side of the view
extern float          g_viewVolume[4][2];
extern __declspec(align(32)) Sphere g_viewSphere; // of WorldSphereVisibility, in view space
extern __declspec(align(32)) D3DVECTOR4 g_viewPoint; // of WorldPointVisibility, in view space

struct CMGameGL;
struct MGLCLASS;
struct MGLCaps;
struct CMGameGLFont;
struct TextureDesc;

#include "SGraphicsPerformanceCounters.hpp"

struct CGammaRamp;
struct CVertexShader;
struct CSurface;
struct CDeviceLights;

#include "CMGameGL.hpp"

extern CMGameGL * g_gameGL;

HRESULT __stdcall MGameGLCreate(CMGameGL * * out);

void __fastcall unsetTexture(CMGameGL * self);

float      __fastcall vDot(D3DVECTOR * u, D3DVECTOR * v);
void       __fastcall vNormalized(D3DVECTOR * out, D3DVECTOR * v);
D3DVECTOR * __fastcall elementMul(D3DVECTOR * out, D3DVECTOR * u, D3DVECTOR * v);
void       __fastcall ElementMulAdd(float * out, float * a, float * b, float * c);
void       __fastcall UnpackColourRGBScaled(D3DVECTOR * out, DWORD packed);
void       __fastcall UnpackColourRGB(D3DVECTOR * out, UINT packed);
void       __fastcall UnpackColour(D3DVECTOR4 * out, UINT packed);
float      __cdecl FSat(float x, float min, float max);
int        __cdecl tint(float x);
int        __fastcall clamp(int x, int min, int max);

inline DWORD ReadFromFile(HANDLE hFile, void * lpBuffer, DWORD nNumberOfBytesToRead) {
	DWORD read = 0;
	ReadFile(hFile, lpBuffer, nNumberOfBytesToRead, &read, NULL);
	return read;
}

inline void FlushAndCloseFile(HANDLE hFile) {
	FlushFileBuffers(hFile);
	CloseHandle(hFile);
}

#include "CVertexBuffer.hpp"

// Buffers in memory that the caller has made
struct CWrappedBuffer : CBufferBase {
	CWrappedBuffer(CMGameGL * graphics) {
		if (graphics != NULL) {
			g_perfCounters = &graphics->perfCounters;
		}
	}
	~CWrappedBuffer();

	virtual HRESULT __stdcall QueryInterface(REFIID riid, void * * ppvObject);
	virtual ULONG   __stdcall Release();
	HRESULT WrapBuffers(WrapDescription * desc);
};

extern const IID IID_CMGameGL;
extern const IID IID_CVertexShader;
extern const IID IID_CWrappedBuffer;
extern const IID IID_CVertexBuffer;

#include "CVertexShader.hpp"

#include "CMGameGLFont.hpp"

#include "CGammaRamp.hpp"

void __cdecl RestoreGammaRamp();

extern const IID IID_CBackBuffer;
extern const IID IID_CTextureSurface;
extern const IID IID_CImageSurface;

// A light of the device; its number there is its place in the table plus 1
struct LightSlot {
	BOOL      enabled;  // 0x00
	UINT      index;    // 0x04
	D3DLIGHT8 light;    // 0x08 Type 0 when the place is free
};
extern LightSlot * * g_pointLightList;   // the enabled point lights, NULL behind the last
extern LightSlot *   g_lightTable;
extern UINT              g_lightTableCount;

// GetLightProperty and SetLightProperty
enum eLIGHTPROPERTY {
	eLIGHTPROPERTY_ALL         = -1,  // a LightDesc without its flags
	eLIGHTPROPERTY_COLOURS     = 1,   // the diffuse and the specular one
	eLIGHTPROPERTY_POSITION    = 2,
	eLIGHTPROPERTY_RANGE       = 3,
	eLIGHTPROPERTY_ATTENUATION = 4,
	eLIGHTPROPERTY_DIRECTION   = 5
};

// LightDesc::flags
enum eLIGHT { eLIGHT_DIRECTIONAL = 0x100 };  // else a point light

// What a light is set from
struct LightDesc {
	DWORD     diffuse;    // 0x00
	DWORD     specular;   // 0x04
	D3DVECTOR position;   // 0x08 the direction of a directional light
	float     range;      // 0x14
	float     attenuation; // 0x18 at the range, which gives Attenuation2
	DWORD     flags;      // 0x1C eLIGHT_*
};

struct CDeviceLights : CColourPacker {
	ULONG         refCount;     // 0x04

	CDeviceLights() : refCount(0) {}
	~CDeviceLights() {}

	virtual HRESULT __stdcall QueryInterface(REFIID riid, void * * ppvObject);
	virtual ULONG   __stdcall AddRef();
	virtual ULONG   __stdcall Release();
	virtual HRESULT __stdcall SetLightFromDesc(UINT index, LightDesc * desc, BOOL enable);
	virtual HRESULT __stdcall FreeLights(int index);
	virtual HRESULT __stdcall SetLightProperty(UINT index, UINT what, DWORD data);
	virtual HRESULT __stdcall GetLightProperty(UINT index, UINT what, DWORD * out);
	virtual HRESULT __stdcall SetLightsEnabled(int index, BOOL enable);
	virtual HRESULT __stdcall TransformLights(int index);
	virtual int     __stdcall ListEnabledPointLights();
	virtual int     __stdcall UpdateLightsForSphere(Sphere * sphere);
	virtual int     __stdcall EnableListedLights();
	HRESULT __stdcall FreeLight(UINT index);
	void    __stdcall SetLightEnabled(UINT index, BOOL enable);
	HRESULT __stdcall AllocLightTable(UINT count);
};

#include "CPixelShader.hpp"
#include "MMath.hpp"

extern const IID IID_CPixelShader;
extern const IID IID_CDeviceLights;

float __cdecl ReciprocalEstimate(float x);
void __fastcall TransformVertex(D3DVECTOR * out, D3DVECTOR * v);
float __fastcall Cos(int x);
float __fastcall Tan(int x);
int   __cdecl ATan(float x, float y);
UINT  __fastcall ClassifySphere(Sphere * sphere);
UINT  __fastcall IsPointInView(D3DVECTOR4 * point);
void  __fastcall transpose(D3DMATRIX * mat);

HRESULT __stdcall SwizzleTexels2D(SwizzleCursor * state, BYTE * dst, BYTE * src, int bpp);
HRESULT __stdcall SwizzleTexelsVolume(SwizzleCursor * state, BYTE * dst, BYTE * src, int bpp);
HRESULT __stdcall UnswizzleTexels(SwizzleCursor * swizzler, BYTE * dest, BYTE * src, int bpp);

#endif
