/* JSRF Decompilation: JSRF/Menu/CStageGoalsPage.hpp
CStageGoalsPage, the page of the pause screen (CPauseScreen) with the goals of a stage: the main one and up to
five more, those that are done greyed and stamped. It deletes itself when the pause screen is gone.
*/

#ifndef CSTAGEGOALSPAGE_HPP
#define CSTAGEGOALSPAGE_HPP

#include "../Hud/CCaption.hpp"   // CCaption, CModel, Motion, FileGet
#include "CUncoveredPauseMenu.hpp"   // g_Language, TextStringWidth
#include "../../MUSASHI/MMatrix.hpp"

#include "PauseScreenTables.hpp"

void drawText(float x, float y, float z, D3DCOLOR colour, float scaleX, float scaleY, char * str);

// CStageGoalsPage::flags, which goals of the stage are done
enum eGOALFLAG {
	eGOALFLAG_MAINDONE   = 1 << 25,
	eGOALFLAG_FIFTHDONE  = 1 << 26,
	eGOALFLAG_FOURTHDONE = 1 << 27,
	eGOALFLAG_THIRDDONE  = 1 << 28,
	eGOALFLAG_SECONDDONE = 1 << 29,
	eGOALFLAG_FIRSTDONE  = 1 << 30,
	eGOALFLAG_SHOWFIVE   = 1 << 31  // the five others
};

struct CStageGoalsPage : CDrawBase {
	CModel *  noiseBottom;      // 0x98
	CModel *  graffitiBand;           // 0x9C
	CModel *  linesBand;                // 0xA0, drawn when the lines are
	CModel *  title;            // 0xA4
	CModel *  lines[5];         // 0xA8
	CModel *  arrows;                   // 0xBC
	CModel *  clearedStamp;     // 0xC0
	CModel *  corners;                  // 0xC4
	Motion *  anim;           // 0xC8
	float             frame;          // 0xCC
	CModel *  background;             // 0xD0
	DWORD             unused_0xD4;
	float             unused_0xD8;
	float             unused_0xDC;
	DWORD             unused_0xE0;
	int               stage;          // 0xE4
	DWORD             flags;          // 0xE8, eGOALFLAG
	D3DVECTOR         position;       // 0xEC
	DWORD             unused_0xF8;
	DWORD             unused_0xFC;

	CStageGoalsPage(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, int stage, DWORD flags);
	virtual ~CStageGoalsPage();
	virtual void Exec0CoveredPause();
	virtual void DrawListCoveredPause(unsigned phase);

	void Exec0Event()                    { Exec0Default(); }
	void Exec0FreezeCam()                { Exec0Default(); }
	void DrawListFreezeCam(unsigned)     { }
};

#endif
