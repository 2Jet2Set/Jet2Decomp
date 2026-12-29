/* Copyright (C) 1997-2001 Microsoft Corporation. All Rights Reserved.
   Memory manager. */
#ifndef DSOUND_MEMMGR_H
#define DSOUND_MEMMGR_H

#define NUMELMS(a) (sizeof(a) / sizeof((a)[0]))
#define HRFROMP(p) ((p) ? S_OK : E_OUTOFMEMORY)

enum DSOUND_POOL_TAG
{
    DSOUND_OBJECT_POOL_TAG = 'boSD',
    DSOUND_DATA_POOL_TAG = 'adSD'
};

// What stands in front of a block and says where MemFree returns it.
enum DSOUND_ALLOCATOR_TAG
{
    DSOUND_ALLOCATOR_POOL = 'loop',
    DSOUND_ALLOCATOR_PHYS = 'syhp',
    DSOUND_ALLOCATOR_SLOP = 'pols'
};

extern DWORD g_dwDirectSoundPoolMemoryUsage;
extern DWORD g_dwDirectSoundPhysicalMemoryUsage;
extern DWORD g_dwDirectSoundPhysicalMemorySlop;
extern DWORD g_dwDirectSoundPhysicalMemoryRecovered;

namespace DirectSound
{
    class CMemoryManager
    {
    public:
        static LPVOID PoolAlloc(DSOUND_POOL_TAG nPoolTag, DWORD cbBuffer, BOOL fZeroInit);
        static void PoolFree(LPVOID pvBuffer);
        static LPVOID PhysicalAlloc(DWORD cbBuffer, DWORD cbAlignment, DWORD dwFlags, BOOL fZeroInit);
        static void PhysicalFree(LPVOID pvBuffer);
        static LPVOID MemAlloc(DSOUND_POOL_TAG nPoolTag, DWORD cbBuffer, BOOL fZeroInit);
        static void MemFree(LPVOID pvBuffer);
    };
}

#define POOLALLOC(type, count) \
    ((type *)DirectSound::CMemoryManager::PoolAlloc(DSOUND_DATA_POOL_TAG, sizeof(type) * (count), TRUE))
#define POOLFREE(p) \
    { if(p) { DirectSound::CMemoryManager::PoolFree(p); (p) = NULL; } }

#define PHYSALLOC(type, size, align, flags) \
    ((type *)DirectSound::CMemoryManager::PhysicalAlloc(size, align, flags, TRUE))
#define PHYSFREE(p) \
    { if(p) { DirectSound::CMemoryManager::PhysicalFree(p); (p) = NULL; } }

#define MEMALLOC(type, count) \
    ((type *)DirectSound::CMemoryManager::MemAlloc(DSOUND_DATA_POOL_TAG, sizeof(type) * (count), TRUE))
#define MEMALLOC_NOINIT(type, count) \
    ((type *)DirectSound::CMemoryManager::MemAlloc(DSOUND_DATA_POOL_TAG, sizeof(type) * (count), FALSE))
#define MEMFREE(p) \
    { if(p) { DirectSound::CMemoryManager::MemFree(p); (p) = NULL; } }

// winnt.h's DELETE is an access right.
#undef DELETE

#define NEW(type) \
    new type
#define DELETE(p) \
    { if(p) { delete (p); (p) = NULL; } }

static LPVOID __cdecl operator new(size_t cbBuffer)
{
    return DirectSound::CMemoryManager::MemAlloc(DSOUND_OBJECT_POOL_TAG, cbBuffer, TRUE);
}

static LPVOID __cdecl operator new[](size_t cbBuffer)
{
    return DirectSound::CMemoryManager::MemAlloc(DSOUND_OBJECT_POOL_TAG, cbBuffer, TRUE);
}

static __inline void __cdecl operator delete(LPVOID pvBuffer)
{
    DirectSound::CMemoryManager::MemFree(pvBuffer);
}

#endif
