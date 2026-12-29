// CompileFlags: /Ogityb1 /GF /GX /Gz /Gy /Z7 /Yld3d8
// Pch: precomp.hpp
/* The object that makes the library's precompiled header. It holds a copy of every table the headers define, the last
   first; the link keeps the first object's copy of each, so what d3dbase does not use is kept from here. /Yl puts a
   word in its .bss, whose name every object built with the header asks for: that loads it right behind d3dbase, and
   the word lies at 0x264B7C. */

// Address: 0x0019A144
// Symbol: ?g_MinFilter@D3D@@3QAY02$$CBKA
// Address: 0x0019A15C
// Symbol: ?g_BytesPerUnit@D3D@@3QBEB
// Address: 0x0019A164
// Symbol: ?g_UnitsOfElement@D3D@@3QBEB
// Address: 0x0019A170
// Symbol: ?g_IdentityMatrix@D3D@@3U_D3DMATRIX@@B
#include "precomp.hpp"
