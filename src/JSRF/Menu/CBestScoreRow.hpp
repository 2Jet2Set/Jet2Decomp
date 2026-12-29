/* JSRF Decompilation: JSRF/Menu/CBestScoreRow.hpp
CBestScoreRow, a row of the best-score list of a stage in the full garage menu. The page CStageScores makes
five of them, one per rank.
*/
#ifndef CBESTSCOREROW_HPP
#define CBESTSCOREROW_HPP

#include "../Event/Action.hpp"
#include "../Files/SaveData.hpp"

struct CBestScoreRow : CActBase {
	enum {
		STATE_NEW,
		STATE_START,
		STATE_RUNS = 3
	};

	DWORD         unused_0x44;
	UINT          stage;        // 0x48, index in g_iStageIndexToId
	UINT          row;          // 0x4C, the rank, from 0
	int           kind;         // 0x50, eTESTRUN of the list
	DWORD         stageId;      // 0x54
	ePLAYERCHARID character;    // 0x58, who made the score
	DWORD         score;        // 0x5C, points, or frames
	DWORD         scoreRank;    // 0x60, of a Jet Tech score
	DWORD         timeRank;     // 0x64, of a time
	DWORD         date;         // 0x68, month in the high word, day in the low
	DWORD         frames;       // 0x6C, the score as a time
	UINT          minutes;      // 0x70, of the time
	UINT          seconds;      // 0x74
	int           hundredths;   // 0x78
	CModel *    rowFrame;
	CModel *    portrait;       // 0x80
	float         matrix[16];   // 0x84, the place of the portrait
	D3DVECTOR     position;     // 0xC4
	UINT          state;        // 0xD0
	DWORD         unused_0xD4;

	CBestScoreRow(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, int rank, int testRun, UINT stgIndex);
	virtual ~CBestScoreRow();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned phase);

	void SplitTime();

	void Exec0CoveredPause()   { Exec0Default(); }
	void DrawListCoveredPause(unsigned phase) { DrawListDefault(phase); }
};

#endif
