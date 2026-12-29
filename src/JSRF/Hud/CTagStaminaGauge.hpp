/* JSRF Decompilation: JSRF/Hud/CTagStaminaGauge.hpp
CTagStaminaGauge, a gauge on the screen at the tag the player is on: what is left of the tag's stamina, red
when little is left.
*/

#ifndef CTAGSTAMINAGAUGE_HPP
#define CTAGSTAMINAGAUGE_HPP

#include "SoulNumber.hpp"   // the quad object, the tables of glyphs
#include "CPlayerBubble.hpp"   // the sprite types, FileGet
#include "../Mission/CTalkEvent.hpp"   // PlayerCamera

struct CTagStaminaGauge : CActBase {
	DWORD             unused_0x44;
	int               player;         // 0x48, the viewport of the camera (PlayerCamera::GetViewportIndex), set by the draw
	CModel *  sprites[3];       // 0x4C, FileGet(eFILETYPE_SPRNORM, 0, 1, 0xFB + n), picked by the lastTagKind of the player
	Motion *  animation;      // 0x58, FileGet(eFILETYPE_SPRNORM, 0, 2, 0x2C)
	D3DVECTOR         offset;         // 0x5C, (-32, 24, 1220)
	D3DVECTOR         unused_0x68;              // zero
	float             screen[2];      // 0x74, the place of the tag on the screen (CMGameGL slot 0x90)

	CTagStaminaGauge(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag); // 0x00104E00
	virtual ~CTagStaminaGauge();                                    // 0x00104EE0, scalar deleting destructor 0x00105050
	virtual void DrawListDefault(unsigned phase);                // 0x00105070

	// Inline slots (the Exec0 passes of the other states call Exec0Default, the base no-op)
	void Exec0Event()          { Exec0Default(); }
	void Exec0CoveredPause()   { Exec0Default(); }
	void Exec0FreezeCam()      { Exec0Default(); }
	void Exec0UncoveredPause() { Exec0Default(); }

	void PlaceSprite(float * out);
};

#endif
