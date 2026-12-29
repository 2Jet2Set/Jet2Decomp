/* JSRF Decompilation: JSRF/Actor/Missile.hpp
CMissile (vtable 0x001CEDA0): a missile that flies straight and then homes on the player.
*/

#ifndef MISSILE_HPP
#define MISSILE_HPP

#include <string.h>
#include "CSquadEnemy.hpp" // CModel
#include "../Files/EnemyFile.hpp"
#include "../Mission/CMissionGeometry.hpp" // CMissionGeometry, vAddProd
#include "../Mission/MissionObjectManager.hpp" // g_missionPlayer, g_missionGeometry
#include "../Player/CPlayer.hpp" // ColliderSphere, ColliderSphereQuery
#include "../Effect/CLensFlare.hpp" // CollisionQuery
#include "../Player/PlayerHelpers.hpp" // StopSound
#include "../Stage/Explosion.hpp" // MakeExplosion
#include "../../MUSASHI/MMatrix.hpp"

void __fastcall vNormalized(D3DVECTOR * out, D3DVECTOR * v);
void __cdecl SpawnMissile(D3DVECTOR * position, D3DVECTOR * direction, int id);

struct CMissile : CActBase {
	// By g_missileStates
	enum {
		STATE_START,
		STATE_FLY_STRAIGHT,
		STATE_HOME_IN,
		STATE_BURST,
		STATE_FADE_TRAIL,
		STATE_DONE
	};

	// Bits of contactFlags
	enum {
		CONTACT_TOUCHED = 1 << 0 // the stage, an object or a sphere
	};

	D3DVECTOR           place;      // 0x44
	D3DVECTOR           movedPlace;      // 0x50, after the move
	D3DVECTOR           segmentStart;      // 0x5C
	D3DVECTOR           segmentEnd;      // 0x68
	D3DVECTOR           direction;      // 0x74
	float               speed;      // 0x80
	int                 angles[3];     // 0x84, of the direction
	int                 segmentAngles[3];   // 0x90
	int                 state;         // 0x9C
	DWORD               contactFlags;      // 0xA0
	int                 counter;       // 0xA4
	D3DVECTOR           trail[95];     // 0xA8
	int                 trailIndex;     // 0x51C
	float               wobble;     // 0x520
	int                 wobbleAngle;     // 0x524
	int                 wobbleRoll;           // 0x528, from a random start
	int                 objectId;      // 0x52C
	float               fade;     // 0x530, of the model and the trail
	CModel *          bodyModel;       // 0x534
	CModel *          headModel;       // 0x538
	CModel *          segmentModel;       // 0x53C
	CModel *          endModel;       // 0x540
	CollisionQuery      query;         // 0x544
	ColliderSphereQuery body;          // 0x588
	int                 handle;        // 0x5AC

	CMissile(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, D3DVECTOR * position, D3DVECTOR * direction, int objectId);
	virtual ~CMissile();
	virtual void Exec0Default();
	virtual void Exec1Default();
	virtual void DrawListDefault(unsigned phase);
	virtual void DrawListFreezeCam(unsigned phase);
	virtual void DrawListUncoveredPause(unsigned phase);

	// The states
	void Start();
	void FlyStraight();
	void HomeIn();
	void Burst();
	void FadeTrail();
	void Nop0Arg();
	void QueueMoveQueries();
	void StopAtContact();
	void DrawTrail();
	void MoveTowardPlayer();
};

typedef void (CMissile::*MissileState)();
extern MissileState g_missileStates[6];

#endif
