// CompileFlags: /Ogityb1 /GF /GX /Gz /Gy
// Pch: precomp.hpp
/* Copyright (C) Microsoft Corporation. All Rights Reserved.
   What all resources share: reference counts, types and waiting for the hardware. */
#include "precomp.hpp"
#define CHECK(a,b) ((void)0)

namespace D3D {
struct PrivateDataNode {
 PrivateDataNode *pNext;
 void *pObject;
 GUID guid;
 DWORD size, flags;
 union { IUnknown *pUnknown; BYTE Data[1]; };
};
// Address: 0x0019E330
static PrivateDataNode *g_pPrivateData;
void WINAPI CleanPrivateData(void *p);
// Address: 0x00192740
// Status: matching
void CleanPrivateData
(
    void *p
)
{
    PrivateDataNode *pNode = g_pPrivateData;
    PrivateDataNode **ppPrev = &g_pPrivateData;

    while (pNode != NULL)
    {
        if (pNode->pObject == p)
        {
            *ppPrev = pNode->pNext;

            if (pNode->flags & D3DSPD_IUNKNOWN)
            {
                pNode->pUnknown->Release();
            }

            MemFree(pNode);

            pNode = *ppPrev;
        }
        else
        {
            ppPrev = &pNode->pNext;
            pNode = pNode->pNext;
        }
    }
}

// Address: 0x00192790
// Status: matching
extern "C"
D3DRESOURCETYPE WINAPI D3DResource_GetType
(
    D3DResource *pResource
)
{
    COUNT_API(API_D3DRESOURCE_GETTYPE);
    CHECK(pResource, "D3DResource_GetType");

    DWORD Type = pResource->Common & D3DCOMMON_TYPE_MASK;

    switch(Type)
    {
    case D3DCOMMON_TYPE_VERTEXBUFFER:
        return D3DRTYPE_VERTEXBUFFER;

    case D3DCOMMON_TYPE_INDEXBUFFER:
        return D3DRTYPE_INDEXBUFFER;

    case D3DCOMMON_TYPE_PUSHBUFFER:
        return D3DRTYPE_PUSHBUFFER;

    case D3DCOMMON_TYPE_FIXUP:
        return D3DRTYPE_FIXUP;

    case D3DCOMMON_TYPE_PALETTE:
        return D3DRTYPE_PALETTE;

    case D3DCOMMON_TYPE_TEXTURE:
        {
            DWORD Format = ((D3DBaseTexture *)pResource)->Format;

            if (Format & D3DFORMAT_CUBEMAP)
            {
                return D3DRTYPE_CUBETEXTURE;
            }
            else if ((Format & D3DFORMAT_DIMENSION_MASK) > (2 << D3DFORMAT_DIMENSION_SHIFT))
            {
                return D3DRTYPE_VOLUMETEXTURE;
            }
            else
            {
                return D3DRTYPE_TEXTURE;
            }
        }

    case D3DCOMMON_TYPE_SURFACE:
        {
            DWORD Format = ((D3DPixelContainer *)pResource)->Format;

            if ((Format & D3DFORMAT_DIMENSION_MASK) > (2 << D3DFORMAT_DIMENSION_SHIFT))
            {
                return D3DRTYPE_VOLUME;
            }
            else
            {
                return D3DRTYPE_SURFACE;
            }
        }

    default:
        NODEFAULT("D3DResource_GetType - unknown type\n");

        return (D3DRESOURCETYPE)0;
    }
}

// Address: 0x00192820
// Status: matching
BYTE *GetDataFromResource
(
    D3DResource *pResource
)
{
    if (pResource->Common & D3DCOMMON_VIDEOMEMORY)
    {
        return (BYTE *)GetVideoAddress(pResource->Data);
    }
    else
    {
        return (BYTE *)GetWriteCombinedAddress(pResource->Data);
    }
}

// Address: 0x00192830
// Status: matching
void DestroyResource(
    D3DResource *pResource
    )
{
    if (DBG_CHECK(!(pResource->Common & D3DCOMMON_D3DCREATED)))
    {
        DXGRIP("DestroyResource - The reference count of a non-d3d created resource went to zero.");
    }

    DWORD Type = pResource->Common & D3DCOMMON_TYPE_MASK;

    // Make sure this object isn't being used by the GPU.  We will always
    // block, it is the caller's responsibility to check to see if this
    // object may be freed before releasing this if they do not want
    // to block.
    //
    // There is no need to do this for a surface that does not
    // own its memory.
    //
    if (Type != D3DCOMMON_TYPE_SURFACE || pResource->Common & D3DSURFACE_OWNSMEMORY)
    {
        BlockOnResource(pResource);
    }

    // If anybody actually uses the private data then we should
    // use a bit on the object to see if any private data has been
    // set on it or not.  Otherwise we'll walk the whole private data
    // list each time an object is destroyed.
    //
    CleanPrivateData(pResource);

    // Get rid of our data.  The data for an index buffer is allocated
    // directly with the header.
    //
    if (Type == D3DCOMMON_TYPE_SURFACE)
    {
        if (pResource->Common & D3DSURFACE_OWNSMEMORY)
        {
            FreeContiguousMemory(GetWriteCombinedAddress(pResource->Data));
        }
    }

    else if (Type == D3DCOMMON_TYPE_PUSHBUFFER)
    {
        if (!(pResource->Common & D3DPUSHBUFFER_RUN_USING_CPU_COPY))
        {
            // A push-buffers always has a virtual address for 'Data':
            FreeContiguousMemory((void*) pResource->Data);
        }
    }
    else if ((Type != D3DCOMMON_TYPE_INDEXBUFFER) &&
             (Type != D3DCOMMON_TYPE_FIXUP))
    {
        FreeContiguousMemory(GetWriteCombinedAddress(pResource->Data));
    }

    // Destroy the header.
    MemFree(pResource);
}

// Address: 0x001928D0
// Status: matching
BOOL IsResourceSetInDevice(
    D3DResource *pResource
    )
{
    CHECK(pResource, "IsResourceSetInDevice");

    if (pResource->Common & D3DCOMMON_INTREFCOUNT_MASK)
    {
        return TRUE;
    }

    if ((pResource->Common & D3DCOMMON_TYPE_MASK) == D3DCOMMON_TYPE_SURFACE)
    {
        D3DBaseTexture *pParent = PixelJar::GetParent((D3DPixelContainer *)pResource);

        if (pParent && (pParent->Common & D3DCOMMON_INTREFCOUNT_MASK))
        {
            return TRUE;
        }
    }

    return FALSE;
}

// Address: 0x00192910
// Status: matching
void InternalAddRefSurface(
    D3DResource *pResource
    )
{
    ASSERT((pResource->Common & D3DCOMMON_INTREFCOUNT_MASK) != D3DCOMMON_INTREFCOUNT_MASK);
    ASSERT((pResource->Common & D3DCOMMON_TYPE_MASK) == D3DCOMMON_TYPE_SURFACE);

    // If the resource being referenced is a surface then we also need
    // to increment the refcount on its parent.  We only do this once.
    //
    if (!(pResource->Common & D3DCOMMON_INTREFCOUNT_MASK))
    {
        D3DBaseTexture *pParent = PixelJar::GetParent((D3DPixelContainer *)pResource);

        if (pParent)
        {
            InternalAddRef(pParent);
        }
    }

    pResource->Common += (1 << D3DCOMMON_INTREFCOUNT_SHIFT);
}

// Address: 0x00192950
// Status: matching
extern "C"
ULONG WINAPI D3DResource_AddRef
(
    D3DResource *pResource
)
{
    COUNT_API(API_D3DRESOURCE_ADDREF);
    CHECK(pResource, "D3DResource_AddRef");

    ASSERT(D3DCOMMON_REFCOUNT_MASK == 0x0000FFFF);

    // If the resource being referenced is a surface then we also need
    // to increment the refcount on its parent.  We only do this once.
    //
    if ((pResource->Common & D3DCOMMON_REFCOUNT_MASK) == 0)
    {
        if ((pResource->Common & D3DCOMMON_TYPE_MASK) == D3DCOMMON_TYPE_SURFACE)
        {
            D3DBaseTexture *pParent = PixelJar::GetParent((D3DPixelContainer *)pResource);

            if (pParent)
            {
                pParent->AddRef();
            }
        }
    }

    ASSERTMSG((pResource->Common & D3DCOMMON_REFCOUNT_MASK) != D3DCOMMON_REFCOUNT_MASK,
              "D3DResource_AddRef overflow - was a Release() forgotten somewhere?");

    return ++pResource->Common & D3DCOMMON_REFCOUNT_MASK;
}

// Address: 0x00192990
// Status: matching
extern "C"
ULONG WINAPI D3DResource_Release
(
    D3DResource *pResource
)
{
    COUNT_API(API_D3DRESOURCE_RELEASE);
    CHECK(pResource, "D3DResource_Release");

    ASSERT(D3DCOMMON_REFCOUNT_MASK == 0x0000FFFF);

    if ((pResource->Common & D3DCOMMON_REFCOUNT_MASK) == 1)
    {
        // If this is the last external release from a surface then we need
        // to release its external reference on the parent.
        //
        if ((pResource->Common & D3DCOMMON_TYPE_MASK) == D3DCOMMON_TYPE_SURFACE)
        {
            D3DBaseTexture *pParent = PixelJar::GetParent((D3DPixelContainer *)pResource);

            if (pParent)
            {
                pParent->Release();
            }
        }

        // Only destroy this if the internal refcount is zero.
        if ((pResource->Common & D3DCOMMON_INTREFCOUNT_MASK) == 0)
        {
            DestroyResource(pResource);

            return 0;
        }
    }

    ASSERTMSG((pResource->Common & D3DCOMMON_REFCOUNT_MASK) != 0,
              "D3DResource_Release underflow - was an AddRef() forgotten somewhere?");

    return --pResource->Common & D3DCOMMON_REFCOUNT_MASK;
}

// Register a resource relative to its containing allocation. Push buffers
// retain a virtual address; other resources use the physical GPU offset.
// Address: 0x001929E0
// Status: matching
extern "C" VOID WINAPI D3DResource_Register(D3DResource *pResource, void *pBase)
{
    DWORD type = pResource->Common & D3DCOMMON_TYPE_MASK;
    void *pMemory = (BYTE *)pBase + pResource->Data;
    if (type == D3DCOMMON_TYPE_PUSHBUFFER)
        pResource->Data = (DWORD)pMemory;
    else
        pResource->Data = GetGPUAddress(pMemory);
}

// Address: 0x00192A10
// Status: matching
void InternalReleaseSurface(
    D3DResource *pResource
    )
{
    ASSERT((pResource->Common & D3DCOMMON_INTREFCOUNT_MASK) != 0);
    ASSERT((pResource->Common & D3DCOMMON_TYPE_MASK) == D3DCOMMON_TYPE_SURFACE);

    if ((pResource->Common & D3DCOMMON_INTREFCOUNT_MASK) == (1 << D3DCOMMON_INTREFCOUNT_SHIFT))
    {
        // If this is the last internal release from a surface then we need
        // to release its internal reference on the parent.
        //
        D3DBaseTexture *pParent = PixelJar::GetParent((D3DPixelContainer *)pResource);

        if (pParent)
        {
            InternalRelease(pParent);
        }

        // Only destroy this if the external refcount is zero.
        if ((pResource->Common & D3DCOMMON_REFCOUNT_MASK) == 0)
        {
            DestroyResource(pResource);

            return;
        }
    }

    pResource->Common -= (1 << D3DCOMMON_INTREFCOUNT_SHIFT);
}

}
