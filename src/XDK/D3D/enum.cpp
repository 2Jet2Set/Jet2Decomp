// CompileFlags: /Ogityb1 /GF /GX /Gz /Gy
// Pch: precomp.hpp
/* Copyright (C) Microsoft Corporation. All Rights Reserved.
   Direct3D itself: the adapter's modes, formats and caps. */
#include "precomp.hpp"

namespace D3D {

// Address: 0x00199820
// Status: matching
extern "C"
Direct3D * WINAPI Direct3DCreate8(UINT SDKVersion)
{
    return (Direct3D *)1;
}

// Counts the table modes that the attached AV pack and display accept; four
// pixel formats are offered for each.
// Address: 0x00199830
// Status: matching
extern "C"
UINT WINAPI Direct3D_GetAdapterModeCount(
    UINT Adapter)
{
    UINT Count = 0;

    const DISPLAYMODE *pMode = GetTableForCurrentAvInfo();

    DWORD SystemAvInfo = CMiniport::GetDisplayCapabilities();

    ULONG ModeAvPack    = pMode->AvInfo & AV_PACK_MASK;
    ULONG AvPack        = SystemAvInfo & AV_PACK_MASK;
    ULONG AvRefresh     = SystemAvInfo & AV_REFRESH_MASK;
    ULONG AvHDTVModes   = SystemAvInfo & AV_HDTV_MODE_MASK;

    for (;; pMode++)
    {
        if ((pMode->AvInfo & AV_PACK_MASK) != ModeAvPack)
        {
            break;
        }

        if ((AvPack != AV_PACK_HDTV || !(pMode->AvInfo & (AV_FLAGS_HDTV_720p | AV_FLAGS_HDTV_1080i)))
            && (pMode->AvInfo & AV_FLAGS_WIDESCREEN)
            && !(SystemAvInfo & AV_FLAGS_WIDESCREEN))
        {
            continue;
        }

        if (!(pMode->AvInfo & AvRefresh))
        {
            continue;
        }

        if (AvPack == AV_PACK_HDTV
            && !(pMode->AvInfo & AvHDTVModes)
            && (pMode->AvInfo & AV_HDTV_MODE_MASK) != 0)
        {
            continue;
        }

        Count++;
    }

    return Count * 4;
}

// Address: 0x001998D0
// Status: matching
extern "C"
HRESULT WINAPI Direct3D_EnumAdapterModes(
    UINT Adapter,
    UINT Mode,
    D3DDISPLAYMODE* pModeRet)
{
    DWORD Format = Mode % 4;
    Mode /= 4;

    const DISPLAYMODE *pMode = GetTableForCurrentAvInfo();

    DWORD SystemAvInfo = CMiniport::GetDisplayCapabilities();

    ULONG ModeAvPack    = pMode->AvInfo & AV_PACK_MASK;
    ULONG AvPack        = SystemAvInfo & AV_PACK_MASK;
    ULONG AvRefresh     = SystemAvInfo & AV_REFRESH_MASK;
    ULONG AvHDTVModes   = SystemAvInfo & AV_HDTV_MODE_MASK;

    for (;; pMode++)
    {
        if ((pMode->AvInfo & AV_PACK_MASK) != ModeAvPack)
        {
            return D3DERR_INVALIDCALL;
        }

        if ((AvPack != AV_PACK_HDTV || !(pMode->AvInfo & (AV_FLAGS_HDTV_720p | AV_FLAGS_HDTV_1080i)))
            && (pMode->AvInfo & AV_FLAGS_WIDESCREEN)
            && !(SystemAvInfo & AV_FLAGS_WIDESCREEN))
        {
            continue;
        }

        if (!(pMode->AvInfo & AvRefresh))
        {
            continue;
        }

        if (AvPack == AV_PACK_HDTV
            && !(pMode->AvInfo & AvHDTVModes)
            && (pMode->AvInfo & AV_HDTV_MODE_MASK) != 0)
        {
            continue;
        }

        if (!Mode--)
        {
            pModeRet->Width = pMode->Width;
            pModeRet->Height = pMode->Height;
            pModeRet->RefreshRate = (pMode->AvInfo & AV_FLAGS_60Hz) ? 60 : 50;
            pModeRet->Flags = CMiniport::GetPresentFlagsFromAvInfo(pMode->AvInfo);

            switch(Format)
            {
            case 0:
                pModeRet->Format = D3DFMT_LIN_X8R8G8B8;
                break;

            case 1:
                pModeRet->Format = D3DFMT_LIN_R5G6B5;
                break;

            case 2:
                pModeRet->Format = D3DFMT_LIN_X1R5G5B5;
                break;

            case 3:
                pModeRet->Format = D3DFMT_LIN_A8R8G8B8;
                break;
            }

            return S_OK;
        }
    }
}

// Address: 0x00199A30
// Status: matching
extern "C"
HRESULT WINAPI Direct3D_GetDeviceCaps(
    UINT Adapter,
    DWORD DeviceType,
    D3DCAPS8* pCaps)
{
    if (Adapter != 0)
    {
        return D3DERR_INVALIDCALL;
    }

    if (DeviceType != D3DDEVTYPE_HAL)
    {
        return D3DERR_INVALIDDEVICE;
    }

    D3DDevice_GetDeviceCaps(pCaps);

    return S_OK;
}

// Address: 0x00199A60
// Status: matching
extern "C"
HRESULT WINAPI Direct3D_CheckDeviceFormat(
    UINT Adapter,
    DWORD DeviceType,
    DWORD AdapterFormat,
    DWORD Usage,
    DWORD RType,
    DWORD CheckFormat)
{
    if (Adapter != 0)
    {
        return D3DERR_INVALIDCALL;
    }

    if (DeviceType != D3DDEVTYPE_HAL)
    {
        return D3DERR_INVALIDDEVICE;
    }

    if (!IsValidRenderTargetD3DFORMAT(AdapterFormat))
    {
        return D3DERR_NOTAVAILABLE;
    }

    if (Usage & D3DUSAGE_DEPTHSTENCIL)
    {
        if (!IsValidDepthBufferD3DFORMAT(CheckFormat))
        {
            return D3DERR_NOTAVAILABLE;
        }
    }
    else if (Usage & D3DUSAGE_RENDERTARGET)
    {
        if (!IsValidRenderTargetD3DFORMAT(CheckFormat))
        {
            return D3DERR_NOTAVAILABLE;
        }
    }
    else
    {
        if (BitsPerPixelOfD3DFORMAT(CheckFormat) == 0)
        {
            return D3DERR_NOTAVAILABLE;
        }
    }

    return S_OK;
}

// Address: 0x00199AE0
// Status: matching
extern "C"
HRESULT WINAPI Direct3D_CheckDepthStencilMatch(
    UINT Adapter,
    DWORD DeviceType,
    DWORD AdapterFormat,
    DWORD RenderTargetFormat,
    DWORD DepthStencilFormat)
{
    if (Adapter != 0)
    {
        return D3DERR_INVALIDCALL;
    }

    if (DeviceType != D3DDEVTYPE_HAL)
    {
        return D3DERR_INVALIDDEVICE;
    }

    if (!IsValidRenderTargetD3DFORMAT(RenderTargetFormat))
    {
        return D3DERR_NOTAVAILABLE;
    }

    if (!IsValidDepthBufferD3DFORMAT(DepthStencilFormat))
    {
        return D3DERR_NOTAVAILABLE;
    }

    return S_OK;
}

}
