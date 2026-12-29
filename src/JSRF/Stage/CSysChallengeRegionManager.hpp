/* JSRF Decompilation: JSRF/Stage/CSysChallengeRegionManager.hpp
CSysChallengeRegionManager (vtable 0x001C4544), the class of g_ChallengeRegionManager: the challenge regions,
made by the mission's commands, and the members, one per CPlayer, that are tested against them.
*/

#ifndef CSYSCHALLENGEREGIONMANAGER_HPP
#define CSYSCHALLENGEREGIONMANAGER_HPP

#include <stddef.h>
#include <xtl.h>
#include "CSysBoxRegionManager.hpp" // AreaVolume, IsInVolume

// What a member is doing, by CPlayer
enum eCHALLENGESTATE {
	eCHALLENGESTATE_NONE,
	eCHALLENGESTATE_GRIND,
	eCHALLENGESTATE_WALLRIDE,
	eCHALLENGESTATE_AIRTRICK,
	eCHALLENGESTATE_TAG,       // has finished one
	eCHALLENGESTATE_UNUSED5,   // never set
	eCHALLENGESTATE_JUMP,
	eCHALLENGESTATE_LANDING
};

// What a member has to do in a step
enum eCHALLENGESTEP {
	eCHALLENGESTEP_GRINDDISTANCE,
	eCHALLENGESTEP_GRINDSECONDS,
	eCHALLENGESTEP_WALLRIDEDISTANCE,
	eCHALLENGESTEP_WALLRIDESECONDS,
	eCHALLENGESTEP_AIRTRICK,
	eCHALLENGESTEP_TAG,
	eCHALLENGESTEP_UNUSED6,    // waits for eCHALLENGESTATE_UNUSED5
	eCHALLENGESTEP_JUMP,
	eCHALLENGESTEP_LANDING,
	eCHALLENGESTEP_DONE        // the challenge is finished
};

// One step of a challenge: what a member has to do inside the volumes
struct ChallengeStep {
	UINT   kind;         // 0x00, an eCHALLENGESTEP
	float  amount;        // 0x04, the distance
	float  seconds;       // 0x08
	DWORD  unused_0x0C;
	AreaVolume * volumes; // 0x10, the volumes that count
	UINT   volumeCount;  // 0x14
	AreaVolume * failVolumes;  // 0x18, entering one of these restarts the challenge
	UINT   failCount;    // 0x1C
};
struct ChallengeSteps {
	ChallengeStep * steps; // 0x00
	UINT            count; // 0x04, read by resolveMissionBinPtrs alone
};

// What a member has done in a region
struct ChallengeProgress {
	BOOL  done;      // 0x00
	BOOL  failed;    // 0x04
	UINT  step;      // 0x08
	float time;      // 0x0C, seconds in the step
	float amount;    // 0x10
};

// A region: its steps, and one progress record per member
// (made when the member is first tested against the region)
struct ChallengeRegion {
	ChallengeSteps *     data;           // 0x00
	ChallengeProgress *  progress[32];   // 0x04, by controller index
	ChallengeRegion * *  prevNext;       // 0x84
	ChallengeRegion *    next;           // 0x88
};

// A member tested against the regions
struct ChallengeMember {
	UINT                     controllerIndex; // 0x00
	D3DVECTOR                position;        // 0x04
	int                      state;           // 0x10, an eCHALLENGESTATE
	float                    amount;          // 0x14, gathered since the last test
	ChallengeMember * *  prevNext;        // 0x18
	ChallengeMember *    next;            // 0x1C
};

struct CSysChallengeRegionManager {
	ChallengeRegion *    regions;       // 0x04
	ChallengeRegion * *  regionsTail;   // 0x08
	ChallengeMember *    members;       // 0x0C
	ChallengeMember * *  membersTail;   // 0x10

	CSysChallengeRegionManager() : regions(NULL), regionsTail(&regions), members(NULL), membersTail(&members) { }
	virtual ~CSysChallengeRegionManager();

	ChallengeRegion * AddRegion(ChallengeSteps * data);
	void freeChallengeRegion(ChallengeRegion * region);
	ChallengeMember * AddMember(UINT controllerIndex);
	void RemoveMember(ChallengeMember * member);
	void SetMemberState(ChallengeMember * member, D3DVECTOR * position, int state, float amount);
	BOOL IsInsideVolumes(D3DVECTOR * point, AreaVolume * volumes, UINT count);
	UINT IsRegionDone(ChallengeRegion * region, UINT controllerIndex);
	void ClearRegionDone(ChallengeRegion * region, UINT controllerIndex);
	UINT IsRegionFailed(ChallengeRegion * region, UINT controllerIndex);
	void ClearRegionFailed(ChallengeRegion * region, UINT controllerIndex);
	void TestMembers();
};
extern CSysChallengeRegionManager g_ChallengeRegionManager;

#endif
