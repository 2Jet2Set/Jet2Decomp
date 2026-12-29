/* The library's precompiled header: where its code and data go, the public headers, then its own.
   The linker folds D3D's sections into one. Initialized data stays in .data: the library names D3D_RW for it, but its
   version header, read behind these pragmas, puts the build stamp in .XBLD$V and ends with data_seg(), as the XDK's
   own objects show (g_SlotMapping and math.cpp's two constants in .data). */
#ifndef D3D_PRECOMP_HPP
#define D3D_PRECOMP_HPP

#pragma code_seg("D3D")
#pragma data_seg("D3D_RW")
#pragma bss_seg("D3D_URW")
#pragma const_seg("D3D_RD")
#pragma data_seg()
#pragma comment(linker, "/merge:D3D_RD=D3D")
#pragma comment(linker, "/merge:D3D_RW=D3D")
#pragma comment(linker, "/merge:D3D_URW=D3D")
#pragma comment(linker, "/section:D3D,ERW")

#include "../ntos.h"
#include <xtl.h>
#include <conio.h>
#include <stddef.h>

#include "../dm.h"
#include "av.h"
#include "nv2a.h"

#include "misc.hpp"
#include "math.hpp"
#include "memory.hpp"
#include "mp.hpp"
#include "pusher.hpp"
#include "device.hpp"
#include "pixeljar.hpp"
#include "resource.hpp"

#endif
