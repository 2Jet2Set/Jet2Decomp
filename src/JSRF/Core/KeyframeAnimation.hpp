/* JSRF Decompilation: JSRF/Core/KeyframeAnimation.hpp
Posing bone trees, moving collision models and drawing meshes by an animation, and the cameras of camera
paths.
*/

#ifndef KEYFRAMEANIMATION_HPP
#define KEYFRAMEANIMATION_HPP

#include "../Player/CPlayer.hpp" // CameraBlock
#include "../../MUSASHI/MMath.hpp"
#include "../../MUSASHI/MMatrix.hpp"

// The channels of a BoneKeys record
enum eANIMCHANNEL {
	eANIMCHANNEL_TRANSLATION = 0x01,
	eANIMCHANNEL_SCALE       = 0x04,
	eANIMCHANNEL_ROTATION    = 0x10,
};

#include "../Player/Motion.hpp"

// A place between two frames of the keys of a bone
struct AnimCursor {
	BoneKeys * keys;  // 0x00
	int            from;  // 0x04, frame
	int            to;    // 0x08, frame
	float          t;     // 0x0C, 0 at from, 1 at to
	int            kind;  // 0x10, index into g_meshDrawFuncs; set by DrawAnimated alone
};

// What SampleBonePose gives
struct AnimPose {
	D3DVECTOR translation; // 0x00
	int       rotation[3]; // 0x0C, angles (0x10000 is a turn)
	D3DVECTOR scale;       // 0x18
};

// A bone of a collision tree, with the model that TransformCollisionBones moves along with it
struct CollisionBone {
	D3DVECTOR            position;    // 0x00
	int                  angles[3];   // 0x0C
	D3DVECTOR            scale;       // 0x18
	struct ObjectCollisionModel * model; // 0x24
	CollisionBone *  child;       // 0x28
	CollisionBone *  next;        // 0x2C
};

extern void (__cdecl * g_meshDrawFuncs[])(CModel * drawer, ModelMesh * mesh);


// A key of a camera path; time is in frames
struct CameraKeyVector {
	UINT      time;
	D3DVECTOR value;
};
struct CameraKeyValue {
	UINT time;
	int  value;
};

// The keys of a camera path and how many there are of each
struct CameraPath {
	CameraKeyVector * position;      // 0x00
	CameraKeyVector * target;        // 0x04
	CameraKeyValue  * roll;              // 0x08
	CameraKeyValue  * fov;               // 0x0C
	UINT                  positionCount; // 0x10
	UINT                  targetCount;    // 0x14
	UINT                  rollCount;         // 0x18
	UINT                  fovCount;          // 0x1C
};

// A camera animation, one of the miscellaneous files of the stage
struct CameraAnim {
	CameraPath * path;   // 0x00
	UINT             frames; // 0x04, length
	short            version; // 0x08, 0x1C1 (RelocateCameraMotion)
};

// The same as the file holds it
struct CameraAnimFile {
	DWORD      unused_0x00;
	DWORD      unused_0x04;
	CameraAnim anim;     // 0x08
};

void SampleCameraAnim(const CameraBlock * in, CameraAnim * anim, float frame, CameraBlock * out);
BOOL AdvanceFrame(CameraAnim * anim, float * frame, float step, BOOL clamp);

BOOL SampleBonePose(Motion * anim, float frame, UINT bone, AnimPose * out);
BOOL PoseTreeAtTime(ModelMesh * root, Motion * dst, int frame, Motion * src, float time);
void PoseTreeOverlaid(ModelMesh * root, Motion * dst, int frame, Motion * a, float timeA, Motion * b, float timeB);
BOOL PoseTreeBlend(ModelMesh * root, Motion * dst, int frame, Motion * a, float timeA, Motion * b, float timeB, float blend);
void PoseTreeAdded(ModelMesh * root, Motion * dst, int frame, Motion * a, float timeA, Motion * b, float timeB);
void MoveCollisionTree(CollisionBone * root, Motion * anim, float time);
void DrawAnimated(CModel * drawer, ModelMesh * root, Motion * anim, float time, int kind);

void FreeAnimation(void * ptr);

BOOL AdvanceMotionFrame(struct Motion * anim, float * out, float increment, BOOL clamp);
Motion * NewAnimation(Motion * anim, UINT frames);

#endif
