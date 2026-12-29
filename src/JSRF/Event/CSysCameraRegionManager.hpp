/* JSRF Decompilation: JSRF/Event/CSysCameraRegionManager.hpp
CSysCameraRegionManager (vtable 0x001CA168): the regions of the stage in which a mission places the camera,
and the players who are tested against them every frame.
*/

#ifndef CSYSCAMERAREGIONMANAGER_HPP
#define CSYSCAMERAREGIONMANAGER_HPP

#include <stddef.h>
#include <xtl.h>
#include "../../MUSASHI/CollisionPlane.hpp"

// Whether the point ref is in the volume (CSysTagManager.cpp)
BOOL IsInVolume(D3DVECTOR * ref, D3DVECTOR * volume);

// A volume: six plane points, then the six plane normals
struct CameraVolume {
	D3DVECTOR vectors[12];
};

// A region as CMission::runNonblockingCmd gives it: the volume, and the values the camera takes in it
// Where the camera is while the player is in a region (mode)
enum eCAMERAREGION {
	eCAMERAREGION_FIXED,
	eCAMERAREGION_ONPLANE,
	eCAMERAREGION_FOLLOWS, // at an offset from the player
	eCAMERAREGION_GLIDES   // to a fixed point
};

struct CameraRegionSource {
	CameraVolume volume;       // 0x00
	DWORD            mode;     // 0x90
	float            duration; // 0x94
	BYTE             pad_0x98[0xA0 - 0x98];
	D3DVECTOR        cameraPosition; // 0xA0
	CollisionPlane   plane;    // 0xAC, for eCAMERAREGION_ONPLANE
};

// A camera region
struct CameraRegion {
	CameraVolume volume;       // 0x00
	DWORD            mode;     // 0x90
	D3DVECTOR        cameraPosition; // 0x94
	CollisionPlane   plane;    // 0xA0
	float            duration; // 0xC0
	CameraRegion * * prevNext; // 0xC4
	CameraRegion *   next;     // 0xC8
};

// One who is tested against the regions, a player, with the values of the region it is in
struct CameraRegionMember {
	D3DVECTOR        position;     // 0x00
	BOOL             active;       // 0x0C, inside a region
	DWORD            mode;         // 0x10
	D3DVECTOR        cameraPosition; // 0x14
	CollisionPlane   plane;    // 0x20
	float            duration; // 0x40
	CameraRegionMember * * prevNext; // 0x44
	CameraRegionMember *   next;     // 0x48
};

struct CSysCameraRegionManager {
	CameraRegion *       regions;       // 0x04
	CameraRegion * *     regionsTail;   // 0x08
	CameraRegionMember * members;       // 0x0C
	CameraRegionMember * * membersTail; // 0x10

	CSysCameraRegionManager();
	virtual ~CSysCameraRegionManager();

	CameraRegion * AddCameraRegion(CameraRegionSource * source);
	void freeCameraRegion(void * region);
	CameraRegionMember * AddMember();
	void RemoveCameraMember(void * member);
	void SetMemberPosition(void * member, D3DVECTOR * position);
	void calledDuringExec();
};
extern CSysCameraRegionManager g_CameraRegionManager;

#endif
