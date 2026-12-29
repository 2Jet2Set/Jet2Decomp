/* Pixel formats, and what a pixel container's format and size words say. */
#ifndef D3D_PIXELJAR_HPP
#define D3D_PIXELJAR_HPP

// g_TextureFormat: what a format is, by its D3DFMT number; the bits a pixel takes are their own number
#define FMT_SWIZZLED        0x01
#define FMT_LINEAR          0x02
#define FMT_4BPP            0x04
#define FMT_8BPP            0x08
#define FMT_16BPP           0x10
#define FMT_32BPP           0x20
#define FMT_BITSPERPIXEL    0x3c
#define FMT_DEPTHBUFFER     0x40
#define FMT_RENDERTARGET    0x80

namespace D3D {

D3DCONST BYTE g_TextureFormat[] =
{
    FMT_8BPP  |                    FMT_SWIZZLED,  // 0x00 D3DFMT_L8
    FMT_8BPP  |                    FMT_SWIZZLED,  // 0x01 D3DFMT_AL8
    FMT_16BPP |                    FMT_SWIZZLED,  // 0x02 D3DFMT_A1R5G5B5
    FMT_16BPP | FMT_RENDERTARGET | FMT_SWIZZLED,  // 0x03 D3DFMT_X1R5G5B5
    FMT_16BPP |                    FMT_SWIZZLED,  // 0x04 D3DFMT_A4R4G4B4
    FMT_16BPP | FMT_RENDERTARGET | FMT_SWIZZLED,  // 0x05 D3DFMT_R5G6B5
    FMT_32BPP | FMT_RENDERTARGET | FMT_SWIZZLED,  // 0x06 D3DFMT_A8R8G8B8
    FMT_32BPP | FMT_RENDERTARGET | FMT_SWIZZLED,  // 0x07 D3DFMT_X8R8G8B8/D3DFMT_X8L8V8U8
    0,                                            // 0x08
    0,                                            // 0x09
    0,                                            // 0x0A
    FMT_8BPP  |                    FMT_SWIZZLED,  // 0x0B D3DFMT_P8
    FMT_4BPP,                                     // 0x0C D3DFMT_DXT1
    0,                                            // 0x0D
    FMT_8BPP,                                     // 0x0E D3DFMT_DXT2/D3DFMT_DXT3
    FMT_8BPP,                                     // 0x0F D3DFMT_DXT4/D3DFMT_DXT5
    FMT_16BPP |                    FMT_LINEAR,    // 0x10 D3DFMT_LIN_A1R5G5B5
    FMT_16BPP | FMT_RENDERTARGET | FMT_LINEAR,    // 0x11 D3DFMT_LIN_R5G6B5
    FMT_32BPP | FMT_RENDERTARGET | FMT_LINEAR,    // 0x12 D3DFMT_LIN_A8R8G8B8
    FMT_8BPP  | FMT_RENDERTARGET | FMT_LINEAR,    // 0x13 D3DFMT_LIN_L8
    0,                                            // 0x14
    0,                                            // 0x15
    FMT_16BPP |                    FMT_LINEAR,    // 0x16 D3DFMT_LIN_R8B8
    FMT_16BPP | FMT_RENDERTARGET | FMT_LINEAR,    // 0x17 D3DFMT_LIN_G8B8
    0,                                            // 0x18
    FMT_8BPP  |                    FMT_SWIZZLED,  // 0x19 D3DFMT_A8
    FMT_16BPP |                    FMT_SWIZZLED,  // 0x1A D3DFMT_A8L8
    FMT_8BPP  |                    FMT_LINEAR,    // 0x1B D3DFMT_LIN_AL8
    FMT_16BPP | FMT_RENDERTARGET | FMT_LINEAR,    // 0x1C D3DFMT_LIN_X1R5G5B5
    FMT_16BPP |                    FMT_LINEAR,    // 0x1D D3DFMT_LIN_A4R4G4B4
    FMT_32BPP | FMT_RENDERTARGET | FMT_LINEAR,    // 0x1E D3DFMT_LIN_X8R8G8B8
    FMT_8BPP  |                    FMT_LINEAR,    // 0x1F D3DFMT_LIN_A8
    FMT_16BPP |                    FMT_LINEAR,    // 0x20 D3DFMT_LIN_A8L8
    0,                                            // 0x21
    0,                                            // 0x22
    0,                                            // 0x23
    FMT_16BPP,                                    // 0x24 D3DFMT_UYVY
    FMT_16BPP,                                    // 0x25 D3DFMT_YUY2
    0,                                            // 0x26
    FMT_16BPP |                    FMT_SWIZZLED,  // 0x27 D3DFMT_R6G5B5/D3DFMT_L6V5U5
    FMT_16BPP |                    FMT_SWIZZLED,  // 0x28 D3DFMT_G8B8/D3DFMT_V8U8
    FMT_16BPP |                    FMT_SWIZZLED,  // 0x29 D3DFMT_R8B8
    FMT_32BPP | FMT_DEPTHBUFFER |  FMT_SWIZZLED,  // 0x2A D3DFMT_D24S8
    FMT_32BPP | FMT_DEPTHBUFFER |  FMT_SWIZZLED,  // 0x2B D3DFMT_F24S8
    FMT_16BPP | FMT_DEPTHBUFFER |  FMT_SWIZZLED,  // 0x2C D3DFMT_D16_LOCKABLE/D3DFMT_D16
    FMT_16BPP | FMT_DEPTHBUFFER |  FMT_SWIZZLED,  // 0x2D D3DFMT_F16
    FMT_32BPP | FMT_DEPTHBUFFER |  FMT_LINEAR,    // 0x2E D3DFMT_LIN_D24S8
    FMT_32BPP | FMT_DEPTHBUFFER |  FMT_LINEAR,    // 0x2F D3DFMT_LIN_F24S8
    FMT_16BPP | FMT_DEPTHBUFFER |  FMT_LINEAR,    // 0x30 D3DFMT_LIN_D16
    FMT_16BPP | FMT_DEPTHBUFFER |  FMT_LINEAR,    // 0x31 D3DFMT_LIN_F16
    FMT_16BPP |                    FMT_SWIZZLED,  // 0x32 D3DFMT_L16
    FMT_32BPP |                    FMT_SWIZZLED,  // 0x33 D3DFMT_V16U16
    0,                                            // 0x34
    FMT_16BPP |                    FMT_LINEAR,    // 0x35 D3DFMT_LIN_L16
    0,                                            // 0x36
    FMT_16BPP |                    FMT_LINEAR,    // 0x37 D3DFMT_LIN_R6G5B5
    FMT_16BPP |                    FMT_SWIZZLED,  // 0x38 D3DFMT_R5G5B5A1
    FMT_16BPP |                    FMT_SWIZZLED,  // 0x39 D3DFMT_R4G4B4A4
    FMT_32BPP |                    FMT_SWIZZLED,  // 0x3A D3DFMT_A8B8G8R8/D3DFMT_Q8W8V8U8
    FMT_32BPP |                    FMT_SWIZZLED,  // 0x3B D3DFMT_B8G8R8A8
    FMT_32BPP |                    FMT_SWIZZLED,  // 0x3C D3DFMT_R8G8B8A8
    FMT_16BPP |                    FMT_LINEAR,    // 0x3D D3DFMT_LIN_R5G5B5A1
    FMT_16BPP |                    FMT_LINEAR,    // 0x3E D3DFMT_LIN_R4G4B4A4
    FMT_32BPP |                    FMT_LINEAR,    // 0x3F D3DFMT_LIN_A8B8G8R8
    FMT_32BPP |                    FMT_LINEAR,    // 0x40 D3DFMT_LIN_B8G8R8A8
    FMT_32BPP |                    FMT_LINEAR,    // 0x41 D3DFMT_LIN_R8G8B8A8
};

D3DCONST DWORD g_TilePitches[] =
{
    0x0200,
    0x0300,
    0x0400,
    0x0500,
    0x0600,
    0x0700,
    0x0800,
    0x0A00,
    0x0C00,
    0x0E00,
    0x1000,
    0x1400,
    0x1800,
    0x1C00,
    0x2000,
    0x2800,
    0x3000,
    0x3800,
    0x4000,
    0x5000,
    0x6000,
    0x7000,
    0x8000,
    0xA000,
    0xC000,
    0xE000,
};

DWORD D3DFASTCALL Log2(DWORD Value);
D3DFORMAT WINAPI MapToLinearD3DFORMAT(D3DFORMAT Format);
bool WINAPI IsCompressedD3DFORMAT(DWORD Format);
DWORD WINAPI VideoBitsPerPixelOfD3DFORMAT(DWORD Format);
DWORD WINAPI CalcTilePitch(DWORD Width, D3DFORMAT D3DFormat);

inline DWORD BitsPerPixelOfD3DFORMAT(DWORD Format)
{
    return g_TextureFormat[Format] & FMT_BITSPERPIXEL;
}

inline BOOL IsSwizzledD3DFORMAT(D3DFORMAT Format)
{
    return g_TextureFormat[Format] & FMT_SWIZZLED;
}

inline BOOL IsValidRenderTargetD3DFORMAT(DWORD Format)
{
    return g_TextureFormat[Format] & FMT_RENDERTARGET;
}

inline BOOL IsValidDepthBufferD3DFORMAT(DWORD Format)
{
    return g_TextureFormat[Format] & FMT_DEPTHBUFFER;
}

// A compressed texture's smallest level is a block, 4 texels wide.
inline DWORD MinimumTextureSizeOfD3DFORMAT(DWORD Format)
{
    return IsCompressedD3DFORMAT(Format) ? 2 : 0;
}

inline DWORD CalcPitch(DWORD Width, DWORD TexelSize)
{
    return (Width * TexelSize / 8 + D3DTEXTURE_PITCH_ALIGNMENT - 1) & ~(D3DTEXTURE_PITCH_ALIGNMENT - 1);
}

namespace PixelJar {

DWORD WINAPI GetPitch(D3DPixelContainer *pPixels);
DWORD WINAPI GetSlice(D3DPixelContainer *pPixels);
DWORD WINAPI GetSurfaceFormat(D3DPixelContainer *pRenderTarget, D3DPixelContainer *pZBuffer);
void WINAPI GetDepthBufferScale(D3DPixelContainer *pPixels, float *pScale);
void WINAPI GetSize(D3DPixelContainer *pPixels, DWORD Level, DWORD *pWidth, DWORD *pHeight, DWORD *pDepth,
                    DWORD *pRowPitch, DWORD *pSlicePitch);
void WINAPI Get2DSurfaceDesc(D3DPixelContainer *pPixels, UINT Level, D3DSURFACE_DESC *pDesc);
void WINAPI FindSurfaceWithinTexture(D3DPixelContainer *pPixels, D3DCUBEMAP_FACES FaceType, UINT Level,
                                     BYTE **ppbData, DWORD *pRowPitch, DWORD *pSlicePitch, DWORD *pFormat,
                                     DWORD *pSize);
void WINAPI Lock2DSurface(D3DPixelContainer *pPixels, D3DCUBEMAP_FACES FaceType, UINT Level,
                          D3DLOCKED_RECT *pLockedRect, CONST RECT *pRect, DWORD Flags);
void WINAPI Lock3DSurface(D3DPixelContainer *pPixels, UINT Level, D3DLOCKED_BOX *pLockedVolume, CONST D3DBOX *pBox,
                          DWORD Flags);
DWORD WINAPI EncodeFormat(DWORD Width, DWORD Height, DWORD Depth, DWORD Levels, D3DFORMAT D3DFormat, DWORD Usage,
                          bool isCubeMap, bool isVolumeTexture, DWORD *pFormat, DWORD *pSize);

// A surface in the common word's type may be a level of a texture.
inline bool IsSurface(D3DResource *pResource)
{
    return (pResource->Common & D3DCOMMON_TYPE_MASK) == D3DCOMMON_TYPE_SURFACE;
}

inline D3DBaseTexture *GetParent(D3DResource *pResource)
{
    if (IsSurface(pResource))
    {
        return ((D3DSurface *)pResource)->Parent;
    }

    return NULL;
}

inline D3DFORMAT GetFormat(D3DPixelContainer *p)
{
    return (D3DFORMAT)((p->Format & D3DFORMAT_FORMAT_MASK) >> D3DFORMAT_FORMAT_SHIFT);
}

inline DWORD GetLogWidth(D3DPixelContainer *p)
{
    return (p->Format & D3DFORMAT_USIZE_MASK) >> D3DFORMAT_USIZE_SHIFT;
}

inline DWORD GetLogHeight(D3DPixelContainer *p)
{
    return (p->Format & D3DFORMAT_VSIZE_MASK) >> D3DFORMAT_VSIZE_SHIFT;
}

inline DWORD GetLogDepth(D3DPixelContainer *p)
{
    return (p->Format & D3DFORMAT_PSIZE_MASK) >> D3DFORMAT_PSIZE_SHIFT;
}

inline DWORD GetMipmapLevelCount(D3DPixelContainer *p)
{
    return (p->Format & D3DFORMAT_MIPMAP_MASK) >> D3DFORMAT_MIPMAP_SHIFT;
}

inline DWORD GetBitsPerPixel(D3DPixelContainer *p)
{
    return BitsPerPixelOfD3DFORMAT(GetFormat(p));
}

__forceinline DWORD PitchFromSize(DWORD Size)
{
    return (((Size & D3DSIZE_PITCH_MASK) >> D3DSIZE_PITCH_SHIFT) + 1) * D3DTEXTURE_PITCH_ALIGNMENT;
}

inline DWORD GetLinearPitch(D3DPixelContainer *p)
{
    return PitchFromSize(p->Size);
}

inline DWORD GetLinearWidth(D3DPixelContainer *p)
{
    return (p->Size & D3DSIZE_WIDTH_MASK) + 1;
}

inline DWORD GetLinearHeight(D3DPixelContainer *p)
{
    return ((p->Size & D3DSIZE_HEIGHT_MASK) >> D3DSIZE_HEIGHT_SHIFT) + 1;
}

// A swizzled texture has its size in the format word alone, and the size word is 0.
__forceinline DWORD GetWidth(D3DPixelContainer *p)
{
    DWORD Size = p->Size;

    if (!Size)
    {
        return (1 << GetLogWidth(p));
    }
    else
    {
        return GetLinearWidth(p);
    }
}

__forceinline DWORD GetHeight(D3DPixelContainer *p)
{
    DWORD Size = p->Size;

    if (!Size)
    {
        return (1 << GetLogHeight(p));
    }
    else
    {
        return GetLinearHeight(p);
    }
}

}

}

#endif
