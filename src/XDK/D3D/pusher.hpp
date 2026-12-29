/* Writing methods into the push buffer. */
#ifndef D3D_PUSHER_HPP
#define D3D_PUSHER_HPP

typedef volatile DWORD *PPUSH;

// Where the next command goes, and from where on there has to be room made first. It heads the device.
typedef struct _XMETAL_PushBuffer
{
    PPUSH m_pPut;
    PPUSH m_pThreshold;
} XMETAL_PushBuffer;

// SetFence
#define SETFENCE_SEGMENT        1
#define SETFENCE_NOKICKOFF      2

namespace D3D {

// The objects InitializeHardware binds, by subchannel
enum SubChannel
{
    SUBCH_3D                = 0,
    SUBCH_MEMCOPY           = 1,
    SUBCH_RECTCOPY          = 2,
    SUBCH_RECTCOPYSURFACES  = 3,
    SUBCH_RECTCOPYOPTIONS   = 4
};

inline DWORD EncodeMethod(SubChannel Subch, DWORD Method, DWORD Count)
{
    return D3DPUSH_ENCODE(Method, Count) + (Subch << 13);
}

__forceinline void Push1(PPUSH pPush, DWORD method, DWORD value)
{
    pPush[0] = D3DPUSH_ENCODE(method, 1);
    pPush[1] = value;
}
__forceinline void Push2(PPUSH pPush, DWORD method, DWORD a, DWORD b)
{
    pPush[0] = D3DPUSH_ENCODE(method, 2);
    pPush[1] = a;
    pPush[2] = b;
}
__forceinline void Push1f(PPUSH pPush, DWORD method, float a)
{
    pPush[0] = D3DPUSH_ENCODE(method, 1);
    ((float *)pPush)[1] = a;
}
__forceinline void Push2f(PPUSH pPush, DWORD method, float a, float b)
{
    pPush[0] = D3DPUSH_ENCODE(method, 2);
    ((float *)pPush)[1] = a;
    ((float *)pPush)[2] = b;
}
__forceinline void Push3f(PPUSH pPush, DWORD method, float a, float b, float c)
{
    pPush[0] = D3DPUSH_ENCODE(method, 3);
    ((float *)pPush)[1] = a;
    ((float *)pPush)[2] = b;
    ((float *)pPush)[3] = c;
}
__forceinline void Push4f(PPUSH pPush, DWORD method, float a, float b, float c, float d)
{
    pPush[0] = D3DPUSH_ENCODE(method, 4);
    ((float *)pPush)[1] = a;
    ((float *)pPush)[2] = b;
    ((float *)pPush)[3] = c;
    ((float *)pPush)[4] = d;
}
__forceinline void PushCount(PPUSH pPush, DWORD method, DWORD count)
{
    pPush[0] = D3DPUSH_ENCODE(method, count);
}

__forceinline void Push1(PPUSH pPush, SubChannel subch, DWORD method, DWORD value)
{
    pPush[0] = EncodeMethod(subch, method, 1);
    pPush[1] = value;
}
__forceinline void Push2(PPUSH pPush, SubChannel subch, DWORD method, DWORD a, DWORD b)
{
    pPush[0] = EncodeMethod(subch, method, 2);
    pPush[1] = a;
    pPush[2] = b;
}
__forceinline void PushCount(PPUSH pPush, SubChannel subch, DWORD method, DWORD count)
{
    pPush[0] = EncodeMethod(subch, method, count);
}
__forceinline void Push3(PPUSH pPush, SubChannel subch, DWORD method, DWORD a, DWORD b, DWORD c)
{
    pPush[0] = EncodeMethod(subch, method, 3);
    pPush[1] = a;
    pPush[2] = b;
    pPush[3] = c;
}

__forceinline void PushInverseModelViewMatrix(PPUSH pPush, DWORD method, CONST D3DMATRIX *pMatrix)
{
    pPush[0] = D3DPUSH_ENCODE(method, 12);
    memcpy((void *)(pPush + 1), pMatrix, 12 * sizeof(DWORD));
}

PPUSH WINAPI MakeRequestedSpace(DWORD MinimumSpace, DWORD MaximumSpace);
void WINAPI DumpMatrixTransposed(PPUSH pPush, DWORD method, CONST D3DMATRIX *pMatrix);
void WINAPI FlushWCCache();
void WINAPI BusyLoop();
void WINAPI KickOffAndWaitForIdle();
DWORD WINAPI SetFence(DWORD Flags);
void WINAPI BlockOnTime(DWORD Time, BOOL MakeSpace);
void WINAPI BlockOnResource(D3DResource *pResource);
void WINAPI BlockOnNonSurfaceResource(D3DResource *pResource);

}

#endif
