// CompileFlags: /O1giy /Ob2 /GF /GX /Gy
/* _ismbcspace. mbstring/ismbspc.c (_XBOX):
   no multibyte code page path, a character above 0xFF is never a space. isspace is
   the ctype.h macro. */
#include <ctype.h>
#include <mbstring.h>

// Address: 0x0017f0b7
// Status: matching
int __cdecl _ismbcspace(unsigned int c) {
    if (c > 0x00FF)
        return 0;
    return isspace(c);
}
