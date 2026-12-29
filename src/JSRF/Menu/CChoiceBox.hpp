/* JSRF Decompilation: JSRF/Menu/CChoiceBox.hpp
CChoiceBox, a box with two choices that the message box CTextBox and the menus make. It answers through two
integers of its creator.
*/

#ifndef CCHOICEBOX_HPP
#define CCHOICEBOX_HPP

#include "../Event/Action.hpp"
#include "../Effect/CLensFlare.hpp" // CModel
#include "../Hud/RepeatTimer.hpp" // RepeatTimer, a button that repeats when held
#include "../../MUSASHI/MMatrix.hpp"
#include "../Hud/HudLayout.hpp"
BOOL IsMessageBoxAbsent();
void showReconnectNMessage(UINT controllerId);

float TextStringWidth(float scale, char * text);
void drawText(float x, float y, float z, D3DCOLOR colour, float scaleX, float scaleY, char * str);
int rint(float x);
extern char * whichIsChosen[5];
extern UINT g_activeController;

struct CChoiceBox : CActBase {
	enum {
		STATE_NEW,
		STATE_ASKS,
		STATE_PAD_MISSING
	};

	UINT                unusedArgument;     // constructor argument
	CModel *          firstChoice;         // FileGet, the box with the first choice lit
	CModel *          secondChoice;         // the second
	CModel *          frame;         // the frame
	BYTE                pad_0x54[8];
	float               alpha;          // 0x5C, 0 at first; the draw scales it to 0-255
	int *               done;       // set to 1 when the box is closed
	int *               choice;         // 0x64, 0 or 1
	D3DVECTOR           position;       // 0x68, g_spriteOrigins[1][0]
	BYTE                pad_0x74[8];
	int                 state;
	int                 unused_0x80;
	char *              message;        // 0x84, copy of the text
	RepeatTimer  repeats[10];    // 0x88

	CChoiceBox(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, int * answer, int * choice, UINT unusedArgument, char * message, int inGarage);
	virtual ~CChoiceBox();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned phase);

	// Inline slots
	void Exec0Event()          { Exec0Default(); }
	void Exec0CoveredPause()   { Exec0Default(); }
	void Exec0FreezeCam()      { Exec0Default(); }
	void Exec0UncoveredPause() { Exec0Default(); }
	void DrawListEvent         (unsigned phase) { DrawListDefault(phase); }
	void DrawListCoveredPause  (unsigned phase) { DrawListDefault(phase); }
	void DrawListFreezeCam     (unsigned phase) { DrawListDefault(phase); }
	void DrawListUncoveredPause(unsigned phase) { DrawListDefault(phase); }

	void ReadChoiceAnyPad();
	void ReadChoiceInput();                                           // the same for the active controller
	BOOL ShowMissingPad();                                           // a disconnected pad
};

#endif
