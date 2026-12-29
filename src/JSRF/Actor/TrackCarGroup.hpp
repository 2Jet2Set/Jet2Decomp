/* JSRF Decompilation: JSRF/Actor/TrackCarGroup.hpp
CTrackCar (vtable 0x001CD6E8), a car that follows a track, and CCarGroup, which makes the cars of a track.
*/

#ifndef TRACKCARGROUP_HPP
#define TRACKCARGROUP_HPP

#include "../Stage/CFallingStageObjects.hpp" // ColliderResult, ObjectCollisionEntry, CModel
#include "../Player/PlayerHelpers.hpp" // vNorm
#include "../../MUSASHI/MMatrix.hpp"

// A track of the car object file: this, then its points
struct CarTrack {
	UINT entryCount; // 0x00
	UINT length; // 0x04, how far along the track the last point is
};

// A point of a track: how far along it, and where
struct CarTrackPoint {
	UINT      distance; // 0x00
	D3DVECTOR position; // 0x04
};

// What MakeLinearCurve makes of a track
#include "../../MUSASHI/CurveBase.hpp"

// What a CCarGroup is made from
struct CarGroupSpec {
	D3DVECTOR position; // 0x00
	int       angles[3]; // 0x0C
	float     scale[3];  // 0x18
	UINT      id;       // 0x24, file number * 0x400 + index in the file
};

// The record of the car object file that the id selects
struct CarGroupRecord {
	int   flags;          // CarSpec::ONE_LANE for all its cars
	int   unused_0x04;
	int   trackKeys[2];   // 0x08, -1 for none
	int   unused_0x10;
	int   unused_0x14;
	int   carIds[10];     // 0x18, as CCarGroup's, -1 for none
	float carStartDistances[10]; // 0x40, how far along the track each starts
};

// A set of up to ten cars that drive along one or two tracks. Its methods are in CCarGroup.cpp.
struct CCarGroup : CActBase {
	enum {
		FLAG_NO_TRACK = 1 << 31 // it deletes itself
	};

	UINT                     fileIndex;      // 0x44
	CarGroupSpec    spec;           // 0x48
	DWORD                    unused_0x70;
	ICurve *              extraCurves[2];
	BYTE                     pad_0x7C[0x84 - 0x7C];
	void *                   extraBuffers[2];
	eACTID                   cars[10];       // 0x8C, 0 for none
	CarTrackPoint * points[2];      // 0xB4
	UINT                     carCount;       // 0xBC
	ICurve *              curves[2];      // 0xC0
	D3DVECTOR4 *             pointCopies[2]; // 0xC8, the points that the curves were made from
	UINT                     flags;          // 0xD0
	CarGroupRecord           group;          // 0xD4
	CarTrack *               tracks[2];      // 0x13C

	CCarGroup(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, CarGroupSpec * spec, int makeCars);
	virtual ~CCarGroup();

	// Returns a free place among the cars, -1 for none
	inline int FindFreeCar() {
		for (int i = 0; i < 10; i++) {
			if (this->cars[i] == 0) {
				return i;
			}
		}
		return -1;
	}
	inline void DeleteCar(UINT index) {
		if (index < 10 && this->cars[index] != 0) {
			CActBase * car = g_lpActMan->GetAction(this->cars[index]);
			if (car != NULL) {
				car->SetDelete(car);
				car->SetDeleteChild(car->m_lpChild);
				this->cars[index] = (eACTID)0;
				this->carCount--;
			}
		}
	}

	int  FindTrackSegment(CarTrackPoint * table, float distance, UINT first, UINT last);
	int  IsBlockedByCar(struct CTrackCar * child);
	void MakeTrackCurves();
	void DeleteCarByActID(eACTID ActID);
	void DeleteAllCars();
	int  AddCar(UINT flags, UINT id, float startDistance, float speed);
	void SpawnGroupCars(int replaceCars);
	void PointOnTrack(int lane, float distance, D3DVECTOR * out);
	void PointOnTrackAt(int lane, float distance, D3DVECTOR * out);
	void MoveAlongTrack(struct CTrackCar * child);
	void MoveAlongBlendedTrack(struct CTrackCar * child);
};

// What a CTrackCar is made from
struct CarSpec {
	// Bits of flags
	enum {
		TILTED_MODEL = 1 << 29, // it has a second model
		ONE_WAY      = 1 << 30, // it goes at the end of the track
		ONE_LANE     = 1 << 31  // there is no other to change to
	};

	UINT  flags;       // 0x00
	UINT  id;          // 0x04, file number * 0x400 + index in the file
	int   soundCue;    // for PlayObjectSound, -1 for none
	DWORD unused_0x0C;
	DWORD unused_0x10;
	float speed;
};

// How a car moves along its track
struct CarDrive {
	// Bits of flags
	enum {
		NEW          = 1 << 26, // not moved yet
		ACCELERATES  = 1 << 27,
		PARKED       = 1 << 28,
		BRAKES       = 1 << 30,
		CHANGES_LANE = 1 << 31
	};

	UINT  flags;              // 0x00
	int   segmentIndex;       // 0x04
	int   lane;               // 0x08, index into CCarGroup::tracks
	float distance;           // 0x0C, along the track
	float length;             // 0x10
	float lookAhead;          // 0x14
	float speed;              // 0x18
	float blendStartDistance; // 0x1C
	float unused_0x20;
	float frontBlend;         // 0x24
	float rearBlend;          // 0x28
	float blendStep;          // 0x2C
};

struct CTrackCar : CActBase {
	enum {
		STATE_NEW,
		STATE_DRIVES,
		STATE_CHANGES_LANE,
		STATE_BRAKES,
		STATE_PARKED,
		STATE_ACCELERATES,
		STATE_ENDS
	};

	int                       regionHandle;
	int                       unused_0x48;
	int                       effectHandle;
	D3DVECTOR                 previous;      // 0x50, in the last frame
	int                       prevAngles[3]; // 0x5C
	int                       prevPartAngles[2][3]; // in the last frame
	float                     deceleration;
	D3DVECTOR                 partOffsets[2];
	D3DVECTOR                 velocity;      // 0x9C, from the last frame to this one
	float                     matrix[16];    // 0xA8
	int                       visibility;
	float                     depth;      // becomes m_fZ
	int                       unused_0xF0;
	UINT                      state;         // 0xF4
	UINT                      parkedFrames;      // in STATE_PARKED
	UINT                      fileIndex;     // 0xFC
	int                       soundHandle;
	CollisionTreeNode *                    collisionFile;
	ObjectCollisionNode *                    collisionObject;
	ObjectCollisionEntry  collisionEntry;
	ColliderSphereQuery       sphereQuery;   // 0x114
	ColliderSphere            collider;      // 0x138
	ColliderBoxPart *     boxTemplate;   // 0x150
	ColliderBoxQuery          boxQuery;      // 0x154
	ColliderBox           box;           // 0x178
	CarSpec          spec;          // 0x190
	CModel *                model;           // 0x1A8, NULL while inactive
	CModel *                tiltedModel;             // only with TILTED_MODEL
	CarDrive                  drive;         // 0x1B0
	D3DVECTOR                 position;      // 0x1E0
	int                       angles[3];     // 0x1EC
	float                     scale[3];      // 0x1F8
	int                       partAngles[2][3];

	CTrackCar(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, CarSpec * spec, float startDistance);
	virtual ~CTrackCar();
	virtual void Exec0Default();
	virtual void Exec1Default();
	virtual void DrawListDefault(unsigned phase);
	virtual void Exec0Event();
	virtual void Exec1Event();
	virtual void DrawListEvent(unsigned phase);
	virtual void DrawListFreezeCam(unsigned phase);
	virtual void DrawListUncoveredPause(unsigned phase);

	void Brake(CCarGroup * owner);
	void Accelerate(CCarGroup * owner);
	void ChangeLane(CCarGroup * owner);
	void ResetCar();
	void RollWheels();
	int  LaneSide();
	UINT ContactSide(ColliderResult ** results);
};


// Returns an eMODELVISIBILITY, and the depth in out
int GetModelVisibility(struct CModel * model, float * out);

ModelMesh * FindNthMesh(ModelMesh * meshes, int index);

#endif
