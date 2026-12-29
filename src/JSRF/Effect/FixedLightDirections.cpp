/* JSRF Decompilation: JSRF/Effect/FixedLightDirections.cpp
LightStack::PopPart, and the axes that LightStack turns into the MUSASHI light vectors.
*/
#include <string.h>
#include "CLensFlare.hpp"
#include "../Files/SaveData.hpp"
#include "../Files/MotionFile.hpp"
#include "../../MUSASHI/MMatrix.hpp"
#include "LightStack.hpp"

// Address: 0x00046A30
// Status: matching
// Pops the current part and applies the one below.
void LightStack::PopPart() {
	this->partIndex--;
	this->currentPart = &this->parts[this->partIndex];
	ApplyPartLights(this->currentPart->partLights);
}

// Address: 0x001F9644
D3DVECTOR4 g_partLightAxisX = { 1.0f, 0.0f, 0.0f, 0.0f };

// Address: 0x001F9654
D3DVECTOR4 g_partLightAxisDown = { 0.0f, -1.0f, 0.0f, 0.0f };
