// CompileFlags: /O1giy /Ob2 /GF /GX /Gy
/* wcslen. string/wcslen.c. */
#include <string.h>

// Address: 0x0017d3d0
// Status: matching
size_t __cdecl wcslen(const wchar_t *wcs) {
    const wchar_t *eos = wcs;

    while (*eos++)
        ;
    return (size_t)(eos - wcs - 1);
}
