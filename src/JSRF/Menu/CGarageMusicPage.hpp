/* The child of page 5 (the garage music) of the full garage menu CRoboyMenuFull (vtable 0x001D8F88, 0xA0 bytes,
GarageMusicPage): the song under the cursor and the song that plays. */
#ifndef CGARAGEMUSICPAGE_HPP
#define CGARAGEMUSICPAGE_HPP

#include "../Event/Action.hpp"


struct CGarageMusicPage : CActBase {
	DWORD            unused_0x44;
	int              selected;     // 0x48, song under the cursor
	int              previous;     // 0x4C, the song of the last frame
	BOOL             movable;      // 0x50, set when the cursor may move to another song (IsMovable)
	int              playing;      // 0x54, the song that plays
	UINT             count;        // 0x58, number of songs
	D3DVECTOR        position;     // 0x5C
	CModel * pageTitle;
	CModel * songSprite;       // FileGet(eFILETYPE_GARAGE, 0, 2, 0x40)
	Motion * anim;         // 0x70, the animation of songSprite: +0x78 or +0x74
	Motion * changeAnim;   // 0x74, FileGet(eFILETYPE_GARAGE, 0, 3, 2)
	Motion * idleAnim;     // 0x78, FileGet(eFILETYPE_GARAGE, 0, 3, 3)
	float            frame;        // 0x7C, of anim
	CModel * background;             // FileGet(eFILETYPE_GARAGE, 0, 2, 0x3F)
	Motion * backgroundAnim;           // FileGet(eFILETYPE_GARAGE, 0, 3, 0)
	float            backgroundFrame;           // frame of backgroundAnim
	DWORD            amount;
	float            step;
	float            flash;
	UINT             state;        // 0x98, 0 starts, 1 follows the cursor, 2 ends idleAnim, 3 runs changeAnim and starts the song
	DWORD            unused_0x9C;

	CGarageMusicPage(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag);   // 0x0011F3C0
	virtual ~CGarageMusicPage();                                       // 0x0011F530, scalar deleting destructor 0x0011F7B0
	virtual void Exec0Default();                                   // 0x0011F540
	virtual void DrawListDefault(unsigned phase);                // 0x0011F7D0

	void StripLineBreaks(char * source, char * dest);
	void StartSongChange();
	BOOL IsMovable();

	// Not overridden: execute and draw as in the Default state. Inline (COMDAT),
	// folded by the linker into 0x000AECC0 and 0x000B3DE0.
	void Exec0CoveredPause()   { Exec0Default(); }
	void DrawListCoveredPause(unsigned phase) { DrawListDefault(phase); }
};

#endif
