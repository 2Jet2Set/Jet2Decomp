/* JSRF Decompilation: JSRF/Hud/CStageScores.hpp
CStageScores, the page of the full garage menu with the best scores of a stage: a preview, the name and five
rows (CBestScoreRow).
*/
#ifndef CSTAGESCORES_HPP
#define CSTAGESCORES_HPP

#include "../Event/Action.hpp"


struct CStageScores : CActBase {
	enum {
		STATE_NEW,
		STATE_START,
		STATE_RUNS = 3
	};

	UINT             page;         // 0x44, eTESTRUN
	DWORD            unused_0x48;
	int              cell;         // 0x4C, the chosen stage
	int              previous;     // 0x50, the cell that the rows were made for
	CModel * pageTitle;       // by the test run
	CModel * cellMarker;
	CModel * preview;       // by the test run
	CModel * background;
	Motion * backgroundAnim;
	float            frame;        // 0x68, of backgroundAnim
	D3DVECTOR        position;     // 0x6C
	UINT             state;
	DWORD            unused_0x7C;
	int              alpha;        // 0x80, of the lines on the buttons, 4 a frame up to 255 and from 0 again
	eACTID           children[5];  // 0x84

	CStageScores(CActBase * parent, eACTID ActID, eACTFLAG ActFlag);
	virtual ~CStageScores();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned phase);

	void Exec0CoveredPause()   { Exec0Default(); }
	void DrawListCoveredPause(unsigned phase) { DrawListDefault(phase); }

	BOOL IsStageComplete();
};

#endif
