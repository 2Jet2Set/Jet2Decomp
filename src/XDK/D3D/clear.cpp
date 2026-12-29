// CompileFlags: /Ogityb1 /GF /GX /Gz /Gy
// Pch: precomp.hpp
/* Copyright (C) Microsoft Corporation. All Rights Reserved.
   The Clear command. */
#include "precomp.hpp"

namespace D3D {

// Address: 0x00193830
// Status: matching
extern "C"
void WINAPI D3DDevice_Clear(
    DWORD Count,
    CONST D3DRECT *pRects,
    DWORD Flags,
    DWORD Color,
    float Z,
    DWORD Stencil)
{
    CDevice *pDevice = g_pDevice;
    D3DRECT rect;
    PPUSH pPush;

    COUNT_API(API_D3DDEVICE_CLEAR);

    D3DSurface *pTarget = pDevice->m_pRenderTarget;
    D3DSurface *pZBuffer = pDevice->m_pZBuffer;
    DWORD FillDepth = 0;
    DWORD SavedFormat = 0;

    // Swizzled render targets are cleared as pitch surfaces; the surface
    // format is restored below.

    if (IsSwizzledD3DFORMAT(PixelJar::GetFormat(pTarget)))
    {
        SavedFormat = PixelJar::GetSurfaceFormat(pTarget, pZBuffer);

        DWORD NewFormat = SavedFormat & ~NV097_SET_SURFACE_FORMAT_TYPE_SWIZZLE;
        NewFormat |= NV097_SET_SURFACE_FORMAT_TYPE_PITCH;

        pPush = pDevice->StartPush();

        Push1(pPush, NV097_SET_SURFACE_FORMAT, NewFormat);

        pDevice->EndPush(pPush + 2);
    }

    if (Flags & D3DCLEAR_TARGET)
    {
        D3DFORMAT Format = PixelJar::GetFormat(pTarget);

        switch (Format)
        {
        case D3DFMT_X8R8G8B8:
        case D3DFMT_A8R8G8B8:
        case D3DFMT_LIN_X8R8G8B8:
        case D3DFMT_LIN_A8R8G8B8:
            break;

        case D3DFMT_R5G6B5:
        case D3DFMT_LIN_R5G6B5:
            Color = ((Color & 0x00F80000) >> 8)
                  | ((Color & 0x0000FC00) >> 5)
                  | ((Color & 0x000000F8) >> 3);
            break;

        case D3DFMT_X1R5G5B5:
        case D3DFMT_LIN_X1R5G5B5:
            Color = ((Color & 0x00F80000) >> 9)
                  | ((Color & 0x0000F800) >> 6)
                  | ((Color & 0x000000F8) >> 3);
            break;
        }
    }

    if (!pZBuffer)
    {
        Flags &= ~(D3DCLEAR_ZBUFFER | D3DCLEAR_STENCIL);

        if (!Flags)
        {
            return;
        }
    }

    if (Flags & D3DCLEAR_ZBUFFER)
    {
        D3DFORMAT Format = PixelJar::GetFormat(pZBuffer);

        switch (Format)
        {
        case D3DFMT_D16:
        case D3DFMT_LIN_D16:
            {
                long RawFillDepth;

                RawFillDepth = FloatToLong(Z * (float)D3DZ_MAX_D16);
                RawFillDepth = (RawFillDepth > 0xffff) ? 0xffff : RawFillDepth;
                RawFillDepth = (RawFillDepth < 0)      ? 0      : RawFillDepth;

                FillDepth = (DWORD)RawFillDepth;
            }
            break;

        case D3DFMT_D24S8:
        case D3DFMT_LIN_D24S8:
            {
                long RawFillDepth;

                RawFillDepth = FloatToLong(Z * (float)D3DZ_MAX_D24S8);
                RawFillDepth = (RawFillDepth > 0xffffff) ? 0xffffff : RawFillDepth;
                RawFillDepth = (RawFillDepth < 0)        ? 0        : RawFillDepth;

                FillDepth = (DWORD)RawFillDepth << 8;
            }
            break;

        case D3DFMT_F16:
        case D3DFMT_LIN_F16:
            if (Z == 0.0F)
            {
                FillDepth = 0;
            }
            else
            {
                double ZScaled = (double)Z * D3DZ_MAX_F16;
                DWORD ZBitsH = *((DWORD *)&ZScaled + 1);

                FillDepth = ((ZBitsH >> 8) - 0x3F8000) & 0xFFFF;
            }
            break;

        case D3DFMT_F24S8:
        case D3DFMT_LIN_F24S8:
            if (Z == 0.0F)
            {
                FillDepth = 0;
            }
            else
            {
                double ZScaled = (double)Z * D3DZ_MAX_F24S8;
                DWORD ZBitsH = *((DWORD *)&ZScaled + 1);

                FillDepth = ((ZBitsH - 0x38000000) << 4) & 0xFFFFFF00;
            }
            break;

        default:
            NODEFAULT("D3DDevice_Clear - Unknown depth buffer format\n");
        }
    }

    INT x1Clip = pDevice->m_Viewport.X;
    INT y1Clip = pDevice->m_Viewport.Y;
    INT x2Clip = pDevice->m_Viewport.X + pDevice->m_Viewport.Width;
    INT y2Clip = pDevice->m_Viewport.Y + pDevice->m_Viewport.Height;

    if (!Count)
    {
        rect.x1 = x1Clip;
        rect.y1 = y1Clip;
        rect.x2 = x2Clip;
        rect.y2 = y2Clip;

        pRects = &rect;
        Count = 1;
    }

    do {
        INT x1 = max(pRects->x1, x1Clip);
        INT y1 = max(pRects->y1, y1Clip);
        INT x2 = min(pRects->x2, x2Clip);
        INT y2 = min(pRects->y2, y2Clip);

        if ((x1 < x2) && (y1 < y2))
        {
            x1 = Round(x1 * pDevice->m_SuperSampleScaleX);
            x2 = Round(x2 * pDevice->m_SuperSampleScaleX);
            y1 = Round(y1 * pDevice->m_SuperSampleScaleY);
            y2 = Round(y2 * pDevice->m_SuperSampleScaleY);

            pPush = pDevice->StartPush();

            PushCount(pPush, NV097_SET_CLEAR_RECT_HORIZONTAL, 2);

            *(pPush + 1) = (x1) | ((x2 - 1) << 16);
            *(pPush + 2) = (y1) | ((y2 - 1) << 16);

            PushCount(pPush + 3, NV097_SET_ZSTENCIL_CLEAR_VALUE, 3);

            *(pPush + 4) = FillDepth | Stencil;
            *(pPush + 5) = Color;
            *(pPush + 6) = Flags;

            pDevice->EndPush(pPush + 7);
        }
    } while (++pRects, --Count != 0);

    if (SavedFormat)
    {
        pPush = pDevice->StartPush();

        Push1(pPush, NV097_SET_SURFACE_FORMAT, SavedFormat);

        pDevice->EndPush(pPush + 2);
    }
}

}
