/* JSRF Decompilation: JSRF/Actor/Shot.hpp
CShot (vtable 0x001CDE60) and the four shots derived from it (vtables 0x001CDEB0, 0x001CDF00, 0x001CDF50 and
0x001CDFA0).
*/

#ifndef SHOT_HPP
#define SHOT_HPP

#include "../Mission/MissionObjectManager.hpp" // CMissionGeometry, g_missionGeometry
#include "../Stage/CFadingModel.hpp" // CollisionQuery
#include "../../MUSASHI/MMatrix.hpp"

extern ColliderCylinder g_shotCylinder;

struct CShot : CActBase {
	D3DVECTOR      position;     // 0x44
	D3DVECTOR      destination;  // 0x50, where the object goes this frame
	D3DVECTOR      direction;    // 0x5C, unit length or zero
	D3DVECTOR      hitNormal;    // 0x68, of the last contact
	int            angles[3];    // 0x74, the heading of the direction
	int            spin;     // 0x80, spin, 0xCCC more each frame
	BOOL           hit;          // 0x84, set by a contact
	int            collisionsOn;     // 0x88, 1
	int            framesLeft;     // 0x8C, frames left, 0xB4
	CModel *     model;       // 0x90, the model drawn
	CollisionQuery query;        // 0x94
	ColliderCylinderQuery cylinderQuery; // 0xD8
	ColliderCylinder * cylinder; // 0xFC, the collider of the query (from CSysColiManager::createColliderCylinder)

	CShot(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, D3DVECTOR * position, D3DVECTOR * direction);
	virtual ~CShot();
	virtual void Exec0Default();
	virtual void Exec1Default();
	virtual void DrawListDefault(unsigned phase);
	virtual void DrawListFreezeCam(unsigned phase);
	virtual void DrawListUncoveredPause(unsigned phase);
	virtual void Advance() {}
	virtual void OnHit() {}
	virtual void DrawModel() {}
};

// The derived classes add no members.
struct CRifleShot : CShot {
	CRifleShot(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, D3DVECTOR * position, D3DVECTOR * direction);
	virtual void Advance();
	virtual void OnHit();
	virtual void DrawModel();
};

struct CHeliShot : CShot {
	CHeliShot(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, D3DVECTOR * position, D3DVECTOR * direction);
	virtual void Advance();
	virtual void OnHit();
	virtual void DrawModel();
};

struct CTankShell : CShot {
	CTankShell(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, D3DVECTOR * position, D3DVECTOR * direction);
	virtual void Advance();
	virtual void OnHit();
	virtual void DrawModel();
};

struct CHayashiShot : CShot {
	CHayashiShot(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, D3DVECTOR * position, D3DVECTOR * direction);
	virtual void Advance();
	virtual void OnHit();
	virtual void DrawModel();
};

// Makes the thrown object of a kind (0 to 3) at a position going along a direction
void __cdecl SpawnShot(CActBase * parent, D3DVECTOR * position, D3DVECTOR * direction, UINT kind);

#endif
