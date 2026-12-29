/* JSRF Decompilation: JSRF/Player/CPlayerStandIn.hpp
CPlayerStandIn (vtable 0x001CD088), the holder of a player that the program moves, made by CCanThrow,
CCanCatch and LoadEventData: it takes the PlayerStart of a free slot (4 to 31) and passes its calls on to the
player of that slot. Its functions are in PlayerHelpers.cpp.
*/

#ifndef CPLAYERSTANDIN_HPP
#define CPLAYERSTANDIN_HPP

#include "../Event/Action.hpp"

struct TalkCharRecord;
struct CModel;
struct Motion;

struct CPlayerStandIn {
	TalkCharRecord * record;  // 0x04
	eACTID               stateID; // 0x08, -1 when no slot was free

	// The callers pass a fourth argument (0) that is not used
	CPlayerStandIn(UINT charId, D3DVECTOR * position, int * rotationAngles, int unused);
	virtual ~CPlayerStandIn();

	void     PlayAnimation(int animation);
	void     SetPose(Motion * pose, float blendSeconds, float frame);
	void     SetPartModels(int model0, int model1, int model2);
	void     SetReplacementModels(CModel * model0, CModel * model1, CModel * model2);
	int      IsAnimationDone();
	void     PlacePlayerAt(D3DVECTOR * position, int * angles, float speed, float stickLean);
};

#endif
