/* JSRF Decompilation: JSRF/Graffiti/RoboBomb.hpp
CRoboBomb, a bomb that CPlacedRobo throws.
*/

#ifndef ROBOBOMB_HPP
#define ROBOBOMB_HPP

#include "../Effect/CLensFlare.hpp" // CollisionQuery, CModel
#include "../Actor/CSquadEnemy.hpp" // SegmentHits, SegmentStageHit
#include "../Files/EnemyFile.hpp"
#include "../Stage/Explosion.hpp" // MakeExplosion
#include "../Player/PlayerHelpers.hpp" // vDiff, vSum, vAdd
#include "../Stage/CFadingModel.hpp" // vMultNorm
#include "../../MUSASHI/MMatrix.hpp"


struct CRoboBomb : CActBase {
	enum {
		STATE_FLIES,
		STATE_LIES,
		STATE_ENDS
	};

	D3DVECTOR       position;    // 0x44
	D3DVECTOR       target;      // 0x50, where the piece goes this frame
	D3DVECTOR       direction;   // 0x5C
	float           fall;        // 0x68, added to the height every frame
	int             angles[3];   // 0x6C, the spin of the model
	int             state;       // 0x78
	UINT            counter;     // 0x7C
	UINT            timer;       // 0x80
	CModel *      model;         // 0x84
	CollisionQuery  query;       // 0x88
	D3DVECTOR       corner;      // 0xCC, the place of the piece for the query
	float           radius;      // 0xD8
	float           speed;       // 0xDC

	CRoboBomb(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, D3DVECTOR * position, D3DVECTOR * direction);
	virtual void Exec0Default();
	virtual void Exec1Default();
	virtual void DrawListDefault(unsigned phase);
	virtual void DrawListFreezeCam(unsigned phase);
	virtual void DrawListUncoveredPause(unsigned phase);

	void PutQueryBox();
	void MoveOutOfContact();
};

// Throws the ten bombs from a place; column and row pick the turn of the fan and the speed
void __cdecl SpawnRoboBombs(D3DVECTOR * position, int column, int row);

#endif
