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
	int               player;         // 0x48, the viewport of the camera
	CModel *  sprites[3];       // 0x4C, by CPlayer::lastTagKind
	Motion *  animation;      // 0x58
	D3DVECTOR         offset;         // 0x5C, (-32, 24, 1220)
	D3DVECTOR         unused_0x68;
	float             screen[2];      // 0x74, of the tag

	CTagStaminaGauge(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag);
	virtual ~CTagStaminaGauge();
	virtual void DrawListDefault(unsigned phase);

	void Exec0Event()          { Exec0Default(); }
	void Exec0CoveredPause()   { Exec0Default(); }
	void Exec0FreezeCam()      { Exec0Default(); }
	void Exec0UncoveredPause() { Exec0Default(); }

	void PlaceSprite(D3DVECTOR * out);
};

#endif
