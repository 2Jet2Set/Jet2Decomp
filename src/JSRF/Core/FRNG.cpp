/* JSRF Decompilation: JSRF/Core/FRNG.cpp
FRNG, the random number generator: state * 141 + 971, kept to 15 bits.
*/

#include "FRNG.hpp"

// Address: 0x00066920
// Status: matching
// Without the inline g_fRng gets a function that initializes it at the start; the original has none.
inline FRNG::FRNG() {
	this->state = 0;
}

// Address: 0x00066930
// Status: matching
UINT __fastcall StepRng(void * random) {
	FRNG * rng = (FRNG *)random;
	rng->state = (rng->state * 0x8D + 0x3CB) & 0x7FFF;
	return rng->state;
}

// Address: 0x00066950
// Status: matching
// Steps the generator and returns a value from 0.0 up to, but not including, 1.0.
float FRNG::get() {
	UINT next = (this->state * 0x8D + 0x3CB) & 0x7FFF;
	this->state = next;
	return (float)next * (1.0f / 32768.0f);
}

// Address: 0x00066980
// Status: matching
void FRNG::seed(UINT seed) {
	this->state = seed & 0x7FFF;
}

// Address: 0x00251F28
FRNG g_fRng;
