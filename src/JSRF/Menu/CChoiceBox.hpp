/* JSRF Decompilation: JSRF/Menu/CChoiceBox.hpp
CChoiceBox, a box with two choices that the message box CTextBox and the menus make. It answers through two
integers of its creator.
*/

#ifndef CCHOICEBOX_HPP
#define CCHOICEBOX_HPP

#include "../Event/Action.hpp"
#include "../Input/PadHost.hpp"
#include "../../MUSASHI/MMath.hpp"
#include "../Hud/CTextRenderer.hpp"
#include "../Files/MotionFile.hpp"
#include "../Actor/CSysPortalManager.hpp"
#include "../Effect/CLensFlare.hpp" // CModel
#include "../Hud/RepeatTimer.hpp" // RepeatTimer, a button that repeats when held
#include "../../MUSASHI/MMatrix.hpp"
#include "../Hud/HudLayout.hpp"

extern char * g_whichIsChosen[5];

struct CChoiceBox : CActBase {
	enum {
		CHOICE_YES,
		CHOICE_NO   // also with B or back
	};

	enum {
		STATE_NEW,
		STATE_ASKS,
		STATE_PAD_MISSING
	};

	UINT                unusedArgument;
	CModel *          firstChoice;         // yes, lit when chosen
	CModel *          secondChoice;         // no
	CModel *          frame;
	DWORD               unused_0x54[2];
	float               alpha;          // 0x5C, 0 to 1
	int *               done;       // is set to 1 when the box closes
	int *               choice;         // 0x64, is set to a CHOICE_
	D3DVECTOR           position;       // 0x68
	DWORD               unused_0x74[2];
	int                 state;
	int                 unused_0x80;
	char *              message;        // 0x84, a copy
	RepeatTimer  repeats[10];    // 0x88

	CChoiceBox(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, int * answer, int * choice, UINT unusedArgument, char * message, int inGarage);
	virtual ~CChoiceBox();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned phase);

	void Exec0Event()          { Exec0Default(); }
	void Exec0CoveredPause()   { Exec0Default(); }
	void Exec0FreezeCam()      { Exec0Default(); }
	void Exec0UncoveredPause() { Exec0Default(); }
	void DrawListEvent         (unsigned phase) { DrawListDefault(phase); }
	void DrawListCoveredPause  (unsigned phase) { DrawListDefault(phase); }
	void DrawListFreezeCam     (unsigned phase) { DrawListDefault(phase); }
	void DrawListUncoveredPause(unsigned phase) { DrawListDefault(phase); }

	void ReadChoiceAnyPad();
	void ReadChoiceInput();                                           // the active controller's
	BOOL ShowMissingPad();
};

#endif
