/* JSRF Decompilation: JSRF/Player/PlayerEffects.hpp
The actions that follow the player; their functions are in PlayerEffects.cpp.
*/

#ifndef PLAYEREFFECTS_HPP
#define PLAYEREFFECTS_HPP

#include "../Event/Action.hpp"

// The effects of the player (vtable 0x001CD290): sparks, speed lines, the boost and so on. Each has its
// handle in CEffectManager, -1 for none, and a flag that says whether it shows
struct CPlayerEffects : CActBase {
	int handles[21]; // 0x44
	int active[21];  // 0x98

	CPlayerEffects(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag);
	virtual ~CPlayerEffects();

	virtual void Exec1Default();
	virtual void Exec1Event();
};

// The wind around the player (vtable 0x001CD2E0), one effect of CEffectManager by what the player does
struct CWindEffect : CActBase {
	BOOL playing; // 0x44, handle is a running effect
	int  kind;    // 0x48, of the effect, 1 to 24, 0 for none
	int  variant; // 0x4C, 1 while the player faces backwards
	int  handle;  // 0x50

	CWindEffect(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag);
	virtual ~CWindEffect();

	virtual void Exec1Default();
	virtual void Exec1Event();
};

// The ribbons behind the skates (vtables 0x001CD320 and 0x001CD3A0, alike in all else): for each side a ring
// of samples, two points across the ribbon and their alphas, drawn as a triangle strip. CFadingRibbon and
// CFadingWallrideRibbon copy one side and fade it out

#include "../../MUSASHI/CVertexBuffer.hpp"

// A sample: two points across the ribbon
struct RibbonSegment {
	D3DVECTOR a; // 0x00
	D3DVECTOR b; // 0x0C
};

// Two of these make a sample
struct RibbonVertex {
	D3DVECTOR position; // 0x00
	DWORD     colour;   // 0x0C, only the alpha
	float     u;        // 0x10, the index of the sample
	float     v;        // 0x14, 0 for a, 1 for b
};

struct CSkateRibbon : CActBase {
	D3DVECTOR      current[2][2];    // 0x44, by side, the two points as they are now
	CVertexBuffer * buffers[2];       // 0x74, by side
	RibbonSegment  segments[2][120]; // 0x7C
	int                alphas[2][120][2]; // 0x16FC, by sample, of a and b
	UINT               counts[2];        // 0x1E7C, by side
	int                unused_0x1E84[2];      // 0x1E84
	int                handles[2][2];    // 0x1E8C, in CEffectManager, -1 for none

	CSkateRibbon(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag);
	virtual ~CSkateRibbon();

	virtual void Exec1Default();
	virtual void DrawListDefault(unsigned phase);
	virtual void Exec1Event();
	virtual void DrawListEvent(unsigned phase);
};

// The fading copy of one side of a CSkateRibbon (vtable 0x001CD360)
struct CFadingRibbon : CActBase {
	RibbonSegment  segments[120];  // 0x44
	int                alphas[120][2]; // 0xB84
	UINT               count;          // 0xF44
	int                framesLeft;     // 0xF48, from 0x168 down
	int                fade;           // 0xF4C, 0x100 down to 0 in the last 60 frames
	CVertexBuffer * buffer;         // 0xF50

	CFadingRibbon(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, CSkateRibbon * source, int side);
	virtual ~CFadingRibbon();

	virtual void Exec1Default();
	virtual void DrawListDefault(unsigned phase);
	virtual void Exec1Event();
	virtual void DrawListEvent(unsigned phase);
};

struct CWallrideRibbon : CActBase {
	D3DVECTOR      current[2][2];    // 0x44, by side, the two points as they are now
	CVertexBuffer * buffers[2];       // 0x74, by side
	RibbonSegment  segments[2][120]; // 0x7C
	int                alphas[2][120][2]; // 0x16FC, by sample, of a and b
	UINT               counts[2];        // 0x1E7C, by side
	int                unused_0x1E84[2];      // 0x1E84
	int                handles[2][2];    // 0x1E8C, in CEffectManager, -1 for none

	CWallrideRibbon(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag);
	virtual ~CWallrideRibbon();

	virtual void Exec1Default();
	virtual void DrawListDefault(unsigned phase);
	virtual void Exec1Event();
	virtual void DrawListEvent(unsigned phase);
};

// The fading copy of one side of a CWallrideRibbon (vtable 0x001CD3E0)
struct CFadingWallrideRibbon : CActBase {
	RibbonSegment  segments[120];  // 0x44
	int                alphas[120][2]; // 0xB84
	UINT               count;          // 0xF44
	int                framesLeft;     // 0xF48
	int                fade;           // 0xF4C
	CVertexBuffer * buffer;         // 0xF50

	CFadingWallrideRibbon(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, CWallrideRibbon * source, int side);
	virtual ~CFadingWallrideRibbon();

	virtual void Exec1Default();
	virtual void DrawListDefault(unsigned phase);
	virtual void Exec1Event();
	virtual void DrawListEvent(unsigned phase);
};

// An effect for a trick, a hit, a pickup or an item, tied to a point of the player (vtable 0x001CD420)
struct CAttachedEffect : CActBase {
	int handle;   // 0x44, from CEffectManager::CreateEffect
	int point;    // 0x48, ePLAYERPOINT
	int type;     // 0x4C, of the effect; 0x12 points along CPlayer::upDirection

	CAttachedEffect(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, int type, int point);
	virtual ~CAttachedEffect();

	virtual void Exec0Default();
	virtual void Exec0Event();
};

#endif
