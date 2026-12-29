/* JSRF Decompilation: JSRF/Graffiti/CSwitch.hpp
CSwitch, a thing that plays an animation once its tag is painted, and the record it is made from.
*/

#ifndef CSWITCH_HPP
#define CSWITCH_HPP

#include "CRobo.hpp" // ObjectCollisionEntry, CEffectManager
#include "RoboBomb.hpp"
#include "../Stage/CSysTagManager.hpp" // TagData, TagMarkSource, g_lpTagManager
#include "../Effect/CLensFlare.hpp" // CModel
#include "../../MUSASHI/MMatrix.hpp"
#include "../Player/Motion.hpp"

// A switch in the record of a mission object
struct SwitchRecord {
	D3DVECTOR  position;   // 0x00
	Angles angles;     // 0x0C
	UINT       kind;       // 0x18
};
struct SwitchRecords {
	DWORD                unused_0x00[3];
	UINT                 count;     // 0x0C
	SwitchRecord * entries;   // 0x10
};

// A thing that plays an animation once its tag is painted, a member of a mission object
struct CSwitch : CActBase, CMissionMember {
	enum {
		KIND_NOISETANK = 2
	};

	UINT                     kind;        // 0xBC, KIND_
	int                      effect;      // 0xC0, a handle, -1 for none
	UINT                     id;          // 0xC4, the number of the noise tank
	CModel *               model;         // 0xC8
	CLayeredModel *      painted;     // 0xCC, the model when the tag is painted
	Motion *                  animation;   // 0xD0
	Motion *                  animation2;  // 0xD4
	float                    frame;    // 0xD8, of animation
	ObjectCollisionEntry entry;       // 0xDC
	UINT                     tag;         // 0xE4, -1 for none
	float                    tagFraction;    // 0xE8
	float                    tagOffset;          // 0xEC

	CSwitch(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, SwitchRecord * record, UINT index);
	virtual ~CSwitch();
	virtual void Exec0Default();
	virtual void Exec1Default();
	virtual void DrawListDefault(unsigned phase);
	virtual void DrawListFreezeCam(unsigned phase);
	virtual void DrawListUncoveredPause(unsigned phase);
};

// Makes a switch for each entry of the record
void __cdecl MakeSwitch(CMissionObject * owner, SwitchRecords * record);

#endif
