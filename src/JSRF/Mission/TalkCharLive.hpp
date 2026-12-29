/* JSRF Decompilation: JSRF/Mission/TalkCharLive.hpp
TalkCharLive, the action that places the players of a talk character and its marker point.
*/

#ifndef TALKCHARLIVE_HPP
#define TALKCHARLIVE_HPP

#include "../Event/Action.hpp"
#include "RacePathManager.hpp" // TalkCharacter, CTalkRegistry
#include "../Player/CPlayer.hpp" // CPlayerInput
#include "../Stage/CPointRegistry.hpp" // CPointRegistry
#include "../../MUSASHI/MMatrix.hpp"

// What a TalkCharLive hands to a player through eGLOBAL_PLAYERSTART_BASE
struct TalkCharRecord {
	DWORD     state;  // ePLAYERINPUT_TALKWAIT
	DWORD     startFlags;
	DWORD     speedAtStart;
	D3DVECTOR position;  // 0x0C, of the matrix
	int       startAngles[3]; // of the matrix
	DWORD     movementState;  // MOVESTATE_TALKWAIT
	DWORD     recordOffset;
	DWORD     inputRecord;
	DWORD     path;
};

// vtable 0x001CC158
struct TalkCharLive : CActBase {
	int                  id;      // 0x44, from CTalkRegistry::AddTalkCharacter
	BYTE                 pad_0x48[0x0C];
	UINT                 count;   // 0x54, of the players
	eACTID *             actIds;  // 0x58, CPlayerInput by player, -1 for none
	TalkCharRecord * records; // 0x5C
	BOOL                 talking; // shows the marker
	int                  marker;  // 0x64, in CPointRegistry

	TalkCharLive(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, TalkCharacter * talkChar, UINT talkCharIndex, UINT talkEvent);
	virtual ~TalkCharLive();
	virtual void Exec0Default();

	void StartTalk(D3DVECTOR * target);
	void StopTalk();
	void SetTalking(D3DVECTOR * target, BOOL talking);
};

int newTalkCharLive(struct CMission * mssn, TalkCharacter * talkChar, UINT talkCharIndex, UINT talkEvent);

// Of the current matrix
void MatrixAngles(int * angles);

#endif
