// CompileFlags: /Ogityb1 /GF /GX /Gz /Gy
// Pch: precomp.hpp
/* Copyright (C) Microsoft Corporation. All Rights Reserved.
   Textures and their levels. */
#include "precomp.hpp"

namespace D3D {

// Address: 0x0018E5D0
// Status: matching
extern "C"
void WINAPI D3DTexture_GetLevelDesc
(
    D3DTexture *pTexture,
    UINT Level,
    D3DSURFACE_DESC *pDesc
)
{
    COUNT_API(API_D3DTEXTURE_GETLEVELDESC);

    D3D::PixelJar::Get2DSurfaceDesc(pTexture,
                           Level,
                           pDesc);
}

// Address: 0x0018E5E0
// Status: matching
extern "C"
HRESULT WINAPI D3DTexture_GetSurfaceLevel
(
    D3DTexture *pTexture,
    UINT Level,
    D3DSurface **ppSurfaceLevel
)
{
    COUNT_API(API_D3DTEXTURE_GETSURFACELEVEL);

    BYTE *pbData;
    DWORD RowPitch, SlicePitch;
    DWORD Format, Size;

    // Find the memory for our texture.
    PixelJar::FindSurfaceWithinTexture(pTexture,
                                       D3DCUBEMAP_FACE_POSITIVE_X,
                                       Level,
                                       &pbData,
                                       &RowPitch,
                                       &SlicePitch,
                                       &Format,
                                       &Size);

    // Allocate the surface.
    return CreateSurfaceOfTexture(Format,
                                  Size,
                                  pTexture,
                                  pbData,
                                  ppSurfaceLevel);
}

// Address: 0x0018E630
// Status: matching
extern "C"
void WINAPI D3DTexture_LockRect
(
    D3DTexture *pTexture,
    UINT Level,
    D3DLOCKED_RECT *pLockedRect,
    CONST RECT *pRect,
    DWORD Flags
)
{
    COUNT_API(API_D3DTEXTURE_LOCKRECT);

    // This code is shared between normal textures and cube maps.
    D3D::PixelJar::Lock2DSurface(pTexture,
                        D3DCUBEMAP_FACE_POSITIVE_X,
                        Level,
                        pLockedRect,
                        pRect,
                        Flags);
}

// Address: 0x0018E660
// Status: matching
extern "C"
void WINAPI D3DVolumeTexture_LockBox
(
    D3DVolumeTexture *pTexture,
    UINT Level,
    D3DLOCKED_BOX *pLockedVolume,
    CONST D3DBOX *pBox,
    DWORD Flags
)
{
    COUNT_API(API_D3DVOLUMETEXURE_LOCKBOX);

    D3D::PixelJar::Lock3DSurface(pTexture,
                        Level,
                        pLockedVolume,
                        pBox,
                        Flags);
}

// Address: 0x0018E670
// Status: matching
HRESULT CreateTexture
(
    DWORD Width,
    DWORD Height,
    DWORD Depth,
    DWORD Levels,
    DWORD Usage,
    D3DFORMAT D3DFormat,
    bool isCubeMap,
    bool isVolumeTexture,
    D3DBaseTexture **ppTexture
)
{
    D3DBaseTexture *pTexture;
    void *pData;

    // Assume failure.
    *ppTexture = NULL;

    // Get the format, size and memory size of the texture.
    DWORD MemorySize;
    DWORD Format;
    DWORD Size;

    MemorySize = PixelJar::EncodeFormat(Width,
                                        Height,
                                        Depth,
                                        Levels,
                                        D3DFormat,
                                        0,
                                        isCubeMap,
                                        isVolumeTexture,
                                        &Format,
                                        &Size);

    if (Usage & D3DUSAGE_BORDERSOURCE_TEXTURE)
    {
        Format &= ~D3DFORMAT_BORDERSOURCE_COLOR;
    }

    // Allocate the memory for the header.
    pTexture = (D3DBaseTexture *)MemAlloc(sizeof(D3DBaseTexture));

    if (!pTexture)
    {
        return E_OUTOFMEMORY;
    }

    // Allocate the memory for the texture data.
    pData = AllocateContiguousMemory(MemorySize,
                                     D3DTEXTURE_ALIGNMENT);

    if (!pData)
    {
        MemFree(pTexture);
        return E_OUTOFMEMORY;
    }

    // Fill in its fields.  We just whack them in instead of going through a
    // helper.
    pTexture->Common  = /* initial refcount */ 1 | D3DCOMMON_TYPE_TEXTURE | D3DCOMMON_VIDEOMEMORY | D3DCOMMON_D3DCREATED;
    pTexture->Data    = GetGPUAddress(pData);
    pTexture->Format  = Format;
    pTexture->Size    = Size;
    pTexture->Lock    = 0;

    *ppTexture = pTexture;

    return S_OK;
}

}
