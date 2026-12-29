/* JSRF Decompilation: JSRF/Core/FRNG.hpp
FRNG, the random number generator. g_fRng is the game's; some objects keep one of their own.
*/

#ifndef FRNG_HPP
#define FRNG_HPP

#include <stddef.h>
#include <xtl.h>

struct FRNG {
	UINT state; // 0x00, 15 bits

	FRNG();
	float get();
	void seed(UINT seed);
};
extern FRNG g_fRng;

// Steps the generator and returns its state
UINT __fastcall StepRng(void * random);

#endif
