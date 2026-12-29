/* JSRF Decompilation: JSRF/Menu/CGarageMusicPage.hpp
CGarageMusicPage, the page of the full garage menu with the music: the song under the cursor and the one that
plays.
*/
#ifndef CGARAGEMUSICPAGE_HPP
#define CGARAGEMUSICPAGE_HPP

#include "../Event/Action.hpp"


struct CGarageMusicPage : CActBase {
	enum {
		STATE_NEW,
		STATE_FOLLOWS_CURSOR,
		STATE_IDLE_ENDS,
		STATE_CHANGES
	};

	DWORD            unused_0x44;
	int              selected;     // 0x48, the song under the cursor
	int              previous;     // 0x4C, the song of the last frame
	BOOL             movable;      // 0x50, the cursor may move
	int              playing;      // 0x54, the song that plays
	UINT             count;        // 0x58
	D3DVECTOR        position;     // 0x5C
	CModel * pageTitle;
	CModel * songSprite;
	Motion * anim;         // 0x70, of songSprite: idleAnim or changeAnim
	Motion * changeAnim;   // 0x74
	Motion * idleAnim;     // 0x78
	float            frame;        // 0x7C, of anim
	CModel * background;
	Motion * backgroundAnim;
	float            backgroundFrame;           // of backgroundAnim
	DWORD            amount;
	float            step;
	float            flash;
	UINT             state;        // 0x98
	DWORD            unused_0x9C;

	CGarageMusicPage(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag);
	virtual ~CGarageMusicPage();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned phase);

	void StripLineBreaks(char * source, char * dest);
	void StartSongChange();
	BOOL IsMovable();

	void Exec0CoveredPause()   { Exec0Default(); }
	void DrawListCoveredPause(unsigned phase) { DrawListDefault(phase); }
};

#endif
