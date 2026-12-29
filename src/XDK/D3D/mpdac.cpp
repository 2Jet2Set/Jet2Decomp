// CompileFlags: /Ogityb1 /GF /GX /Gz /Gy
// Pch: precomp.hpp
/* Copyright (C) Microsoft Corporation. All Rights Reserved.
   The miniport's DAC: the gamma ramps and the start of the picture. */
#include "precomp.hpp"

// Optimize this module for size (favor code space)

#pragma optimize("s", on)

namespace D3D {

// Address: 0x0018E500
// Status: matching
void
CMiniport::DacProgramVideoStart(
    ULONG startAddr
    )
{
    BYTE* regbase = (BYTE*)m_RegisterBase;

    BOOL FlippingToOddField;

    // The field flip-flop is read straight from the VGA status port, and is
    // the other way round for 480p output.

    FlippingToOddField = ((ULONG)(_inp(0x80c0) & 0x20)) >> 5;
    if ((m_DisplayMode & AV_MODE_OUT_MASK) == AV_MODE_OUT_480P)
    {
        FlippingToOddField = !FlippingToOddField;
    }

    // The start address gets set as part of a mode change...so do
    // nothing if we're processing one.
    //
    if (!m_FirstFlip)
    {
        if ((m_CurrentAvInfo & AV_FLAGS_FIELD)
            && (m_DisplayMode & AV_MODE_OUT_MASK) != AV_MODE_OUT_HDTV
            && FlippingToOddField)
        {
            startAddr -= m_SurfacePitch / 2;
        }

        else if ((m_DisplayMode & AV_MODE_OUT_MASK) == AV_MODE_OUT_HDTV
                 && (m_CurrentAvInfo & AV_FLAGS_INTERLACED)
                 && FlippingToOddField)
        {
            startAddr -= m_SurfacePitch;
        }

        REG_WR32(regbase, NV_PCRTC_START, startAddr);
    }
}

// Address: 0x0018E584
// Status: matching
void
CMiniport::DacProgramGammaRamp(
    D3DGAMMARAMP* GammaRamp
    )
{
    BYTE* RegisterBase = (BYTE*)m_RegisterBase;

    //
    // Start at 0 and autoincrement
    //
    REG_WR08(RegisterBase, NV_USER_DAC_WRITE_MODE_ADDRESS, 0);
    for (ULONG i = 0; i < 256; i++)
    {
        //
        // Three bytes are written to the same register.  The order of these
        // bytes must be Red, Green, Blue
        //
        REG_WR08(RegisterBase, NV_USER_DAC_PALETTE_DATA, GammaRamp->red[i]);
        REG_WR08(RegisterBase, NV_USER_DAC_PALETTE_DATA, GammaRamp->green[i]);
        REG_WR08(RegisterBase, NV_USER_DAC_PALETTE_DATA, GammaRamp->blue[i]);
    }
}

}
