// CompileFlags: /Ogityb1 /GF /GX /Gz /Gy
// Pch: precomp.hpp
/* The globals titles may name: the render and texture state, the dirty flags, the index pointer, the null hardware
   switch and its get and put words, the GPU register base and the AV info. The names are the ones
   the rest of the library uses here. D3D was built with a precompiled header
   (precomp.hpp, which opens with the pragmas), and with one the uninitialized data comes
   out in the reverse of its definition order, as the image and the XDK's own globals.obj have it. */
#include "precomp.hpp"

extern "C" {

// Address: 0x0019E0E0
DWORD D3D__RenderState[D3DRS_MAX];

// Address: 0x0019DEE0
DWORD D3D__TextureState[D3DTSS_MAXSTAGES][D3DTSS_MAX];

// Address: 0x0019DED8
DWORD D3D__DirtyFlags;

// Address: 0x0019DED4
WORD * D3D__IndexData;

// Address: 0x0019DED0
BOOL D3D__NullHardware;

}

// Address: 0x0019DEC8
DWORD g_NullHardwareGetPut[2];

extern "C" {

// Address: 0x0019DEC4
DWORD D3D__GpuReg;

// Address: 0x0019DEC0
DWORD D3D__AvInfo;

}
