/* JSRF Decompilation: JSRF/Hud/CTargetMarker.hpp
CTargetMarker, the marker on the screen at a point (one of g_pointRegistry, or a mark of a tag). It shrinks
from ten times its size to its own and plays its animation in a loop.
*/

#ifndef CTARGETMARKER_HPP
#define CTARGETMARKER_HPP

#include "CPlayerBubble.hpp"   // the sprite types, FileGet

// The owner of the windows 0x115E-0x1162 is the class CMissionWindow (vtable 0x001D2020, CMissionWindow.hpp)

struct CTargetMarker : CActBase {
	enum {
		STATE_NEW,
		STATE_SHRINKS = 2,
		STATE_SHOWN,
		STATE_GROWS = 5,   // nothing sets it
		STATE_ENDS
	};

	enum {
		FLAG_ALWAYS_SHOWN = 1 << 30,
		FLAG_STAYS        = 1 << 31  // where the point is now
	};

	DWORD             flags;         // 0x44, constructor argument 6: bit 31 clear follows the position at target, bit 30 shows the sprite
	int               state;         // 0x48
	int               player;        // 0x4C, the owner's viewport (CMissionWindow::GetViewportIndex)
	CModel *  sprite;          // 0x50, FileGet(eFILETYPE_SPRNORM, 0, 1, 0x3A)
	Motion *  animation;     // 0x54, FileGet(eFILETYPE_SPRNORM, 0, 2, 5)
	float             frame;         // 0x58
	float             speed;         // 0x5C, frames per step: 1, or 2 (SetPace)
	DWORD             colour;        // 0x60, tint of the sprite
	float             alpha;         // 0x64, 0 to 1
	float             alphaStep;     // 0x68, 1 / 15
	D3DVECTOR *       target;        // 0x6C, constructor argument 5 (when bit 31 of flags is clear)
	D3DVECTOR         position;      // 0x70, copy of the position
	float             screen[2];     // 0x7C, the position on the screen (CMGameGL slot 0x90)
	float             scale;         // 0x84, 10 at first, 1 in the end
	UINT              counter;       // 0x88
	D3DVECTOR         offset;        // 0x8C, (-32, 24, 1220)
	eACTID            ownerId;       // 0x98, constructor argument 4

	// The plain action constructor, in the class as CExplosion has it; nothing here calls it, but being in
	// the class it holds the scalar deleting destructor back behind the destructor.
	// Layout: stand-in (a constructor nothing calls, kept to hold the scalar deleting destructor back)
	CTargetMarker(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag) : CActBase(lpParent, ActID, ActFlag) {}
	CTargetMarker(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, eACTID ownerId, D3DVECTOR * position, DWORD flags);
	virtual ~CTargetMarker();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned phase);

	// Inline slots (the Exec0 passes of the other states call Exec0Default; the draw slots are the base body)
	void Exec0Event()          { Exec0Default(); }
	void Exec0CoveredPause()   { Exec0Default(); }
	void Exec0FreezeCam()      { Exec0Default(); }
	void Exec0UncoveredPause() { Exec0Default(); }

	void EndSprite();
	void SetPace(BOOL fast);
	void PlaceSprite(float * out);
};

#endif
