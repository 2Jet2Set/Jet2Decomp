// Pch: precomp.hpp
/* Pixel formats and texture layout. */
#include "precomp.hpp"
#define AGP_FRAME_BUFFER_HIGH_NIBBLE 0xF0000000

namespace D3D {
__forceinline bool __stdcall IsCompressedD3DFORMAT(DWORD Format);
// Address: 0x00192B10
// Status: matching
DWORD __fastcall Log2(DWORD Value)
{
    __asm {
        mov ecx, [Value]
        bsf eax, ecx
    }
}

// Address: 0x00192B20
// Status: matching
D3DFORMAT __stdcall MapToLinearD3DFORMAT(
    D3DFORMAT Format
    )
{
    switch (Format)
    {
    case D3DFMT_A8R8G8B8:
        Format = D3DFMT_LIN_A8R8G8B8;
        break;

    case D3DFMT_X8R8G8B8:
        Format = D3DFMT_LIN_X8R8G8B8;
        break;

    case D3DFMT_R5G6B5:
        Format = D3DFMT_LIN_R5G6B5;
        break;

    case D3DFMT_X1R5G5B5:
        Format = D3DFMT_LIN_X1R5G5B5;
        break;

    case D3DFMT_A1R5G5B5:
        Format = D3DFMT_LIN_A1R5G5B5;
        break;

    case D3DFMT_D16:
        Format = D3DFMT_LIN_D16;
        break;

    case D3DFMT_D24S8:
        Format = D3DFMT_LIN_D24S8;
        break;

    case D3DFMT_F16:
        Format = D3DFMT_LIN_F16;
        break;

    case D3DFMT_F24S8:
        Format = D3DFMT_LIN_F24S8;
        break;
    }

    return Format;
}

// Address: 0x00192BE0
// Status: matching
__forceinline bool __stdcall IsCompressedD3DFORMAT(
    DWORD Format
    )
{
    bool retval = false;

    switch(Format)
    {
    case D3DFMT_DXT1:
    case D3DFMT_DXT2:  // DXT3
    case D3DFMT_DXT4:  // DXT4
        retval = true;
        break;
    }

    return retval;
}

// Address: 0x00192C00
// Status: matching
DWORD __stdcall VideoBitsPerPixelOfD3DFORMAT(
    DWORD Format
    )
{
    DWORD bitsPerPixel;

    if ((Format == D3DFMT_X1R5G5B5) || (Format == D3DFMT_LIN_X1R5G5B5))
    {
        bitsPerPixel = 15;
    }
    else
    {
        bitsPerPixel = BitsPerPixelOfD3DFORMAT(Format);
    }

    return bitsPerPixel;
}

// Address: 0x00192C30
// Status: matching
DWORD __stdcall CalcTilePitch(
    DWORD Width,
    D3DFORMAT D3DFormat
    )
{
    DWORD Pitch, i;

    Pitch = CalcPitch(Width, BitsPerPixelOfD3DFORMAT(D3DFormat));

    for (i = 0; i < ARRAYSIZE(g_TilePitches); i++)
    {
        if (Pitch <= g_TilePitches[i])
        {
            Pitch = g_TilePitches[i];
            break;
        }
    }

    return Pitch;
}

namespace PixelJar {
// Address: 0x00192C70
// Status: matching
DWORD __stdcall GetSurfaceFormat(
        D3DPixelContainer *pRenderTarget,
        D3DPixelContainer *pZBuffer // Can be NULL
        )
    {
        DWORD Format;
        bool Swizzled;

        switch(GetFormat(pRenderTarget))
        {
        case D3DFMT_A8R8G8B8:
            Format = NV097_SET_SURFACE_FORMAT_COLOR_LE_A8R8G8B8;
            Swizzled = TRUE;
            break;

        case D3DFMT_LIN_A8R8G8B8:
            Format = NV097_SET_SURFACE_FORMAT_COLOR_LE_A8R8G8B8;
            Swizzled = FALSE;
            break;

        case D3DFMT_X8R8G8B8:
            Format = NV097_SET_SURFACE_FORMAT_COLOR_LE_X8R8G8B8_O8R8G8B8;
            Swizzled = TRUE;
            break;

        case D3DFMT_LIN_X8R8G8B8:
            Format = NV097_SET_SURFACE_FORMAT_COLOR_LE_X8R8G8B8_O8R8G8B8;
            Swizzled = FALSE;
            break;

        case D3DFMT_R5G6B5:
            Format = NV097_SET_SURFACE_FORMAT_COLOR_LE_R5G6B5;
            Swizzled = TRUE;
            break;

        case D3DFMT_LIN_R5G6B5:
            Format = NV097_SET_SURFACE_FORMAT_COLOR_LE_R5G6B5;
            Swizzled = FALSE;
            break;

        case D3DFMT_X1R5G5B5:
            Format = NV097_SET_SURFACE_FORMAT_COLOR_LE_X1R5G5B5_O1R5G5B5;
            Swizzled = TRUE;
            break;

        case D3DFMT_LIN_X1R5G5B5:
            Format = NV097_SET_SURFACE_FORMAT_COLOR_LE_X1R5G5B5_O1R5G5B5;
            Swizzled = FALSE;
            break;

        case D3DFMT_LIN_L8:
            Format = NV097_SET_SURFACE_FORMAT_COLOR_LE_B8;
            Swizzled = FALSE;
            break;

        case D3DFMT_LIN_G8B8:
            Format = NV097_SET_SURFACE_FORMAT_COLOR_LE_G8B8;
            Swizzled = FALSE;
            break;

        default:
            NODEFAULT("Unexpected format\n");
            break;
        }

        if (Swizzled)
        {
            Format |= NV097_SET_SURFACE_FORMAT_TYPE_SWIZZLE
                    | (PixelJar::GetLogWidth(pRenderTarget) << 16)
                    | (PixelJar::GetLogHeight(pRenderTarget) << 24);
        }
        else
        {
            Format |= NV097_SET_SURFACE_FORMAT_TYPE_PITCH;
        }

        if (pZBuffer)
        {
            switch(GetFormat(pZBuffer))
            {
            case D3DFMT_D16:
            case D3DFMT_F16:
            case D3DFMT_LIN_D16:
            case D3DFMT_LIN_F16:
                Format |= NV097_SET_SURFACE_FORMAT_ZETA_Z16;
                break;

            case D3DFMT_D24S8:
            case D3DFMT_F24S8:
            case D3DFMT_LIN_D24S8:
            case D3DFMT_LIN_F24S8:
                Format |= NV097_SET_SURFACE_FORMAT_ZETA_Z24S8;
                break;
            }
        }

        // If the ZBuffer is not set then the bpp of the zbuffer must be
        // set to be the same as the render target, even though this value
        // will never be used.
        //
        else if (GetBitsPerPixel(pRenderTarget) == 32)
        {
            Format |= NV097_SET_SURFACE_FORMAT_ZETA_Z24S8;
        }
        else
        {
            Format |= NV097_SET_SURFACE_FORMAT_ZETA_Z16;
        }

        return Format;
    }

// Address: 0x00192D90
// Status: matching
void __stdcall GetDepthBufferScale(
        D3DPixelContainer *pPixels,
        float *pScale
        )
    {
        ASSERT(IsValidDepthBufferD3DFORMAT(GetFormat(pPixels)));

        switch(GetFormat(pPixels))
        {
        case D3DFMT_D16:
        case D3DFMT_LIN_D16:
            *pScale = (float)D3DZ_MAX_D16;
            break;

        case D3DFMT_D24S8:
        case D3DFMT_LIN_D24S8:
            *pScale = (float)D3DZ_MAX_D24S8;
            break;

        case D3DFMT_F16:
        case D3DFMT_LIN_F16:
            *pScale = (float)D3DZ_MAX_F16;
            break;

        case D3DFMT_F24S8:
        case D3DFMT_LIN_F24S8:
            *pScale = (float)D3DZ_MAX_F24S8;
            break;

        default:
            NODEFAULT("PixelJar::GetDepthBufferScale - unknown depth buffer format\n");
        }
    }

// Address: 0x00192E00
// Status: matching
void __stdcall GetSize(
        D3DPixelContainer *pPixels,
        DWORD Level,
        DWORD *pWidth,
        DWORD *pHeight,
        DWORD *pDepth,
        DWORD *pPitch,
        DWORD *pSlice
        )
    {
        DWORD Size = pPixels->Size;

        if (DBG_CHECK(Level >= PixelJar::GetMipmapLevelCount(pPixels)))
        {
            DXGRIP("PixelJar::GetSize - invalid mipmap level.");
        }

        if (!Size)
        {
            long LogWidth = GetLogWidth(pPixels) - Level;
            long LogHeight = GetLogHeight(pPixels) - Level;
            long LogDepth = GetLogDepth(pPixels) - Level;

            DWORD BitsPerPixel = GetBitsPerPixel(pPixels);

            *pHeight = 1 << (LogHeight > 0 ? LogHeight : 0);
            *pDepth = 1 << (LogDepth > 0 ? LogDepth : 0);
            *pWidth = 1 << (LogWidth > 0 ? LogWidth : 0);

            long LogMin = (long)MinimumTextureSizeOfD3DFORMAT(GetFormat(pPixels));

            DWORD Width = 1 << (max(LogMin, LogWidth));
            DWORD Height = 1 << (max(LogMin, LogHeight));

            switch(GetFormat(pPixels))
            {
            case D3DFMT_DXT1:
                *pPitch = Width * 2;
                break;

            case D3DFMT_DXT2:
            case D3DFMT_DXT4:
                *pPitch = Width * 4;
                break;

            default:
                *pPitch = Width * BitsPerPixel / 8;
            }

            *pSlice = Width * Height * BitsPerPixel / 8;
        }
        else
        {
            *pWidth = (Size & D3DSIZE_WIDTH_MASK) + 1;
            *pHeight = ((Size & D3DSIZE_HEIGHT_MASK) >> D3DSIZE_HEIGHT_SHIFT) + 1;
            *pDepth = 1;
            *pPitch = PitchFromSize(Size);
            *pSlice = *pPitch * *pHeight;
        }
    }

// Fills in the description of a 2D surface (does not set the usage bits for
// anything but level 0 render targets and depth buffers).
// Address: 0x00192F50
// Status: matching
void __stdcall Get2DSurfaceDesc(
        D3DPixelContainer *pPixels,
        UINT Level,
        D3DSURFACE_DESC *pDesc
        )
    {
        pDesc->Format = GetFormat(pPixels);
        pDesc->Type = D3DResource_GetType(pPixels);
        pDesc->Usage = 0;

        if (Level == 0)
        {
            if (g_TextureFormat[GetFormat(pPixels)] & FMT_RENDERTARGET)
            {
                pDesc->Usage = D3DUSAGE_RENDERTARGET;
            }
            else if (g_TextureFormat[GetFormat(pPixels)] & FMT_DEPTHBUFFER)
            {
                pDesc->Usage = D3DUSAGE_DEPTHSTENCIL;
            }
        }

        // Only the active back buffer is multisampled.
        if (pPixels->Data == g_pDevice->m_pFrameBuffer[0]->Data)
        {
            pDesc->MultiSampleType = g_pDevice->m_MultiSampleType;
        }
        else
        {
            pDesc->MultiSampleType = D3DMULTISAMPLE_NONE;
        }

        DWORD Width, Height, Depth, Pitch, Slice;

        GetSize(pPixels, Level, &Width, &Height, &Depth, &Pitch, &Slice);

        pDesc->Width = Width;
        pDesc->Height = Height;
        pDesc->Size = Slice;
    }

// Address: 0x00193010
// Status: matching
void __stdcall FindSurfaceWithinTexture(
        D3DPixelContainer *pPixels,
        D3DCUBEMAP_FACES FaceType,
        UINT Level,
        BYTE **ppbData,
        DWORD *pRowPitch,
        DWORD *pSlicePitch,
        DWORD *pFormat,
        DWORD *pSize
        )
    {
        BYTE *pbData = (BYTE *)GetDataFromResource(pPixels);

        // Figure out exactly the data we want to lock.
        DWORD TexelSize = GetBitsPerPixel(pPixels);
        DWORD RowPitch, SlicePitch;

        DWORD Size = pPixels->Size;

        // Power-of-2
        if (!Size)
        {
            DWORD TextureLogWidth = GetLogWidth(pPixels);
            DWORD TextureLogHeight = GetLogHeight(pPixels);
            DWORD TextureLogDepth = GetLogDepth(pPixels);

            DWORD LogMin = MinimumTextureSizeOfD3DFORMAT(GetFormat(pPixels));

            // Map to the right face.
            if (FaceType != D3DCUBEMAP_FACE_POSITIVE_X)
            {
                // Decode the size of each face.
                DWORD cLevels = GetMipmapLevelCount(pPixels);
                DWORD LogWidth = TextureLogWidth;
                DWORD LogHeight = TextureLogHeight;
                DWORD LogDepth = TextureLogDepth;

                DWORD FaceSize = 0;

                for (; cLevels; cLevels--)
                {
                    FaceSize += (1 << (max(LogWidth, LogMin) + max(LogHeight, LogMin))) * TexelSize / 8;

                    if (LogWidth > 0)
                    {
                        LogWidth--;
                    }

                    if (LogHeight > 0)
                    {
                        LogHeight--;
                    }

                    if (LogDepth > 0)
                    {
                        LogDepth--;
                    }
                }

                // Align the size.
                FaceSize = (FaceSize + D3DTEXTURE_CUBEFACE_ALIGNMENT - 1) & ~(D3DTEXTURE_CUBEFACE_ALIGNMENT - 1);

                // Move to the correct face.
                pbData += FaceSize * FaceType;
            }

            // Map to the right level.
            if (Level)
            {
                DWORD cLevels = Level;
                DWORD LogSize;

                for (; cLevels; cLevels--)
                {
                    LogSize = max(TextureLogWidth, LogMin) + max(TextureLogHeight, LogMin) + TextureLogDepth;

                    pbData += (1 << LogSize) * TexelSize / 8;

                    if (TextureLogWidth > 0)
                    {
                        TextureLogWidth--;
                    }

                    if (TextureLogHeight > 0)
                    {
                        TextureLogHeight--;
                    }

                    if (TextureLogDepth > 0)
                    {
                        TextureLogDepth--;
                    }
                }
            }

            // Munge the format to reflect the new size.
            DWORD Format = pPixels->Format & ~(D3DFORMAT_USIZE_MASK | D3DFORMAT_VSIZE_MASK | D3DFORMAT_PSIZE_MASK);

            Format |= TextureLogWidth << D3DFORMAT_USIZE_SHIFT;
            Format |= TextureLogHeight << D3DFORMAT_VSIZE_SHIFT;
            Format |= TextureLogDepth << D3DFORMAT_PSIZE_SHIFT;

            TextureLogWidth = max(TextureLogWidth, LogMin);
            TextureLogHeight = max(TextureLogHeight, LogMin);

            switch(GetFormat(pPixels))
            {
            case D3DFMT_DXT1:
                RowPitch = (1 << TextureLogWidth) * 2;
                break;

            case D3DFMT_DXT2:
            case D3DFMT_DXT4:
                RowPitch = (1 << TextureLogWidth) * 4;
                break;

            default:
                RowPitch = (1 << TextureLogWidth) * TexelSize / 8;
            }

            SlicePitch = (1 << (TextureLogWidth + TextureLogHeight)) * TexelSize / 8;

            *pFormat = Format;
            *pSize = pPixels->Size;
        }

        // Non power-of-2.
        else
        {
            DWORD TextureWidth = (Size & D3DSIZE_WIDTH_MASK) + 1;
            DWORD TextureHeight = ((Size & D3DSIZE_HEIGHT_MASK) >> D3DSIZE_HEIGHT_SHIFT) + 1;
            DWORD Pitch = PitchFromSize(Size);

            RowPitch = Pitch;
            SlicePitch = RowPitch * TextureHeight;

            *pFormat = pPixels->Format;
            *pSize = pPixels->Size;
        }

        //
        // Return the results.
        //

        *ppbData = pbData;
        *pRowPitch = RowPitch;
        *pSlicePitch = SlicePitch;
    }

// Locks a 2D surface of a texture, optionally offset to a sub-rectangle.
// LockSurface is inlined.
// Address: 0x00193240
// Status: matching
void __stdcall Lock2DSurface(
        D3DPixelContainer *pPixels,
        D3DCUBEMAP_FACES FaceType,
        UINT Level,
        D3DLOCKED_RECT *pLockedRect,
        CONST RECT *pRect,
        DWORD Flags
        )
    {
        DWORD RowPitch;
        DWORD SlicePitch;

        BYTE *pbData;

        if (!(Flags & D3DLOCK_NOOVERWRITE))
        {
            BlockOnResource(pPixels);
        }

        DWORD Format, Size;

        FindSurfaceWithinTexture(pPixels,
                                 FaceType,
                                 Level,
                                 &pbData,
                                 &RowPitch,
                                 &SlicePitch,
                                 &Format,
                                 &Size);

        if (Flags & D3DLOCK_TILED)
        {
            pbData = (BYTE*) (((DWORD) pbData & ~0xF0000000)
                              | AGP_FRAME_BUFFER_HIGH_NIBBLE);
        }

        if (pRect)
        {
            DWORD TexelSize = GetBitsPerPixel(pPixels);

            pbData += pRect->top * RowPitch + pRect->left * TexelSize / 8;
        }

        pLockedRect->Pitch = RowPitch;
        pLockedRect->pBits = pbData;
    }

// Locks a volume texture level, optionally offset to a sub-box.
// Address: 0x001932E0
// Status: matching
void __stdcall Lock3DSurface(
        D3DPixelContainer *pPixels,
        UINT Level,
        D3DLOCKED_BOX *pLockedVolume,
        CONST D3DBOX *pBox,
        DWORD Flags
        )
    {
        DWORD RowPitch;
        DWORD SlicePitch;

        BYTE *pbData;

        if (!(Flags & D3DLOCK_NOOVERWRITE))
        {
            BlockOnResource(pPixels);
        }

        DWORD Format, Size;

        FindSurfaceWithinTexture(pPixels,
                                 D3DCUBEMAP_FACE_POSITIVE_X,
                                 Level,
                                 &pbData,
                                 &RowPitch,
                                 &SlicePitch,
                                 &Format,
                                 &Size);

        if (Flags & D3DLOCK_TILED)
        {
            pbData = (BYTE*) (((DWORD) pbData & ~0xF0000000)
                              | AGP_FRAME_BUFFER_HIGH_NIBBLE);
        }

        if (pBox)
        {
            DWORD TexelSize = GetBitsPerPixel(pPixels);

            pbData += pBox->Front * SlicePitch + pBox->Top * RowPitch + pBox->Left * TexelSize / 8;
        }

        pLockedVolume->RowPitch = RowPitch;
        pLockedVolume->SlicePitch = SlicePitch;
        pLockedVolume->pBits = pbData;
    }

// Address: 0x00193380
// Status: matching
DWORD __stdcall EncodeFormat(
        DWORD Width,
        DWORD Height,
        DWORD Depth,
        DWORD Levels,
        D3DFORMAT D3DFormat,
        DWORD Pitch,
        bool isCubeMap,
        bool isVolume,
        DWORD *pFormat,
        DWORD *pSize
        )
    {
        if (DBG_CHECK(TRUE))
        {
            if (!Width || !Height || !Depth)
            {
                DXGRIP("PixelJar::EncodeFormat - All texture dimensions must be at least 1 texel.");
            }

            if (IsSwizzledD3DFORMAT(D3DFormat) || IsCompressedD3DFORMAT(D3DFormat))
            {
                if (Depth > 1)
                {
                    if (Width > 512)
                    {
                        DXGRIP("PixelJar::EncodeFormat - Volume texture width is larger than the 512 texel maximum.");
                    }

                    if (Height > 512)
                    {
                        DXGRIP("PixelJar::EncodeFormat - Volume texture height is larger than the 512 texel maximum.");
                    }

                    if (Depth > 512)
                    {
                        DXGRIP("PixelJar::EncodeFormat - Volume texture depth is larger than the 512 texel maximum.");
                    }

                    if (isCubeMap)
                    {
                        DXGRIP("PixelJar::EncodeFormat - Volume textures cannot be cube mapped.");
                    }

                    if (IsValidDepthBufferD3DFORMAT(D3DFormat))
                    {
                        DXGRIP("PixelJar::EncodeFormat - Volume textures cannot have a depth format.");
                    }
                }
                else
                {
                    if (Width > 4096)
                    {
                        DXGRIP("PixelJar::EncodeFormat - Texture width is larger than the 4096 texel maximum.");
                    }

                    if (Height > 4096)
                    {
                        DXGRIP("PixelJar::EncodeFormat - Texture height is larger than the 4096 texel maximum.");
                    }
                }

                if ((Width & (Width - 1)) || (Height & (Height - 1)) || (Depth & (Depth - 1)))
                {
                    DXGRIP("PixelJar::EncodeFormat - Each dimension of a swizzled texture must be a power of 2.");
                }

                if (Levels > 16)
                {
                    DXGRIP("PixelJar::EncodeFormat - Texture mipmap level count is larger than the 16 level maximum.");
                }

                if (isCubeMap && IsValidDepthBufferD3DFORMAT(D3DFormat))
                {
                    DXGRIP("PixelJar::EncodeFormat - Depth format textures cannot be cube mapped.");
                }

                if (isCubeMap && Width != Height)
                {
                    DXGRIP("PixelJar::EncodeFormat - Cube maps must be square (width == height).");
                }
            }
            else
            {
                if (Depth != 1)
                {
                    DXGRIP("PixelJar::EncodeFormat - Non swizzled and non compressed textures cannot be a volume texture.");
                }

                if (Width > 4096)
                {
                    DXGRIP("PixelJar::EncodeFormat - Texture width is larger than the 4096 texel maximum.");
                }

                if (Height > 4096)
                {
                    DXGRIP("PixelJar::EncodeFormat - Texture height is larger than the 4096 texel maximum.");
                }

                if (Levels > 1)
                {
                    DXGRIP("PixelJar::EncodeFormat - Non swizzled and non compressed textures cannot be mip mapped.");
                }

                if (isCubeMap)
                {
                    DXGRIP("PixelJar::EncodeFormat - Non swizzled and non compressed textures cannot be cube mapped.");
                }
            }
        }

        DWORD Size = 0;
        DWORD TexelSize = BitsPerPixelOfD3DFORMAT(D3DFormat);

        DWORD LogWidth;
        DWORD LogHeight;
        DWORD LogDepth;
        DWORD SizeWidth;
        DWORD SizeHeight;

        // Swizzed and compressed textures are always power-of-2.  Linear textures are always
        // treated a non power-of-2.
        //
        if (IsSwizzledD3DFORMAT(D3DFormat) || IsCompressedD3DFORMAT(D3DFormat))
        {
            LogWidth = Log2(Width);
            LogHeight = Log2(Height);
            LogDepth = Log2(Depth);
            SizeWidth = 0;
            SizeHeight = 0;

            DWORD LogMin = MinimumTextureSizeOfD3DFORMAT(D3DFormat);

            if (Levels == 0)
            {
                Levels = max(LogWidth, max(LogHeight, LogDepth)) + 1;
            }
            else if (DBG_CHECK(Levels > max(LogWidth, max(LogHeight, LogDepth)) + 1))
            {
                DXGRIP("PixelJar::EncodeFormat - too many mip levels were specified for this texture.");
            }

            // Figure out the total size of the texture.
            DWORD CurrentLevel;
            DWORD CurrentWidth = LogWidth;
            DWORD CurrentHeight = LogHeight;
            DWORD CurrentDepth = LogDepth;
            DWORD LogSize;

            for (CurrentLevel = Levels; CurrentLevel; CurrentLevel--)
            {
                LogSize = max(CurrentWidth, LogMin) + max(CurrentHeight, LogMin) + CurrentDepth;

                Size += (1 << LogSize) * TexelSize / 8;

                if (CurrentWidth > 0)
                {
                    CurrentWidth--;
                }

                if (CurrentHeight > 0)
                {
                    CurrentHeight--;
                }

                if (CurrentDepth > 0)
                {
                    CurrentDepth--;
                }
            }

            if (isCubeMap)
            {
                Size = (Size + D3DTEXTURE_CUBEFACE_ALIGNMENT - 1)
                         & ~(D3DTEXTURE_CUBEFACE_ALIGNMENT - 1);

                Size *= 6;
            }
        }

        // Non Power-of-2 texture.
        else
        {
            // What should these be set to for one of these?
            LogWidth = LogHeight = LogDepth = 0;

            // Just set the level appropriately.  We don't support mipmaps on non-swizzled
            // textures so just set it to 1.
            //
            if (Levels == 0)
            {
                Levels = 1;
            }

            if (Pitch == 0)
            {
                Pitch = CalcPitch(Width, TexelSize);
            }

            SizeWidth = Width;
            SizeHeight = Height;

            Size = Pitch * Height;
        }

        // Build the format.
        *pFormat =    (isCubeMap ? 0x00000004 : 0)
                    | (isVolume ? 3 : 2) << D3DFORMAT_DIMENSION_SHIFT
                    | D3DFormat << D3DFORMAT_FORMAT_SHIFT
                    | Levels << D3DFORMAT_MIPMAP_SHIFT
                    | LogWidth << D3DFORMAT_USIZE_SHIFT
                    | LogHeight << D3DFORMAT_VSIZE_SHIFT
                    | LogDepth << D3DFORMAT_PSIZE_SHIFT
                    | D3DFORMAT_DMACHANNEL_A
                    | D3DFORMAT_BORDERSOURCE_COLOR;

        if (SizeWidth)
        {
            *pSize   =    (SizeWidth - 1)
                        | (SizeHeight - 1) << D3DSIZE_HEIGHT_SHIFT
                        | ((Pitch  / D3DTEXTURE_PITCH_ALIGNMENT) - 1) << D3DSIZE_PITCH_SHIFT;

            // Make sure we didn't overflow/underflow.
            ASSERT((*pSize & D3DSIZE_WIDTH_MASK) + 1 == SizeWidth);
            ASSERT(((*pSize & D3DSIZE_HEIGHT_MASK) >> D3DSIZE_HEIGHT_SHIFT) + 1 == SizeHeight);

            if (PitchFromSize(*pSize) != Pitch)
            {
                DXGRIP("PixelJar::EncodeFormat - The surface pitch is too large, possibly caused by using antialiasing with a large surface.");
            }
        }
        else
        {
            *pSize = 0;
        }

        return Size;
    }

}
}
