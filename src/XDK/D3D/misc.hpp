/* The debug library's checks, which the retail library compiles to nothing, and small conversions. */
#ifndef D3D_MISC_HPP
#define D3D_MISC_HPP

#define COUNT_API(Api)      ((void)0)
#define ASSERT(Exp)         ((void)0)
#define ASSERTMSG(Exp, Msg) ((void)0)
#define DXGRIP(Msg)         ((void)0)
#define DPF_ERR(Msg)
#define DBG_CHECK(Exp)      FALSE
#define NODEFAULT(Msg)      __assume(0)

#define ARRAYSIZE(Array)    (sizeof(Array) / sizeof((Array)[0]))

namespace D3D {

__forceinline float Floatify(DWORD d)
{
    return *((float *)&d);
}

__forceinline DWORD Dwordify(float f)
{
    return *((DWORD *)&f);
}

// The hardware's colors have red in the low byte.
inline DWORD SwapRgb(DWORD Color)
{
    return (Color & 0xff00ff00) | ((Color & 0xff) << 16) | ((Color >> 16) & 0xff);
}

}

#endif
