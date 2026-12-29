// CompileFlags: /Ogityb1 /GF /GX /Gz /Gy
// Pch: precomp.hpp
/* Copyright (C) Microsoft Corporation. All Rights Reserved.
   The device object and its creation. */
#include "precomp.hpp"

#define DEFAULT_PUSH_BUFFER_SIZE            0x80000
#define DEFAULT_PUSH_BUFFER_SEGMENT_SIZE    0x8000

extern "C" {

// Address: 0x0019DCE4
XMETAL_PushBuffer *g_pPushBuffer;

}

namespace D3D {

//----------------------------------------------------------------------------
// Global device object.

// Address: 0x0019DCE0
CDevice* g_pDevice;

// Address: 0x0019B200
CDevice g_Device;

// Sets the push buffer and segment sizes used by the next CreateDevice.

// Address: 0x0018E440
// Status: matching
extern "C"
void WINAPI Direct3D_SetPushBufferSize(
    DWORD PushBufferSize,
    DWORD KickOffSize)
{
    CDevice::m_PushBufferSize = PushBufferSize;
    CDevice::m_PushSegmentSize = KickOffSize;
}

//----------------------------------------------------------------------------
// Direct3D_CreateDevice

// Address: 0x0018E460
// Status: matching
extern "C"
HRESULT WINAPI Direct3D_CreateDevice(
    UINT Adapter,
    D3DDEVTYPE DeviceType,
    void *pUnused,
    DWORD BehaviorFlags,
    D3DPRESENT_PARAMETERS *pPresentationParameters,
    D3DDevice **ppReturnedDeviceInterface)
{
    COUNT_API(API_DIRECT3D_CREATEDEVICE);

    HRESULT ret;

    // If the push buffer size was not set by the title then use our defaults.

    if (!CDevice::m_PushBufferSize)
    {
        CDevice::m_PushBufferSize = DEFAULT_PUSH_BUFFER_SIZE;
    }

    if (!CDevice::m_PushSegmentSize)
    {
        CDevice::m_PushSegmentSize = DEFAULT_PUSH_BUFFER_SEGMENT_SIZE;
    }

    CDevice* pDevice = &g_Device;

    g_pDevice = pDevice;
    g_pPushBuffer = &pDevice->m_Pusher;

    pDevice->m_cRefs = 1;

    pDevice->m_StateFlags |= (BehaviorFlags & STATE_PUREDEVICE);

    // Handle stuff common to both CreateDevice() and Reset():

    ret = pDevice->Init(pPresentationParameters);

    if (FAILED(ret))
    {
        pDevice->UnInit();

        return ret;
    }

    if (ppReturnedDeviceInterface)
    {
        *ppReturnedDeviceInterface = pDevice;
    }

    return S_OK;
}

}
