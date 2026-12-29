/* Resources: the driver's own reference count, kept beside the title's in the common word, and the ways resources
   are made. */
#ifndef D3D_RESOURCE_HPP
#define D3D_RESOURCE_HPP

namespace D3D {

void WINAPI DestroyResource(D3DResource *pResource);
BYTE * WINAPI GetDataFromResource(D3DResource *pResource);
void WINAPI InternalAddRefSurface(D3DResource *pResource);
void WINAPI InternalReleaseSurface(D3DResource *pResource);
BOOL WINAPI IsResourceSetInDevice(D3DResource *pResource);

HRESULT WINAPI CreateTexture(DWORD Width, DWORD Height, DWORD Depth, DWORD Levels, DWORD Usage, D3DFORMAT D3DFormat,
                             bool isCubeMap, bool isVolumeTexture, D3DBaseTexture **ppTexture);
HRESULT WINAPI CreateStandAloneSurface(DWORD Width, DWORD Height, D3DFORMAT Format, D3DSurface **ppSurface);
HRESULT WINAPI CreateSurfaceOfTexture(DWORD Format, DWORD Size, D3DBaseTexture *pParent, void *pvData,
                                      D3DSurface **ppSurface);
void WINAPI InitializeSurface(D3DSurface *pSurface, DWORD Format, DWORD Size, void *pvData);

__forceinline void InternalAddRef(D3DResource *pResource)
{
    pResource->Common += (1 << D3DCOMMON_INTREFCOUNT_SHIFT);
}

__forceinline void InternalRelease(D3DResource *pResource)
{
    pResource->Common -= (1 << D3DCOMMON_INTREFCOUNT_SHIFT);
    if ((pResource->Common & (D3DCOMMON_INTREFCOUNT_MASK | D3DCOMMON_REFCOUNT_MASK)) == 0)
        DestroyResource(pResource);
}

}

#endif
