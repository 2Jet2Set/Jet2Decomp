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
	D3DVECTOR      destination;  // 0x50, where it goes in this frame
	D3DVECTOR      direction;    // 0x5C, unit length or zero
	D3DVECTOR      hitNormal;    // 0x68, of the last contact
	int            angles[3];    // 0x74, of the direction
	int            spin;     // 0x80, 0xCCC more each frame
	BOOL           hit;          // 0x84
	int            collisionsOn;     // 0x88
	int            framesLeft;     // 0x8C, 180, for a CTankShell 300
	CModel *     model;       // 0x90
	CollisionQuery query;        // 0x94
	ColliderCylinderQuery cylinderQuery; // 0xD8
	ColliderCylinder * cylinder; // 0xFC, of the query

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

// One class for each kind of shot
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

enum eSHOT {
	eSHOT_RIFLE,
	eSHOT_HELI,
	eSHOT_TANKSHELL,
	eSHOT_HAYASHI
};

// Without a parent the mission has it.
void __cdecl SpawnShot(CActBase * parent, D3DVECTOR * position, D3DVECTOR * direction, UINT kind);

#endif
