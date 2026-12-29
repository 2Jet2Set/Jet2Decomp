/* JSRF Decompilation: JSRF/Menu/CStageGoalsPage.hpp
Declarations for the object at 0x00114FD0 (see CStageGoalsPage.cpp): the action CStageGoalsPage
(vtable 0x001D2B68, 16 slots, 0x100 bytes), the goals of one stage in the pause menu: a
background of sprites, the main goal of the stage and up to five more, each drawn on a
sprite that is greyed by its flag. It is created by the pause screen
(CPauseScreen, PauseScreen) with the index of the stage and a word of flags, and deletes
itself when that object is gone.
*/

#ifndef CSTAGEGOALSPAGE_HPP
#define CSTAGEGOALSPAGE_HPP

#include "../Hud/CCaption.hpp"   // CCaption, CModel, Motion, FileGet
#include "CUncoveredPauseMenu.hpp"   // g_spriteOrigin, g_Language, TextStringWidth
#include "../../MUSASHI/MMatrix.hpp"

// The goals of the stages by language: six strings per stage (the main goal, then five more)
extern char * (* g_stageGoals[5])[84];
// By language: the positions of the grey marks of the lines (12 bytes each, the first is the title's),
// and the hint at the foot of the screen
extern D3DVECTOR * g_pausePositions[5];
extern char * g_backLineTexts[5];

void drawText(float x, float y, float z, D3DCOLOR colour, float scaleX, float scaleY, char * str);

struct CStageGoalsPage : CDrawBase {
	CModel *  noiseBottom;      // 0x98, FileGet(eFILETYPE_SPRNORM, 0, 1, 4)
	CModel *  graffitiBand;           // 0x9C, 0x9F
	CModel *  linesBand;                // 0xA0, 0xA1... drawn when the lines are
	CModel *  title;            // 0xA4, 0xA1
	CModel *  lines[5];         // 0xA8, 0xA2-0xA6
	CModel *  arrows;                   // 0xBC, 0x9E
	CModel *  clearedStamp;     // 0xC0, 0xFF
	CModel *  corners;                  // 0xC4, 0x6B
	Motion *  anim;           // 0xC8, FileGet(eFILETYPE_SPRNORM, 0, 2, 0x12)
	float             frame;          // 0xCC
	CModel *  background;             // 0xD0, 0x80
	DWORD             unused_0xD4;
	float             unused_0xD8;         // 1.0
	float             unused_0xDC;         // 0.5
	DWORD             unused_0xE0;
	int               stage;          // 0xE4, constructor argument 4
	DWORD             flags;          // 0xE8, constructor argument 5: bit 25 greys the title, bits 26-30 the lines
	D3DVECTOR         position;       // 0xEC, g_spriteOrigin
	DWORD             unused_0xF8;
	DWORD             unused_0xFC;

	CStageGoalsPage(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, int stage, DWORD flags); // 0x00115510
	virtual ~CStageGoalsPage();                                  // 0x00114FD0, scalar deleting destructor 0x00115750
	virtual void Exec0CoveredPause();                              // 0x00114FE0
	virtual void DrawListCoveredPause(unsigned phase);           // 0x00115030

	// Inline slots (the events and the frozen camera call Exec0Default; the frozen camera draws nothing)
	void Exec0Event()                    { Exec0Default(); }
	void Exec0FreezeCam()                { Exec0Default(); }
	void DrawListFreezeCam(unsigned)     { }
};

#endif
