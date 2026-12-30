/* JSRF Decompilation: MUSASHI/VBlank.cpp
The count of vertical blanks and the time stamp counter.
*/

#include "Curves.hpp"

extern UINT g_vblankCount;

// Address: 0x0015F9D0
// Status: matching
void __stdcall IncrementVblankCount() {
	g_vblankCount++;
}

// Address: 0x0015F9E0
// Status: matching
// NULL counts the blanks, -1 takes the callback away.
void __stdcall setVBlankCallback(D3DVBLANKCALLBACK callback) {
	if (callback == NULL) {
		callback = (D3DVBLANKCALLBACK)IncrementVblankCount;
	} else if (callback == (D3DVBLANKCALLBACK)-1) {
		callback = NULL;
	}
	D3DDevice_SetVerticalBlankCallback(callback);
}

// Address: 0x0015FA10
// Status: matching
UINT __cdecl getVblankCount() {
	return g_vblankCount;
}

// Address: 0x0015FA20
// Status: matching
// Assembly: the fill behind its ret is the assembler's (a jmp over a lea).
__declspec(naked) ULONGLONG __cdecl rdtsc() {
__asm {
	rdtsc
	ret
	ALIGN 16
}
}

// Address: 0x00265174
UINT g_vblankCount = 0;
