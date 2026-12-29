/* JSRF Decompilation: JSRF/Files/CFlagList.hpp
CFlagList, the action with the flags of a flag-collecting mission, and the functions that reach it.
*/

#ifndef CFLAGLIST_HPP
#define CFLAGLIST_HPP

#include "../Event/Action.hpp"
#include "../Player/CPlayer.hpp" // ColliderSphereQuery, CModel
#include <xtl.h>

// A flag of the mission file
struct MissionBinFlag {
	D3DVECTOR position;
	DWORD     unused_0x0C;
};
struct MissionBinFlagList {
	MissionBinFlag * flags;
	UINT             count;
};

// One flag
struct Flag {
	D3DVECTOR           position;
	int                 controllerIndex; // 0x0C, -1 until a player takes the flag
	int                 team;            // 0x10, -1 until taken
	int                 regionHandle;    // 0x14, from CStageRegions::FindRegion
	UINT                state;           // 0x18, 0 not yet its turn, 1 waiting, 2 taken (shrinks), 3 gone
	float               frame;           // 0x1C, animation frame of the model
	BOOL                drawn;           // 0x20, set when the model was drawn
	UINT                countdown;       // 0x24, frames the taken flag shrinks (starts at 30)
	float               scaleX;          // 0x28
	float               scaleY;          // 0x2C
	float               fade;            // 0x30
	float               light;           // 0x34, from LightStack::LightValue
	ColliderSphereQuery query;           // 0x38
};

// The flags are taken in order: only the one at nextFlag waits to be touched.
struct CFlagList : CActBase {
	UINT            nextFlag;   // 0x44, number of flags taken so far
	UINT            count;      // 0x48
	DWORD           unused_0x4C;   // not set by the constructor
	Flag *          flags;      // 0x50
	CModel * model;       // 0x54, FileGet(eFILETYPE_MISC, 0, 1, 0x10)
	void *          modelMotion; // 0x58, FileGet(eFILETYPE_MISC, 0, 4, 7)

	CFlagList(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, MissionBinFlagList * lpBinFlagList);
	virtual ~CFlagList();

	virtual void Exec0Default();
	virtual void Exec1Default();
	virtual void DrawListDefault(unsigned phase);

	int  GetFlagFade(float * out);
	BOOL TakeFlag(int controllerIndex, int team, UINT flagIndex);
};

void SpawnFlags(CActBase * mssn, MissionBinFlagList * lpFlagList);
void DeleteFlagList();
BOOL GiveActiveFlag(UINT controllerIndex, int team, UINT flagIndex);
UINT PlayerFlagCount(UINT controllerIndex);
UINT TeamFlagCount(UINT team);
BOOL CurrentFlagPosition(D3DVECTOR * out);
int  FlagsTaken();
BOOL AllFlagsTaken();
int  FlagsLeft();
int  FlagTaker(UINT index);

#endif
