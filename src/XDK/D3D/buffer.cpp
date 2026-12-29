// CompileFlags: /Ogityb1 /GF /GX /Gz /Gy
// Pch: precomp.hpp
/* Copyright (C) Microsoft Corporation. All Rights Reserved.
   Vertex and index buffers. An index buffer is one GlobalAlloc block with the data inline after the 12 byte header; a
   vertex buffer's header is a block of its own beside its contiguous memory. */
#include "precomp.hpp"

namespace D3D {

// Address: 0x00199720
// Status: matching
extern "C"
HRESULT WINAPI D3DDevice_CreateIndexBuffer(
    UINT Length,
    DWORD Usage,
    D3DFORMAT Format,
    D3DPOOL Pool,
    D3DIndexBuffer **ppIndexBuffer)
{
    D3DIndexBuffer *pBuffer = (D3DIndexBuffer *)MemAllocNoZero(sizeof(D3DIndexBuffer) + Length);

    if (!pBuffer)
    {
        return E_OUTOFMEMORY;
    }

    memset(pBuffer, 0, sizeof(D3DResource));

    pBuffer->Common = 1 | D3DCOMMON_TYPE_INDEXBUFFER | D3DCOMMON_VIDEOMEMORY | D3DCOMMON_D3DCREATED;
    pBuffer->Data = (DWORD)(pBuffer + 1);

    *ppIndexBuffer = pBuffer;

    return S_OK;
}

// Address: 0x00199760
// Status: matching
extern "C"
HRESULT WINAPI D3DDevice_CreateVertexBuffer(
    UINT Length,
    DWORD Usage,
    DWORD FVF,
    DWORD Pool,
    D3DVertexBuffer **ppVertexBuffer)
{
    D3DVertexBuffer *pBuffer = (D3DVertexBuffer *)MemAlloc(sizeof(D3DVertexBuffer));

    if (!pBuffer)
    {
        return E_OUTOFMEMORY;
    }

    void *pData = AllocateContiguousMemory(Length, 0);

    if (!pData)
    {
        MemFree(pBuffer);
        return E_OUTOFMEMORY;
    }

    pBuffer->Common = 1 | D3DCOMMON_TYPE_VERTEXBUFFER | D3DCOMMON_VIDEOMEMORY | D3DCOMMON_D3DCREATED;
    pBuffer->Data = GetGPUAddress(pData);

    *ppVertexBuffer = pBuffer;

    return S_OK;
}

// Address: 0x001997C0
// Status: matching
extern "C"
void WINAPI D3DVertexBuffer_Lock(
    D3DVertexBuffer *pVertexBuffer,
    UINT OffsetToLock,
    UINT SizeToLock,
    BYTE **ppbData,
    DWORD Flags)
{
    if (!(Flags & D3DLOCK_NOFLUSH))
    {
        CDevice *pDevice = g_pDevice;

        PPUSH pPush = pDevice->StartPush();

        Push1(pPush, NV097_BREAK_VERTEX_BUFFER_CACHE, 0);

        pDevice->EndPush(pPush + 2);
    }

    if (!(Flags & (D3DLOCK_NOOVERWRITE | D3DLOCK_READONLY)))
    {
        BlockOnNonSurfaceResource(pVertexBuffer);
    }

    *ppbData = GetDataFromResource(pVertexBuffer) + OffsetToLock;
}

}
