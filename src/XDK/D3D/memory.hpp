/* Memory: the title's heap, and the contiguous memory the graphics processor reads. */
#ifndef D3D_MEMORY_HPP
#define D3D_MEMORY_HPP

// The physical memory the graphics processor reaches
#define AGP_APERTURE_BYTES (128 * 1024 * 1024)

#define MemAlloc(Size)          GlobalAlloc(GPTR, Size)
#define MemAllocNoZero(Size)    GlobalAlloc(GMEM_FIXED, Size)
#define MemFree(p)              LocalFree(p)

namespace D3D {

inline void *AllocateContiguousMemory(DWORD Size, DWORD Alignment)
{
    return MmAllocateContiguousMemoryEx(Size, 0, AGP_APERTURE_BYTES - 1, Alignment,
                                        PAGE_READWRITE | PAGE_WRITECOMBINE);
}

inline void FreeContiguousMemory(void *p)
{
    MmFreeContiguousMemory(p);
}

inline DWORD GetGPUAddress(void *p)
{
    return (DWORD)p & 0x03ffffff;
}

inline DWORD GetPhysicalOffset(void *p)
{
    return (DWORD)p & 0x0fffffff;
}

// The processor's address of a resource's data: write-combined, for what lies in contiguous memory
inline void *GetWriteCombinedAddress(DWORD Offset)
{
    return (void *)(Offset | 0x80000000);
}

inline void *GetVideoAddress(DWORD Offset)
{
    return (void *)(Offset | 0x80000000);
}

}

#endif
