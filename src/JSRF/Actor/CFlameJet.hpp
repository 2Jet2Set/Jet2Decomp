/* JSRF Decompilation: JSRF/Actor/CFlameJet.hpp
CFlameJet (vtable 0x001CE6F8): a ring of flames, fed by CFireKaijin; the ones near the player have colliders.
*/

#ifndef CFLAMEJET_HPP
#define CFLAMEJET_HPP

#include "../Mission/MissionPlayerState.hpp" // MissionPlayerState, g_missionPlayer, vDistSquared, CEffectManager
#include "../Player/CPlayer.hpp" // ColliderSphereQuery
#include "../Mission/CMissionGeometry.hpp" // vAddProd
#include "../Stage/CSysColiManager.hpp" // SegmentStageHit, SegmentObjectHit

// One effect of the ring
struct RingEffect {
	D3DVECTOR position;  // 0x00
	D3DVECTOR velocity;  // 0x0C
	int       handle;    // 0x18
};

struct CFlameJet : CActBase {
	enum {
		STATE_EMIT,    // for 60 frames
		STATE_DIE_OUT, // until the last effect is over
		STATE_DONE,
		STATE_STOPPED
	};

	// Bits of flags
	enum {
		FLAG_EFFECTS_OVER = 1 << 0,
		FLAG_FIRE_STARTED = 1 << 1 // where the jet ends
	};

	int                 state;       // 0x44
	DWORD               flags;       // 0x48
	int                 emitFrames;       // 0x4C
	RingEffect  effects[0x3C]; // 0x50
	UINT                head;        // 0x6E0, where the next effect goes
	UINT                tail;        // 0x6E4, the oldest one
	int                 toggle;      // 0x6E8, every second frame an effect is made
	D3DVECTOR           hit;         // 0x6EC, where it touched the stage last
	CollisionQuery      query;       // 0x6F8
	ColliderSphereQuery spheres[0x10]; // 0x73C, for the flames near the player

	CFlameJet(CActBase * lpParent, eACTID ActID, eACTFLAG Flags);
	virtual ~CFlameJet();
	virtual void Exec0Default();
	virtual void Exec1Default();

	void Stop();
	void SetNextEffect(D3DVECTOR * position, D3DVECTOR * velocity);
	void EmitEffect();
	void UpdateEffects();
	void QueueEffectQueries();
	void TestJetHit();
};

void __cdecl MakeSpreadingFire(D3DVECTOR * position, D3DVECTOR * direction);

// Makes one with the place and the velocity of the flames
int __cdecl MakeFlameJet(D3DVECTOR * position, D3DVECTOR * velocity);

#endif
