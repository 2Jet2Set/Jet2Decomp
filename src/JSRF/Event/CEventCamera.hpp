/* JSRF Decompilation: JSRF/Event/CEventCamera.hpp
CEventCamera, the camera of an event, and what the files of the event and of the screen fade share.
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

#include "../../MUSASHI/CQuadBatch.hpp"
extern CQuadBatch * g_quadBatch;

#include "../Hud/ScreenVertex.hpp"
// Aligned: a function that uses it and reads a stack parameter keeps a frame pointer (DrawListEvent)
extern __declspec(align(32)) ScreenVertex g_fadeQuad[2];   // of CEventCamera
extern __declspec(align(32)) ScreenVertex g_fadeManagerQuad[2];   // of CFadeManager

// The whole screen (0 and 1) and its parts for two players, three and four
extern D3DRECT g_viewports[];

#include "PlayerCamera.hpp"

// The camera and the screen fade of an event (vtable 0x001C4C88). CEventPlayer sets where it looks from and
// to; the fade's colour goes from `colour` to `target`.
struct CEventCamera : CDrawBase {
	DWORD     unused_0x98;
	DWORD     unused_0x9C;
	UINT      viewport;     // 0xA0, index in g_viewports
	BOOL      regionsFollowEye; // 0xA4, the stage is drawn as seen from `from`; else none of it
	BOOL      drawChildren; // 0xA8
	float     colour[4];    // 0xAC, (a, r, g, b)
	float     target[4];    // 0xBC
	float     speed;        // 0xCC, step of each channel
	D3DCOLOR  packed;       // 0xD0, `colour` as it is drawn
	BOOL      done;         // 0xD4, no fade runs
	D3DVECTOR from;         // 0xD8
	D3DVECTOR to;           // 0xE4
	int       roll;         // 0xF0
	int       fov;          // 0xF4
	DWORD     unused_0xF8;

	CEventCamera(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, DWORD unused);
	virtual ~CEventCamera();

	void SetFrom(D3DVECTOR * point);
	void SetTo(D3DVECTOR * point);
	void SetRoll(int newRoll);
	void SetFov(int newFov);
	void SetRegionsFollowEye(int newRegionsFollowEye);
	void SetDrawChildren(int newDrawChildren);
	void SetColour(UINT newColour);
	void StartColourFade(UINT targetColour, float step);
	DWORD PackColour(float * colour);

	virtual void Exec0Event();
	virtual void Exec1Event();
	virtual void DrawListEvent(unsigned phase);
};

#include "Event.hpp"

#include "CFadeManager.hpp"

void SetFadeStartColour(DWORD packed);
void SetFadeEndColour(DWORD packed, float fSpeed);
BOOL IsFadeOver();

#endif
