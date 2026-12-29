/* JSRF Decompilation: JSRF/Menu/CItemPicture.hpp
CItemPicture, the picture of the item that the player of a window holds (one of eleven, on a background),
faded in, pulsed and faded out.
*/

#ifndef CITEMPICTURE_HPP
#define CITEMPICTURE_HPP

#include "../Hud/CTargetMarker.hpp"   // CMissionWindow, and the models (CModel)

// Where the pictures sit, by player + 4 * the number of cameras
extern D3DVECTOR g_itemPictureOffsets[20];

struct CItemPicture : CActBase {
	enum {
		STATE_NEW,
		STATE_SHOWN = 2,
		STATE_FADES_IN,
		STATE_PULSES,
		STATE_RESTS,              // between the pulses
		STATE_FADES_OUT_FOR_NEXT,
		STATE_FADES_OUT,
		STATE_ROULETTE
	};

	CModel *  models[12];    // 0x44, by item; [8] to [11] are 0x45, 0x46, 0x3B and 0x47 of SprNorm
	int         current;     // 0x74, the item that is held, -1 for none
	int         previous;    // 0x78, the item of the last step
	int         shown;       // 0x7C, the item whose model is drawn
	int         rouletteItem; // 0x80, the item the roulette is at, -1 while it stands
	int         player;      // 0x84, the owner's viewport
	DWORD       unused_0x88;
	UINT        state;       // 0x8C
	UINT        counter;     // 0x90
	float       alpha;       // 0x94
	float       alpha2;      // 0x98
	float       pulse;       // 0x9C
	int         pulses;      // 0xA0
	float       scale;       // 0xA4, 1, or 1.4 with two cameras or more
	D3DVECTOR   offset;      // 0xA8, (-32, 24, 1220)
	eACTID      ownerId;     // 0xB4

	CItemPicture(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, eACTID ownerId);
	virtual ~CItemPicture();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned phase);

	void Exec0Event()          { Exec0Default(); }
	void Exec0CoveredPause()   { Exec0Default(); }
	void Exec0FreezeCam()      { Exec0Default(); }
	void Exec0UncoveredPause() { Exec0Default(); }

	void SetRoulette(int stop);
	BOOL IsRouletteIdle();
	void FollowHeldItem();
};

#endif
