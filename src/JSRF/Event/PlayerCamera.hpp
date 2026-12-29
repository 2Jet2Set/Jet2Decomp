/* JSRF Decompilation: JSRF/Event/PlayerCamera.hpp
PlayerCamera, the camera behind a player.
*/
#ifndef PLAYERCAMERA_HPP
#define PLAYERCAMERA_HPP

#include "Action.hpp"
#include "../Stage/CSysColiManager.hpp"
#include "../../MUSASHI/CDrawFactory.hpp"

// The camera behind a player. `pos` and `target` move to where the mode wants them; finalEye
// and finalTarget are what the frame is drawn with.
struct PlayerCamera : CDrawBase {
	enum {
		FP_MOVES_IN, // the eye goes into the head
		FP_LOOKS
	};

	UINT      viewportIndex; // 0x98, PlayerSetup::screenIndex
	CollisionQuery stageQuery; // 0x9C, the walls near the target
	BOOL      eyePushedIn; // 0xE0, a wall stands before the eye
	float     cameraHeight;      // 0xE4, how far the eye is raised, up to 30
	float     eyeDistanceXZ; // 0xE8
	int       lockOnYaw; // 0xEC
	int       graffitiYaw; // 0xF0
	float     animationFrame; // 0xF4, of the camera animation
	int       handplantPitch; // 0xF8, the plane that the eye moves in
	int       handplantRoll; // 0xFC
	int       handplantYawFrom; // 0x100, in that plane
	int       handplantYawTo; // 0x104
	float     handplantDistFrom; // 0x108
	float     handplantDistTo; // 0x10C
	float     handplantBlend; // 0x110, 0 to 1
	int       halfpipeAirYawFrom; // 0x114
	int       halfpipeAirYawTo; // 0x118
	float     halfpipeAirHeightFrom; // 0x11C
	float     halfpipeAirHeightTo; // 0x120
	float     halfpipeAirDistFrom; // 0x124
	float     halfpipeAirDistTo; // 0x128
	float     halfpipeAirBlend; // 0x12C, 0 to 1
	int       fpPitchBase; // 0x130, pitch when the first person began
	int       fpCamPitch;        // 0x134, added to it by the stick
	int       fpCamYaw;          // 0x138
	float     fpDistFrom; // 0x13C, of the eye from the head
	float     fpDistTo; // 0x140
	float     fpBlend; // 0x144, 0 to 1
	int       fpPhase; // 0x148, FP_
	float     fpPosDistance; // 0x14C, of pos from the head
	int       fpPitchInput; // 0x150
	int       fpYawInput; // 0x154
	D3DVECTOR regionEyeFrom; // 0x158, for cameraRegionMode 3
	float     regionBlend; // 0x164, 0 to 1
	UINT      framesAtEdge; // 0x168, that the player stands with no ground ahead
	DWORD     boostTexture0; // 0x16C, the two that the scene is drawn into in turns
	DWORD     boostTexture1; // 0x170
	void *    miscFile;          // 0x174, the texture that distorts it
	CBufferEntryList *       quadList; // 0x178
	struct CDrawFactory * drawFactory;         // 0x17C
	CQuadBatch *    quadBatch;        // 0x180
	BufferEntry *    quadEntry; // 0x184
	MeshDescription             quadMesh; // 0x188, the quad of the size of the screen
	DWORD                unused_0x1A8;
	UINT      boostFrame; // 0x1AC, how long the player has boosted
	DWORD     boostAlpha; // 0x1B0, 0x80 to 0xFF, of the picture blended over
	float     boostTextureInset; // 0x1B4, by how much the last picture is enlarged
	float     fadeColour[4]; // 0x1B8, (a, r, g, b)
	float     fadeTarget[4]; // 0x1C8
	float     fadeStep; // 0x1D8
	D3DCOLOR  overlay;           // 0x1DC, fadeColour as it is drawn
	BOOL      fadeDone; // 0x1E0
	D3DVECTOR pos;               // 0x1E4
	D3DVECTOR target; // 0x1F0
	int       roll;              // 0x1FC
	UINT      fov;               // 0x200
	DWORD     animationIndex; // 0x204, of the cutscene: cameraAnimations[2 + animationIndex]
	UINT      mode;              // 0x208, CameraMode
	D3DVECTOR finalEye;          // 0x20C
	D3DVECTOR finalTarget;       // 0x218
	int       finalRoll; // 0x224
	DWORD     viewYaw; // 0x228, from the eye to the target
	DWORD     finalFov; // 0x22C
	float     eyeDistance; // 0x230, from the eye to the target
	int       keptYaw; // 0x234, the stick goes by this yaw for a while after the camera has jumped
	DWORD     hasKeptYaw; // 0x238
	eACTID    windowID;            // 0x23C

	PlayerCamera(CActBase * parent, eACTID index, eACTFLAG bitfieldValue, struct PlayerSetup * setup);
	virtual ~PlayerCamera();
	virtual void Exec0Default();
	virtual void Exec1Default();
	virtual void DrawListDefault(unsigned);
	virtual void DrawListFreezeCam(unsigned);
	virtual void DrawListUncoveredPause(unsigned);

	void SetFade(UINT colour, float step);
	static void SetWindowSprayCans(eACTID overlay, int cans);

	void WallrideCamera(D3DVECTOR * eye, D3DVECTOR * target);
	void ExecCutscene();
	void ExecVictory();
	void ExecGameOver();
	void EnterHalfpipeAir();
	void UpdateHalfpipeAir();
	void EnterHandplant();
	void UpdateHandplant();
	void UpdateCameraRegion();
	void UpdateStageFall();
	void EnterFirstPerson();
	void UpdateFirstPerson();
	void ShowMissionParts();
	void KeepViewYaw();
	UINT GetViewportIndex();
	void SetViewportRect(D3DRECT * viewport);
	DWORD PackColour(float * colour);
	void LockOnCamera(D3DVECTOR * eye, D3DVECTOR * target);
	void GraffitiCamera(D3DVECTOR * eye, D3DVECTOR * target);
	void EnterAnimation();
	void EnterGameOver();
	void EnterChase();
	void QueryStage();
	void EnterLockOn();
	void EnterCameraRegion();
	void EnterTalk();
	void EnterGraffiti();
	void UpdateMoving();
	void SetScreenViewport();
	void ExecMoving();
	void PlaceBehindPlayer(D3DVECTOR * eye, D3DVECTOR * target);
	void ChaseCameraKeepDistance(D3DVECTOR * eye, D3DVECTOR * target);
	void GrindCamera(D3DVECTOR * eye, D3DVECTOR * target);
	void Nop0Arg() { }
};

#endif
