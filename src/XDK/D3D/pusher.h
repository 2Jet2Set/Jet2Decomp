/* Copyright (C) Microsoft Corporation. All Rights Reserved.
   Push-buffer encoding helpers (3D subchannel) and the rounding helper. */
#ifndef D3D_PUSHER_H
#define D3D_PUSHER_H

#include "device.h"

// PUSHER_METHOD(subch, method, count), 3D subchannel.
#define PUSHER_METHOD(method, count) (((count) << 18) + (method))

__forceinline void Push1(DWORD *pPush, DWORD method, DWORD value)
{
    pPush[0] = PUSHER_METHOD(method, 1);
    pPush[1] = value;
}
__forceinline void Push2(DWORD *pPush, DWORD method, DWORD a, DWORD b)
{
    pPush[0] = PUSHER_METHOD(method, 2);
    pPush[1] = a;
    pPush[2] = b;
}
// Push1/Push2 with a volatile cast at each store on a plain pointer: in these call
// sites the original keeps the method dword ahead of the value stores, which VC7
// reschedules both for plain stores and for a PPUSH variable (D3DDevice_LoadVertexShader
// stores the value first through a PPUSH).
// Layout: stand-in (made-up variants of the pusher helpers that cast a plain DWORD * to volatile at each store, where the library declares the push pointer PPUSH)
__forceinline void Push1V(DWORD *pPush, DWORD method, DWORD value)
{
    ((volatile DWORD *)pPush)[0] = PUSHER_METHOD(method, 1);
    ((volatile DWORD *)pPush)[1] = value;
}
__forceinline void Push2V(DWORD *pPush, DWORD method, DWORD a, DWORD b)
{
    ((volatile DWORD *)pPush)[0] = PUSHER_METHOD(method, 2);
    ((volatile DWORD *)pPush)[1] = a;
    ((volatile DWORD *)pPush)[2] = b;
}
__forceinline void PushCountV(DWORD *pPush, DWORD method, DWORD count)
{
    ((volatile DWORD *)pPush)[0] = PUSHER_METHOD(method, count);
}
__forceinline void PushCount(DWORD *pPush, DWORD method, DWORD count)
{
    pPush[0] = PUSHER_METHOD(method, count);
}

// The pusher.hpp forms on the platform's PPUSH. Overloads of the helpers above: a PPUSH
// argument selects these.
__forceinline void Push1(PPUSH pPush, DWORD method, DWORD value)
{
    pPush[0] = PUSHER_METHOD(method, 1);
    pPush[1] = value;
}
__forceinline void Push2(PPUSH pPush, DWORD method, DWORD a, DWORD b)
{
    pPush[0] = PUSHER_METHOD(method, 2);
    pPush[1] = a;
    pPush[2] = b;
}
__forceinline void Push4f(PPUSH pPush, DWORD method, float a, float b, float c, float d)
{
    pPush[0] = PUSHER_METHOD(method, 4);
    ((volatile float *)pPush)[1] = a;
    ((volatile float *)pPush)[2] = b;
    ((volatile float *)pPush)[3] = c;
    ((volatile float *)pPush)[4] = d;
}
__forceinline void PushCount(PPUSH pPush, DWORD method, DWORD count)
{
    pPush[0] = PUSHER_METHOD(method, count);
}

// Subchannel pushes (PUSHER_METHOD(subch, method, count)).
#define SUBCH_3D 0
#define SUBCH_MEMCOPY 1
#define SUBCH_RECTCOPY 2
#define SUBCH_RECTCOPYSURFACES 3
#define PUSHER_METHOD_SUBCH(subch, method, count) \
    (((count) << 18) + ((subch) << 13) + (method))

__forceinline void Push1(PPUSH pPush, DWORD subch, DWORD method, DWORD value)
{
    pPush[0] = PUSHER_METHOD_SUBCH(subch, method, 1);
    pPush[1] = value;
}
__forceinline void Push2(PPUSH pPush, DWORD subch, DWORD method, DWORD a, DWORD b)
{
    pPush[0] = PUSHER_METHOD_SUBCH(subch, method, 2);
    pPush[1] = a;
    pPush[2] = b;
}
__forceinline void PushCount(PPUSH pPush, DWORD subch, DWORD method, DWORD count)
{
    pPush[0] = PUSHER_METHOD_SUBCH(subch, method, count);
}
__forceinline void Push3(DWORD *pPush, DWORD subch, DWORD method, DWORD a, DWORD b, DWORD c)
{
    pPush[0] = PUSHER_METHOD_SUBCH(subch, method, 3);
    pPush[1] = a;
    pPush[2] = b;
    pPush[3] = c;
}
__forceinline void Push4(DWORD *pPush, DWORD subch, DWORD method, DWORD a, DWORD b, DWORD c, DWORD d)
{
    pPush[0] = PUSHER_METHOD_SUBCH(subch, method, 4);
    pPush[1] = a;
    pPush[2] = b;
    pPush[3] = c;
    pPush[4] = d;
}

namespace D3D {
LONG WINAPI FloatToLong(float);
}
inline LONG Round(float x) { return D3D::FloatToLong(x + 0.5f); }

#endif
