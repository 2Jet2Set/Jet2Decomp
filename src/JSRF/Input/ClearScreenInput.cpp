/* JSRF Decompilation: JSRF/Input/ClearScreenInput.cpp
What the A button does on CClearScreen.
*/

#include "../Menu/CEndingScene.hpp"
#include "PadHost.hpp"


// Address: 0x00072990
// Status: matching
BOOL CClearScreen::IsAPressed() {
	BOOL pressed = FALSE;
	if (g_inputs[this->controllerId].pressedButtonMask & ePAD_A) {
		pressed = TRUE;
	}
	return pressed;
}

// Address: 0x000729B0
// Status: matching
void CClearScreen::FinishChildren() {
	this->revealFlags |= eCLEARREVEAL_ALLATONCE;
	if (this->childIds[0] != 0) {
		CRankRoulette * a = (CRankRoulette *)g_lpActMan->GetAction(this->childIds[0]);
		if (a != NULL) {
			a->StopAtRank();
		}
	} else if (this->options & eCLEAROPTION_TIMERANK) {
		this->childIds[0] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONOVERLAYCHILD_MIN, eACTID_MISSIONOVERLAYCHILD_MAX);
		new CRankRoulette(this, this->childIds[0], (eACTFLAG)(eACTFLAG_SORTED2 | eACTFLAG_AFTERSORTED2), this->timeRank, 0);
	} else if (this->options & eCLEAROPTION_SCORERANK) {
		this->childIds[0] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONOVERLAYCHILD_MIN, eACTID_MISSIONOVERLAYCHILD_MAX);
		new CRankRoulette(this, this->childIds[0], (eACTFLAG)(eACTFLAG_SORTED2 | eACTFLAG_AFTERSORTED2), this->scoreRank, 0);
	}
	if (this->childIds[1] != 0) {
		CResultCounters * b = (CResultCounters *)g_lpActMan->GetAction(this->childIds[1]);
		if (b != NULL) {
			b->FinishRows();
		}
	} else if (this->options & eCLEAROPTION_TAGCOUNTS) {
		this->childIds[1] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONOVERLAYCHILD_MIN, eACTID_MISSIONOVERLAYCHILD_MAX);
		new CResultCounters(this, this->childIds[1], (eACTFLAG)(eACTFLAG_SORTED2 | eACTFLAG_AFTERSORTED2), 0, 0);
	} else if (this->options & eCLEAROPTION_FLAGCOUNTS) {
		this->childIds[1] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONOVERLAYCHILD_MIN, eACTID_MISSIONOVERLAYCHILD_MAX);
		new CResultCounters(this, this->childIds[1], (eACTFLAG)(eACTFLAG_SORTED2 | eACTFLAG_AFTERSORTED2), 1, 0);
	}
}
