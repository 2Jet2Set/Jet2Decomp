/* JSRF Decompilation: JSRF/Event/CEventCamera.hpp
Declarations for the objects 0x000239D0-0x000246FF, shared by CEventCamera.cpp
(CEventCamera, the camera and screen fade of an event), Event.cpp
(Event, the action that makes CEventCamera and CEventPlayer),
CFadeManager.cpp and FadeManagerExec.cpp (CFadeManager, the screen fade of the
game; the class is in CFadeManager.hpp).
*/

#ifndef CEVENTCAMERA_HPP
#define CEVENTCAMERA_HPP

#include <string.h>
#include "Action.hpp"
#include "EventPlayerTypes.hpp"   // CEventPlayer
#include "../../MUSASHI/MMatrix.hpp"
#include <xtl.h>

BOOL PauseAllSounds(int paused);
extern DWORD g_ownsEventFile;

float __cdecl fmin(float a, float b);
float __cdecl fmax(float a, float b);

extern BOOL g_alphaBlendEnabled;
extern int  g_texIndexPerStage[4];

#include "CSunFlareSpawner.hpp"

// The batch of quads g_quadBatch
#include "../../MUSASHI/CQuadBatch.hpp"
extern CQuadBatch * g_quadBatch;

#include "../Hud/ScreenVertex.hpp"
// Aligned: a function that uses it and reads a stack parameter keeps a frame pointer (DrawListEvent)
extern __declspec(align(32)) ScreenVertex g_fadeQuad[2];   // CEventCamera
extern __declspec(align(32)) ScreenVertex g_fadeManagerQuad[2];   // CFadeManager

// Viewports by index (D3DRECT, 0x10 bytes)
extern D3DRECT g_viewports[];

// PlayerCamera has the body of PackColour (0x000A4CF0); the callers of the other
// classes are the same function folded into it
#include "PlayerCamera.hpp"

// The camera and screen fade of an event (id 0x1DDC, vtable 0x001C4C88, 0xFC
// bytes). The camera looks from `from` to `to` (set by CEventPlayer) and the
// colour fades from `colour` to `target` by `speed` a frame.
struct CEventCamera : CDrawBase {
	DWORD     unused_0x98;
	DWORD     unused_0x9C;
	UINT      viewport;     // 0xA0, index in g_viewports
	BOOL      regionsFollowEye; // 0xA4, the visible stage regions are taken from `from`
	BOOL      drawChildren; // 0xA8
	float     colour[4];    // 0xAC, current fade colour (a, r, g, b)
	float     target[4];    // 0xBC
	float     speed;        // 0xCC
	D3DCOLOR  packed;       // 0xD0, `colour` packed
	BOOL      done;         // 0xD4, colour reached target
	D3DVECTOR from;         // 0xD8
	D3DVECTOR to;           // 0xE4
	int       roll;         // 0xF0, for LookAt
	int       fov;          // 0xF4
	DWORD     unused_0xF8;

	CEventCamera(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, DWORD unused);   // 0x00024150
	virtual ~CEventCamera();                                                           // 0x000239D0, scalar deleting destructor 0x00024220

	void SetFrom(D3DVECTOR * point);
	void SetTo(D3DVECTOR * point);
	void SetRoll(int newRoll);
	void SetFov(int newFov);
	void SetRegionsFollowEye(int newRegionsFollowEye);
	void SetDrawChildren(int newDrawChildren);
	void SetColour(UINT newColour);
	void StartColourFade(UINT targetColour, float step);
	DWORD PackColour(D3DVECTOR4 * v);               // folded into PlayerCamera::PackColour (0x000A4CF0)

	virtual void Exec0Event();                      // 0x00023C50
	virtual void Exec1Event();                      // 0x00023F10
	virtual void DrawListEvent(unsigned phase);   // 0x00023F20
};

#include "Event.hpp"

#include "CFadeManager.hpp"

void SetFadeStartColour(DWORD packed);
void SetFadeEndColour(DWORD packed, float fSpeed);
BOOL IsFadeOver();

#endif
