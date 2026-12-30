/* JSRF Decompilation: JSRF/Effect/LightStack.hpp
LightStack, five light settings of which the top one is in use.
*/

#ifndef LIGHTSTACK_HPP
#define LIGHTSTACK_HPP

#include <xtl.h>
#include "../../MUSASHI/MMatrix.hpp"

struct LightSettings {
	BOOL      partLights;        // lightDirection2 is in use
	D3DCOLOR  lightColour;     // 0x04
	D3DCOLOR  ambient;         // 0x08
	float     lightValue;
	D3DVECTOR4 lightDirection1;   // 0x10
	D3DVECTOR4 rotationDirection; // the direction of the light for the MUSASHI light vectors
	D3DVECTOR4 lightDirection2;   // 0x30
	UINT      shadowColour1;      // 0x40
	UINT      shadowSpecular1;
	UINT      shadowColour2;      // 0x48
	UINT      shadowSpecular2;
	BOOL      fogEnable;       // 0x50
	DWORD     fog[3];          // 0x54, the colour and the two words of the fog table
	float     fogDensity;      // 0x60
	DWORD     characterLightIndex; // passed to CTextureSlots::SetCharacterLightIndex
	DWORD     stageLightIndex;     // passed to CTextureSlots::SetStageLightIndex
	DWORD     animGroup;                 // passed to SetStageAnimGroup
};
struct LightStack {
	LightSettings   parts[5];
	UINT            partIndex;   // 0x230, index of the current part
	D3DMATRIX       savedMatrix; // stored by LoadLightSettings, read by nothing
	LightSettings * currentPart; // 0x274
	LightSettings * basePart;    // 0x278

	LightStack();
	~LightStack() { }

	void  LoadLightSettings(D3DVECTOR * position);
	// The light's value at a place; region -1 when it is not known
	float LightValue(D3DVECTOR * position, int region);
	void  PushPart();
	// Copies the default part to out; uses nothing of this object
	void  CopyDefaultPart(LightSettings * out);
	void  SetBasePart(LightSettings * settings);
	void  SetPart(LightSettings * settings);
	void  RotateLightVectors();
	void  ApplyPartLights(BOOL secondDirection);
	void  PopPart();
};
extern LightStack g_lightStack;

// White light from the front and no fog, for what is drawn over the scene; PopPart takes it away again.
// It declares light for the block it stands in.
#define PUSH_FRONT_LIGHT(ambientColour) \
	LightSettings light = *g_lightStack.currentPart; \
	light.lightDirection1.x = 0.0f; \
	light.lightDirection1.y = 0.0f; \
	light.lightDirection1.z = 1.0f; \
	light.fogEnable = FALSE; \
	light.lightColour = 0xFFFFFF; \
	light.ambient = (ambientColour); \
	g_lightStack.PushPart(); \
	g_lightStack.SetPart(&light); \
	g_lightStack.ApplyPartLights(FALSE);

#define g_lightBasePtr (g_lightStack.basePart)

extern D3DVECTOR4 g_partLightAxisX;
extern D3DVECTOR4 g_partLightAxisDown;

#endif
