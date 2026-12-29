/* JSRF Decompilation: JSRF/Actor/ArmKaijinStates.cpp
Object 0x000D5170-0x000D5E5F: the animation states of the component
CArmKaijin (CArmKaijin).
*/

#include "CArmKaijin.hpp"
#include "../Core/KeyframeAnimation.hpp"

// The states by number
typedef void (CArmKaijin::*ArmKaijinState)();
// Address: 0x00216DC8
static ArmKaijinState g_motionStates[24] = {
	&CArmKaijin::LoopWithBlend,
	&CArmKaijin::StartStanding,
	&CArmKaijin::PlayBeforeArm,
	&CArmKaijin::PlayExtendArm,
	&CArmKaijin::LoopOnArm,
	&CArmKaijin::PlayArmEnd,
	&CArmKaijin::PlayFall,
	&CArmKaijin::PlayLandOnSurface,
	&CArmKaijin::StartSurfaceLoop,
	&CArmKaijin::PlayBeforeArm,
	&CArmKaijin::PlayExtendArm,
	&CArmKaijin::PlayHoldArm,
	&CArmKaijin::PlayHoldArm,
	&CArmKaijin::PlayAfterRetract,
	&CArmKaijin::PlayGetUpLeft,
	&CArmKaijin::PlayGetUpRight,
	&CArmKaijin::PlayFlyRight,
	&CArmKaijin::PlayLandRight,
	&CArmKaijin::PlayFlyLeft,
	&CArmKaijin::PlayLandLeft,
	&CArmKaijin::PlayThrownUp,
	&CArmKaijin::PlayLandThrown,
	&CArmKaijin::PlayTagged,
	&CArmKaijin::HoldLastFrame
};

// Address: 0x000D5170
// Status: matching
// Runs the state (restarting its phase when it changed) and poses the model
// with the animation, the blend and the overlay.
void CArmKaijin::UpdateAnimation() {
	if (this->motion != this->previous) {
		this->phase = 0;
		this->previous = this->motion;
		this->blendFrame = 0.0f;
		this->frame = 0.0f;
		this->blend = NULL;
		this->overlay = NULL;
		this->usePose2 = 1;
		this->blendWeight = 0.0f;
	}
	(this->*g_motionStates[this->motion])();
	Motion * pose;
	if (this->usePose2) {
		pose = this->pose2;
	} else {
		pose = this->pose1;
	}
	if (this->blend) {
		PoseTreeBlend(this->models[0]->meshes, pose, 0, this->animation, this->frame, this->blend, this->blendFrame, this->blendWeight);
	} else {
		PoseTreeAtTime(this->models[0]->meshes, pose, 0, this->animation, this->frame);
	}
	if (this->overlay) {
		PoseTreeOverlaid(this->models[0]->meshes, pose, 0, pose, 0, this->overlay, this->overlayFrame);
	}
	if (this->usePose2) {
		PoseTreeBlend(this->models[0]->meshes, this->pose1, 0, this->pose1, 0.0f, this->pose2, 0.0f, 0.25f);
	}
}

// Address: 0x000D52A0
// Status: matching
// Blends in the extra animation while the owner does not face the way the
// component does, and out when it does.
void CArmKaijin::UpdateFacingBlend() {
	if (this->surface == 0) {
		if (this->owner->angles.y != this->angle) {
			this->blendWeight += 0.1f;
			if (this->blendWeight > 1.0f) {
				this->blendWeight = 1.0f;
			}
		} else {
			this->blendWeight -= 0.1f;
			if (this->blendWeight < 0.0f) {
				this->blendWeight = 0.0f;
			}
		}
		if (this->blendWeight > 0.0f) {
			this->blend = this->animations[54];
			AdvanceMotionFrame(this->blend, &this->blendFrame, 0.5f, FALSE);
			return;
		}
		this->blend = NULL;
		this->blendFrame = 0.0f;
	}
}

// Address: 0x000D5350
// Status: matching
void CArmKaijin::LoopWithBlend() {
	if (this->phase == 0) {
		this->phase = 1;
		return;
	}
	AdvanceMotionFrame(this->animation, &this->frame, 0.5f, FALSE);
	this->UpdateFacingBlend();
}

// Address: 0x000D5390
// Status: matching
void CArmKaijin::StartStanding() {
	this->animation = this->animations[44];
	this->frame = 0.0f;
	this->motion = MOTION_STAND;
}

// Address: 0x000D53C0
// Status: matching
void CArmKaijin::PlayExtendArm() {
	if (this->phase == 0) {
		if (this->armBone == 0x12) {
			if (this->surface != 0) {
				this->overlay = this->animations[27];
				goto overlay;
			}
			this->animation = this->animations[26];
		} else {
			if (this->surface != 0) {
				this->overlay = this->animations[37];
				goto overlay;
			}
			this->animation = this->animations[36];
		}
		this->frame = 0.0f;
overlay:
		this->overlayFrame = 0.0f;
		this->phase = 1;
		return;
	}
	AdvanceMotionFrame(this->animation, &this->frame, 0.5f, FALSE);
	if (this->surface != 0) {
		AdvanceMotionFrame(this->overlay, &this->overlayFrame, 0.5f, FALSE);
	}
}

// Address: 0x000D54A0
// Status: matching
void CArmKaijin::LoopOnArm() {
	if (this->phase == 0) {
		if (this->armBone == 0x12) {
			this->animation = this->animations[15];
		} else {
			this->animation = this->animations[17];
		}
		this->frame = 0.0f;
		this->usePose2 = 0;
		this->phase = 1;
		return;
	}
	AdvanceMotionFrame(this->animation, &this->frame, 0.5f, FALSE);
}

// Address: 0x000D5500
// Status: matching
void CArmKaijin::PlayArmEnd() {
	if (this->phase == 0) {
		if (this->armBone == 0x12) {
			this->animation = this->animations[8];
		} else {
			this->animation = this->animations[11];
		}
		this->frame = 0.0f;
		this->phase = 1;
		return;
	}
	if (AdvanceMotionFrame(this->animation, &this->frame, 0.5f, TRUE)) {
		this->phase = 2;
	}
}

// Address: 0x000D5580
// Status: matching
void CArmKaijin::PlayFall() {
	if (this->phase == 0) {
		if (this->armBone == 0x12) {
			this->animation = this->animations[10];
		} else {
			this->animation = this->animations[13];
		}
		this->frame = 0.0f;
		this->phase = 1;
		return;
	}
	if (AdvanceMotionFrame(this->animation, &this->frame, 0.5f, TRUE)) {
		this->phase = 2;
	}
}

// Address: 0x000D5600
// Status: matching
// The floor (surface 0) has no animation: the original reads the uninitialized index.
void CArmKaijin::PlayLandOnSurface() {
	int index;
	if (this->phase == 0) {
		switch (this->surface) {
		case 1:
			index = (this->armBone != 0x12) * 2 + 3;
			break;
		case 2:
			index = (this->armBone != 0x12) * 2 + 0x32;
			break;
		}
		this->animation = this->animations[index];
		this->frame = 0.0f;
		this->phase = 1;
		return;
	}
	if (AdvanceMotionFrame(this->animation, &this->frame, 0.5f, TRUE)) {
		this->motion = MOTION_START_SURFACE_LOOP;
	}
}

// Address: 0x000D56A0
// Status: matching
void CArmKaijin::StartSurfaceLoop() {
	int index;
	switch (this->surface) {
	case 0:
		index = 0x2c;
		this->usePose2 = 0;
		break;
	case 1:
		index = (this->armBone != 0x12) * 2 + 4;
		break;
	case 2:
		index = (this->armBone != 0x12) * 2 + 0x33;
		break;
	}
	this->animation = this->animations[index];
	this->frame = 0.0f;
	this->motion = MOTION_STAND;
}

// Address: 0x000D5710
// Status: matching
// The animation stores and the phase test are written in both arms and merged by VC7: that keeps the zero in eax for the
// whole function.
void CArmKaijin::PlayBeforeArm() {
	if (this->phase == 0) {
		Motion * start;
		if (this->armBone == 0x12) {
			if (this->surface != 0) {
				this->overlay = this->animations[25];
				goto overlay;
			}
			start = this->animations[24];
			this->animation = start;
			this->frame = 0.0f;
		} else {
			if (this->surface != 0) {
				this->overlay = this->animations[35];
				goto overlay;
			}
			start = this->animations[34];
			this->animation = start;
			this->frame = 0.0f;
		}
overlay:
		this->overlayFrame = 0.0f;
		this->phase = 1;
		return;
	}
	BOOL done;
	if (this->surface != 0) {
		AdvanceMotionFrame(this->animation, &this->frame, 0.5f, FALSE);
		done = AdvanceMotionFrame(this->overlay, &this->overlayFrame, 0.5f, TRUE);
		if (done) {
			this->phase = 2;
		}
	} else {
		done = AdvanceMotionFrame(this->animation, &this->frame, 0.5f, TRUE);
		if (done) {
			this->phase = 2;
		}
	}
}

// Address: 0x000D5800
// Status: matching
void CArmKaijin::PlayHoldArm() {
	if (this->phase == 0) {
		if (this->armBone == 0x12) {
			if (this->surface != 0) {
				this->overlay = this->animations[27];
				this->phase = 1;
				return;
			}
			this->animation = this->animations[26];
			this->phase = 1;
			return;
		}
		if (this->surface != 0) {
			this->overlay = this->animations[37];
			this->phase = 1;
			return;
		}
		this->animation = this->animations[36];
		this->phase = 1;
		return;
	}
	AdvanceMotionFrame(this->animation, &this->frame, 0.5f, FALSE);
	if (this->surface != 0) {
		AdvanceMotionFrame(this->overlay, &this->overlayFrame, 0.5f, FALSE);
	}
}

// Address: 0x000D58E0
// Status: matching
void CArmKaijin::PlayAfterRetract() {
	if (this->phase == 0) {
		if (this->armBone == 0x12) {
			if (this->surface != 0) {
				this->overlay = this->animations[29];
			} else {
				this->animation = this->animations[28];
				this->frame = 0.0f;
			}
		} else {
			if (this->surface != 0) {
				this->overlay = this->animations[39];
			} else {
				this->animation = this->animations[38];
				this->frame = 0.0f;
			}
		}
		this->overlayFrame = 0.0f;
		this->phase = 1;
		return;
	}
	if (this->surface != 0) {
		AdvanceMotionFrame(this->animation, &this->frame, 0.5f, FALSE);
		if (AdvanceMotionFrame(this->overlay, &this->overlayFrame, 0.5f, TRUE)) {
			this->phase = 2;
		}
	} else {
		if (AdvanceMotionFrame(this->animation, &this->frame, 0.5f, TRUE)) {
			this->animation = this->animations[44];
			this->frame = 0.0f;
			this->phase = 2;
		}
	}
}

// Address: 0x000D5A00
// Status: matching
void CArmKaijin::PlayGetUpLeft() {
	if (this->phase == 0) {
		this->animation = this->animations[19];
		this->frame = 0.0f;
		this->phase = 1;
		return;
	}
	if (AdvanceMotionFrame(this->animation, &this->frame, 0.5f, TRUE)) {
		this->motion = MOTION_RESTART_STAND;
	}
}

// Address: 0x000D5A60
// Status: matching
void CArmKaijin::PlayGetUpRight() {
	if (this->phase == 0) {
		this->animation = this->animations[18];
		this->frame = 0.0f;
		this->phase = 1;
		return;
	}
	if (AdvanceMotionFrame(this->animation, &this->frame, 0.5f, TRUE)) {
		this->motion = MOTION_RESTART_STAND;
	}
}

// Address: 0x000D5AC0
// Status: matching
void CArmKaijin::PlayFlyRight() {
	if (this->phase == 0) {
		this->animation = this->animations[46];
		this->frame = 0.0f;
		this->phase = 1;
		return;
	}
	if (AdvanceMotionFrame(this->animation, &this->frame, 0.5f, TRUE)) {
		this->phase = 2;
	}
}

// Address: 0x000D5B30
// Status: matching
void CArmKaijin::PlayLandRight() {
	if (this->phase == 0) {
		this->animation = this->animations[47];
		this->frame = 0.0f;
		this->phase = 1;
		return;
	}
	if (AdvanceMotionFrame(this->animation, &this->frame, 0.5f, TRUE)) {
		this->phase = 2;
	}
}

// Address: 0x000D5BA0
// Status: matching
void CArmKaijin::PlayFlyLeft() {
	if (this->phase == 0) {
		this->animation = this->animations[48];
		this->frame = 0.0f;
		this->phase = 1;
		return;
	}
	if (AdvanceMotionFrame(this->animation, &this->frame, 0.5f, TRUE)) {
		this->phase = 2;
	}
}

// Address: 0x000D5C10
// Status: matching
void CArmKaijin::PlayLandLeft() {
	if (this->phase == 0) {
		this->animation = this->animations[49];
		this->frame = 0.0f;
		this->phase = 1;
		return;
	}
	if (AdvanceMotionFrame(this->animation, &this->frame, 0.5f, TRUE)) {
		this->phase = 2;
	}
}

// Address: 0x000D5C80
// Status: matching
void CArmKaijin::PlayThrownUp() {
	if (this->phase == 0) {
		this->animation = this->animations[20];
		this->frame = 0.0f;
		this->phase = 1;
		return;
	}
	AdvanceMotionFrame(this->animation, &this->frame, 0.5f, FALSE);
}

// Address: 0x000D5CD0
// Status: matching
void CArmKaijin::PlayLandThrown() {
	if (this->phase == 0) {
		this->animation = this->animations[21];
		this->frame = 0.0f;
		this->phase = 1;
		return;
	}
	if (AdvanceMotionFrame(this->animation, &this->frame, 0.5f, TRUE)) {
		this->phase = 2;
	}
}

// Address: 0x000D5D30
// Status: matching
// Looks for the playing animation in the 55 entries of the table and starts
// its counterpart: 0 and 1 (and 0x2E-0x31 after them) swap, the others go to
// entry 0x2D.
void CArmKaijin::PlayTagged() {
	if (this->phase == 0) {
		Motion * * table = this->animations;
		UINT i = 0;
		Motion * * entry = table;
		do {
			if (this->animation == *entry) {
				switch (i) {
				case 0:
				case 0x2E:
				case 0x2F:
					this->animation = table[0];
					break;
				case 1:
				case 0x30:
				case 0x31:
					this->animation = table[1];
					break;
				default:
					this->animation = table[0x2D];
				}
				break;
			}
			i++;
			entry++;
		} while (i < 0x37);
		this->frame = 0.0f;
		this->phase = 1;
		return;
	}
	if (AdvanceMotionFrame(this->animation, &this->frame, 0.5f, TRUE)) {
		this->motion = MOTION_HOLD_LAST_FRAME;
	}
}

// Address: 0x000D5E20
// Status: matching
// Puts the animation at its last frame.
void CArmKaijin::HoldLastFrame() {
	if (this->phase == 0) {
		int frames = this->animation->frames;
		this->phase = 1;
		this->frame = (float)frames - 1.0f;
	}
}
