/* JSRF Decompilation: JSRF/Player/PlayerHits.cpp
Contacts and hits: which contact counts first, the light and the heavy hit and the ways to fall from them,
drowning and falling out of the stage, and the meeting of two players. Also the steps of the wall ride and of
the air of a halfpipe.
*/

#include "PlayerHits.hpp"

// One step of a wall ride along the heading. Returns 3 while the wall goes on and nothing touches the body; else
// MoveAirborne makes the step, and *out is the side the body was hit from (TargetDirectionClass).
// Address: 0x00090640
// Status: matching
int CPlayer::MoveWallRide(int * out) {
	int result = ePLAYERMOVE_AIR;
	D3DVECTOR pos;
	D3DVECTOR normal;
	D3DVECTOR next;
	float side[3];
	D3DVECTOR offset;
	D3DVECTOR points[5];
	D3DVECTOR ray[3]; // from, to for the +radius side, to for the -radius side
	SegmentHits probe;
	D3DVECTOR offset2;
	D3DVECTOR moved[5];
	D3DVECTOR body;
	CollisionContact contacts[20];
	PushIdentityMatrix();
	TranslateCoord(&this->position.x);
	TranslateCoord(&this->triangleMove.x);
	TranslateCoord(&this->contactPush.x);
	RotateY(this->angles[1]);
	RotateX(-this->savedPitch);
	TransformVertex(&body.x, &this->probePoints[22].x);
	Translate(0.0f, 0.0f, this->speedForwards);
	TransformVertex(&next.x, &this->probePoints[22].x);
	PopMatrix();
	this->triangleMove.x = 0.0f;
	this->triangleMove.y = 0.0f;
	this->triangleMove.z = 0.0f;
	this->triangleTurn = 0;
	this->contactPush.x = 0;
	this->contactPush.y = 0;
	this->contactPush.z = 0;
	pos = next;
	if (this->stageQuery.results.stageResultCnt > 0 || this->stageQuery.results.objectResultCnt > 0 || this->stageQuery.results.stageGrindPathResultCnt > 0 || this->stageQuery.results.objectGrindPathResultCnt > 0) {
		PushIdentityMatrix();
		TranslateCoord(&pos.x);
		RotateY(this->angles[1]);
		RotateX(-this->savedPitch);
		TranslateCoord(&this->probePoints[22].x);
		TransformVertex(&ray[0].x, NULL);
		side[0] = this->stats->move[this->invincible].wallProbe[0];
		side[1] = 0.0f;
		side[2] = 0.0f;
		TransformVertex(&ray[1].x, side);
		side[0] = -this->stats->move[this->invincible].wallProbe[0];
		side[1] = 0.0f;
		side[2] = 0.0f;
		TransformVertex(&ray[2].x, side);
		PopMatrix();
		int * angle = out;
		BOOL wall = FALSE;
		if (this->wallOnLeft) {
			if (g_collisionManager.TraceSegment(&this->stageQuery.results, &ray[0], &ray[2], &probe, eSURFACE_WALLRIDE, -1)) {
				wall = TRUE;
			}
		} else {
			if (g_collisionManager.TraceSegment(&this->stageQuery.results, &ray[0], &ray[1], &probe, eSURFACE_WALLRIDE, -1)) {
				wall = TRUE;
			}
		}
		if (wall) {
			void * hit;
			int heading;
			if (g_collisionManager.NearestContact(&probe, &hit)) {
				normal = ((SegmentObjectHit *)hit)->normal;
				this->wallAttribute = ((SegmentObjectHit *)hit)->attribute;
				MakePlane((float *)&this->surfacePlane, (float *)&((SegmentObjectHit *)hit)->vertices[3], (float *)&((SegmentObjectHit *)hit)->vertices[4], (float *)&((SegmentObjectHit *)hit)->vertices[5]);
			} else {
				normal = ((SegmentStageHit *)hit)->normal;
				this->wallAttribute = ((SegmentStageHit *)hit)->attribute;
				MakePlane((float *)&this->surfacePlane, (float *)&((SegmentStageHit *)hit)->vertices[0], (float *)&((SegmentStageHit *)hit)->vertices[1], (float *)&((SegmentStageHit *)hit)->vertices[2]);
			}
			heading = this->HeadingOnPlane(&this->surfacePlane);
			normal.y = 0.0f;
			vNormalized(&normal, &normal);
			PushIdentityMatrix();
			TranslateCoord(&pos.x);
			RotateY(heading);
			RotateX(-this->savedPitch);
			TransformVertex(&points[0].x, &this->probePoints[23].x);
			TransformVertex(&points[1].x, &this->probePoints[24].x);
			TransformVertex(&points[2].x, &this->probePoints[25].x);
			TransformVertex(&points[3].x, &this->probePoints[26].x);
			TransformVertex(&points[4].x, &this->probePoints[27].x);
			PopMatrix();
			UINT count = this->SweepSphere(&this->bodyPoints[0], &points[0], 0, contacts, 0, eSURFACEMASK_WALLS, 2.0f);
			count = this->SweepSphere(&this->bodyPoints[1], &points[1], 0, contacts, count, eSURFACEMASK_WALLS, 2.0f);
			count = this->SweepSphere(&this->bodyPoints[2], &points[2], 0, contacts, count, eSURFACEMASK_WALLS, 2.0f);
			count = this->SweepSphere(&this->bodyPoints[3], &points[3], 0, contacts, count, eSURFACEMASK_WALLS, 2.0f);
			count = this->SweepSphere(&this->bodyPoints[4], &points[4], 0, contacts, count, eSURFACEMASK_WALLS, 2.0f);
			if (count > 0) {
				this->PushOut(&offset, contacts, count, NULL);
				vSum(&moved[0], &points[0], &offset);
				vSum(&moved[1], &points[1], &offset);
				vSum(&moved[2], &points[2], &offset);
				vSum(&moved[3], &points[3], &offset);
				vSum(&moved[4], &points[4], &offset);
				vAdd(&pos, &offset);
				UINT count2 = this->SweepBody(&moved[0], &points[0], contacts, count, eSURFACEMASK_WALLS, 2.0f);
				if (count2 > count) {
					pos.x = next.x;
					pos.y = next.y;
					pos.z = next.z;
					this->PushOut(&offset2, contacts, count2, NULL);
					vAdd(&pos, &offset2);
				}
			} else {
				result = ePLAYERMOVE_WALL;
			}
			if (result != ePLAYERMOVE_WALL) {
				*angle = this->TargetDirectionClass(&next, &pos, -this->savedPitch);
			}
		}
		if (result != ePLAYERMOVE_WALL) {
			return this->MoveAirborne(out, &next);
		}
	}
	PushIdentityMatrix();
	TranslateCoord(&pos.x);
	RotateY(this->angles[1]);
	RotateX(-this->savedPitch);
	Translate(-this->probePoints[22].x, -this->probePoints[22].y, -this->probePoints[22].z);
	TransformVertex(&this->position.x, NULL);
	TransformVertex(&this->bodyPoints[0].x, &this->probePoints[23].x);
	TransformVertex(&this->bodyPoints[1].x, &this->probePoints[24].x);
	TransformVertex(&this->bodyPoints[2].x, &this->probePoints[25].x);
	TransformVertex(&this->bodyPoints[3].x, &this->probePoints[26].x);
	TransformVertex(&this->bodyPoints[4].x, &this->probePoints[27].x);
	PopMatrix();
	return result;
}

// Address: 0x00090CA0
// Status: matching
// As MoveWallRide, for the air of a halfpipe: over the lip it keeps to the point MoveAlongLip gives, and tests
// the move against lips, rails and the stage. Returns 2 when it catches a rail, 1 when it hits the stage.
int CPlayer::MovePipeAir(int * heading, int wantsHandplant) {
	D3DVECTOR pos;
	int result = ePLAYERMOVE_AIR;
	D3DVECTOR ground;
	D3DVECTOR next;
	D3DVECTOR step;
	D3DVECTOR points[5];
	D3DVECTOR offset2;
	D3DVECTOR moved[5];
	CollisionContact contacts[20];
	BOOL onWall = FALSE;
	if (this->lipQueryOn != 0) {
		this->lipHeading = this->MoveAlongLip(&ground);
		if (this->position.y >= ground.y) {
			ground.y = this->position.y;
			PushIdentityMatrix();
			TranslateCoord(&ground.x);
			RotateY(this->lipHeading);
			Translate(0.0f, this->verticalSpeed, 0.0f);
			TransformVertex(&step.x, NULL);
			PopMatrix();
			PushIdentityMatrix();
			TranslateCoord(&step.x);
			RotateX(this->angles[0]);
			RotateZ(this->angles[2]);
			RotateY(this->angles[1]);
			TransformVertex(&next.x, &this->probePoints[8].x);
			PopMatrix();
			onWall = TRUE;
		} else {
			this->lipQueryOn = 0;
		}
	}
	if (!onWall) {
		PushIdentityMatrix();
		TranslateCoord(&this->position.x);
		TranslateCoord(&this->triangleOffset.x);
		TranslateCoord(&this->contactPush.x);
		RotateY(this->lipHeading);
		Translate(0.0f, this->verticalSpeed, this->speedForwards);
		TransformVertex(&step.x, NULL);
		PopMatrix();
		PushIdentityMatrix();
		TranslateCoord(&step.x);
		RotateX(this->angles[0]);
		RotateZ(this->angles[2]);
		RotateY(this->angles[1]);
		TransformVertex(&next.x, &this->probePoints[8].x);
		PopMatrix();
	}
	this->triangleMove.x = 0.0f;
	this->triangleMove.y = 0.0f;
	this->triangleMove.z = 0.0f;
	this->triangleTurn = 0;
	this->contactPush.x = 0;
	this->contactPush.y = 0;
	this->contactPush.z = 0;
	if (this->lipQueryOn == 0 && this->verticalSpeed > 0.0f) {
		if (this->FindLip(&step, &this->position)) {
			this->lipQueryOn = 1;
		}
		if (this->lipQueryOn == 0) {
			// a defect: pos is not set yet, so the search starts from what the stack holds
			if (this->FindLip(&pos, &this->bodyPoint5) || this->FindLip(&pos, &this->bodyPoint6)) {
				this->lipQueryOn = 1;
			}
		}
	}
	pos = next;
	if (this->skipRailSearch == 0) {
		if (this->FindRail(&pos, &this->bodyPoint5, wantsHandplant) || this->FindRail(&pos, &this->bodyPoint6, wantsHandplant) || this->FindRail(&step, &this->position, wantsHandplant)) {
			return ePLAYERMOVE_RAIL;
		}
	}
	if (this->stageQuery.results.stageResultCnt > 0 || this->stageQuery.results.objectResultCnt > 0 || this->stageQuery.results.stageGrindPathResultCnt > 0 || this->stageQuery.results.objectGrindPathResultCnt > 0) {
		PushIdentityMatrix();
		TranslateCoord(&pos.x);
		RotateX(this->angles[0]);
		RotateZ(this->angles[2]);
		RotateY(this->angles[1]);
		Translate(-this->probePoints[8].x, -this->probePoints[8].y, -this->probePoints[8].z);
		TransformVertex(&points[0].x, &this->probePoints[9].x);
		TransformVertex(&points[1].x, &this->probePoints[10].x);
		TransformVertex(&points[2].x, &this->probePoints[11].x);
		TransformVertex(&points[3].x, &this->probePoints[12].x);
		TransformVertex(&points[4].x, &this->probePoints[13].x);
		PopMatrix();
		UINT count = this->SweepSphere(&this->bodyPoints[0], &points[0], 0, contacts, 0, eSURFACEMASK_WALLS, this->stats->move[this->invincible].stepDistance);
		count = this->SweepSphere(&this->bodyPoints[1], &points[1], 0, contacts, count, eSURFACEMASK_WALLS, this->stats->move[this->invincible].stepDistance);
		count = this->SweepSphere(&this->bodyPoints[2], &points[2], 0, contacts, count, eSURFACEMASK_WALLS, this->stats->move[this->invincible].stepDistance);
		count = this->SweepSphere(&this->bodyPoints[3], &points[3], 0, contacts, count, eSURFACEMASK_WALLS, this->stats->move[this->invincible].stepDistance);
		count = this->SweepSphere(&this->bodyPoints[4], &points[4], 0, contacts, count, eSURFACEMASK_WALLS, this->stats->move[this->invincible].stepDistance);
		if (count > 0) {
			this->PushOut(&ground, contacts, count, NULL);
			vSum(&moved[0], &points[0], &ground);
			vSum(&moved[1], &points[1], &ground);
			vSum(&moved[2], &points[2], &ground);
			vSum(&moved[3], &points[3], &ground);
			vSum(&moved[4], &points[4], &ground);
			vAdd(&pos, &ground);
			UINT count2 = this->SweepBody(&moved[0], &points[0], contacts, count, eSURFACEMASK_WALLS, this->stats->move[this->invincible].stepDistance);
			if (count2 > count) {
				pos.x = next.x;
				pos.y = next.y;
				pos.z = next.z;
				this->PushOut(&offset2, contacts, count2, NULL);
				vAdd(&pos, &offset2);
			}
			*heading = this->TargetDirectionClass(&next, &pos, -this->pitch);
		}
		result = this->HitStageDefault(&pos, this->angles, &this->bodyPoint5);
		if (result == ePLAYERMOVE_AIR) {
			result = this->HitStageDefault(&pos, this->angles, &this->bodyPoint6);
		}
	}
	this->bodyPoint5 = pos;
	PushIdentityMatrix();
	TranslateCoord(&pos.x);
	RotateX(this->angles[0]);
	RotateZ(this->angles[2]);
	RotateY(this->angles[1]);
	TransformVertex(&this->bodyPoint6.x, &g_bodyPoint6Offset.x);
	Translate(-this->probePoints[8].x, -this->probePoints[8].y, -this->probePoints[8].z);
	TransformVertex(&this->position.x, NULL);
	TransformVertex(&this->bodyPoints[0].x, &this->probePoints[9].x);
	TransformVertex(&this->bodyPoints[1].x, &this->probePoints[10].x);
	TransformVertex(&this->bodyPoints[2].x, &this->probePoints[11].x);
	TransformVertex(&this->bodyPoints[3].x, &this->probePoints[12].x);
	TransformVertex(&this->bodyPoints[4].x, &this->probePoints[13].x);
	PopMatrix();
	this->railFrontOnly = 0;
	this->ignoreHalfpipe = 0;
	return result;
}

// The contact that counts first, in the order of g_contactTypeOrder: returns its ePLAYERCONTACT with the
// side and the speed of the hit.

// Address: 0x00091380
// Status: matching
int CPlayer::FindPriorityContact(int * side, float * hitSpeed) {
	if (IsTalkWaitOrTurn()) {
		return ePLAYERCONTACT_NONE;
	}
	if (IsPadPlayerAutoskating()) {
		return ePLAYERCONTACT_NONE;
	}
	this->contactController = -1;
	this->contactTeam = -1;
	for (UINT i = 0; i < 8; i++) {
		for (ColliderResult * c = this->sphereQuery.results; c != NULL; c = c->next) {
			UINT kind = g_contactTypeOrder[i];
			if (c->otherType != kind) {
				continue;
			}
			switch (kind) {
			case eCOLLIDERTYPE_PLAYER:
				switch (c->selfCondition) {
				case ePLAYERCONDITION_TALKING:
					return ePLAYERCONTACT_NONE;
				}
				switch (c->otherCondition) {
				case ePLAYERCONDITION_NORMAL:
				case ePLAYERCONDITION_INVINCIBLE:
				case ePLAYERCONDITION_BOOSTING:
					return TakePlayerContact(side, hitSpeed, 0.5f);
				case ePLAYERCONDITION_TALKING:
					TakePlayerContact(side, hitSpeed, 1.0f);
					return ePLAYERCONTACT_NONE;
				default:
					return ePLAYERCONTACT_NONE;
				}
			case eCOLLIDERTYPE_ENEMY:
				switch (c->selfCondition) {
				case ePLAYERCONDITION_TALKING:
				case ePLAYERCONDITION_BOOSTING:
					return ePLAYERCONTACT_NONE;
				}
				return FindEnemyContact(side, hitSpeed);
			case eCOLLIDERTYPE_SLAM:
				switch (c->selfCondition) {
				case ePLAYERCONDITION_NORMAL:
					break;
				case ePLAYERCONDITION_TALKING:
				case ePLAYERCONDITION_INVINCIBLE:
					return ePLAYERCONTACT_NONE;
				}
				return FindSlamContact(side, hitSpeed);
			case eCOLLIDERTYPE_TRAIN:
				switch (c->selfCondition) {
				case ePLAYERCONDITION_NORMAL:
					break;
				case ePLAYERCONDITION_TALKING:
				case ePLAYERCONDITION_INVINCIBLE:
					return ePLAYERCONTACT_NONE;
				}
				return FindTrainOrFootContact(side, hitSpeed);
			case eCOLLIDERTYPE_BARRICADE:
				switch (c->selfCondition) {
				case ePLAYERCONDITION_NORMAL:
					break;
				case ePLAYERCONDITION_TALKING:
				case ePLAYERCONDITION_INVINCIBLE:
					return ePLAYERCONTACT_NONE;
				}
				return FindBarricadeContact(side, hitSpeed);
			case eCOLLIDERTYPE_EXPLOSION:
				switch (c->selfCondition) {
				case ePLAYERCONDITION_NORMAL:
					break;
				case ePLAYERCONDITION_TALKING:
				case ePLAYERCONDITION_INVINCIBLE:
					return ePLAYERCONTACT_NONE;
				}
				return FindExplosionContact(side, hitSpeed);
			case eCOLLIDERTYPE_FIRE:
				switch (c->selfCondition) {
				case ePLAYERCONDITION_NORMAL:
					break;
				case ePLAYERCONDITION_TALKING:
				case ePLAYERCONDITION_INVINCIBLE:
					return ePLAYERCONTACT_NONE;
				}
				return FindFireContact(side, hitSpeed);
			case eCOLLIDERTYPE_SHOT:
				switch (c->selfCondition) {
				case ePLAYERCONDITION_NORMAL:
					break;
				case ePLAYERCONDITION_TALKING:
				case ePLAYERCONDITION_INVINCIBLE:
					return ePLAYERCONTACT_NONE;
				}
				return FindGunContact(side, hitSpeed);
			}
		}
	}
	return ePLAYERCONTACT_NONE;
}

// Address: 0x00091580
// Status: matching
void CPlayer::UpdateLightHit() {
	int side;
	float hitSpeed;
	FollowTagStamina();
	int kind = FindPriorityContact(&side, &hitSpeed);
	int angle = 0;
	int result = MoveStep(&angle, NULL);
	ClearOverlayState();
	if (g_lightHitContactMethods[kind] != NULL && (this->*g_lightHitContactMethods[kind])(side, hitSpeed)) {
		return;
	}
	(this->*g_lightHitMoveResultMethods[result])(angle);
}

// Address: 0x00091600
// Status: matching
void CPlayer::DispatchLightHitInAir(int direction) {
	(this->*g_lightHitInAirHandlers[direction])();
}

// Address: 0x00091610
// Status: matching
void CPlayer::DispatchLightHitOnGround(int direction) {
	(this->*g_lightHitOnGroundHandlers[direction])();
}

// Address: 0x00091620
// Status: matching
void CPlayer::DispatchLightHitOnRail(int direction) {
	(this->*g_lightHitOnRailHandlers[direction])();
}

// Address: 0x00091630
// Status: matching
void CPlayer::DispatchLightHitOnWall(int direction) {
	(this->*g_lightHitOnWallHandlers[direction])();
}

// Address: 0x00091640
// Status: matching
void CPlayer::GroundCoast() {
	if (this->hitAnimationOver) {
		if (!this->tiredTimer) {
			EnterSkate(eLANDING_PLAIN);
		}
	} else if (this->animationDone) {
		if (this->dead && !this->willPlayVictoryDance) {
			die(ePLAYERANIMATION_DIE);
		} else if (!this->tiredTimer) {
			EnterSkate(eLANDING_PLAIN);
		} else {
			this->hitAnimationOver = 1;
			this->requestedAnimation = ePLAYERANIMATION_TIRED;
		}
	} else if (IsOnHalfpipe()) {
		if (this->speedForwards >= 0.0f) {
			this->angles[1] = TurnAngle(this->angles[1], this->downHeading, 0x38E);
		} else {
			this->angles[1] = TurnAngle(this->angles[1], this->downHeading + 0x8000, 0x38E);
		}
	} else {
		ApplyDeceleration();
	}
}

// Address: 0x00091720
// Status: matching
void CPlayer::GroundStop() {
	if (this->hitAnimationOver) {
		if (!this->tiredTimer) {
			EnterSkate(eLANDING_PLAIN);
		}
	} else if (this->animationDone) {
		if (this->dead && !this->willPlayVictoryDance) {
			die(ePLAYERANIMATION_DIE);
		} else if (!this->tiredTimer) {
			EnterSkate(eLANDING_PLAIN);
		} else {
			this->hitAnimationOver = 1;
			this->requestedAnimation = ePLAYERANIMATION_TIRED;
		}
	} else if (IsOnHalfpipe()) {
		if (this->speedForwards >= 0.0f) {
			this->angles[1] = TurnAngle(this->angles[1], this->downHeading, 0x38E);
		} else {
			this->angles[1] = TurnAngle(this->angles[1], this->downHeading + 0x8000, 0x38E);
		}
	} else {
		this->speedForwards = 0.0f;
		this->deceleration = 0.0f;
	}
}

// Address: 0x00091810
// Status: matching
void CPlayer::UpdateAirHitFrame() {
	AddStageQuery();
	SetupSphereQuery();
	PlaceBackTag();
}

// Address: 0x00091830
// Status: matching
void CPlayer::UpdateHeavyHit() {
	int side;
	float hitSpeed;
	FollowTagStamina();
	int kind = FindPriorityContact(&side, &hitSpeed);
	int angle = 0;
	int result = MoveAirborne(&angle, NULL);
	ClearOverlayState();
	if (g_heavyHitContactMethods[kind] != NULL && (this->*g_heavyHitContactMethods[kind])(side, hitSpeed)) {
		return;
	}
	(this->*g_heavyHitMoveResultMethods[result])(angle);
}

// Address: 0x000918B0
// Status: matching
void CPlayer::DispatchHeavyHitInAir(int direction) {
	(this->*g_heavyHitInAirHandlers[direction])();
}

// Address: 0x000918C0
// Status: matching
void CPlayer::DispatchHeavyHitOnGround(int direction) {
	(this->*g_heavyHitOnGroundHandlers[direction])();
}

// Address: 0x000918D0
// Status: matching
void CPlayer::DispatchHeavyHitOnRail(int direction) {
	(this->*g_heavyHitOnRailHandlers[direction])();
}

// Address: 0x000918E0
// Status: matching
void CPlayer::DispatchHeavyHitOnWall(int direction) {
	(this->*g_heavyHitOnWallHandlers[direction])();
}

// Address: 0x000918F0
// Status: matching
void CPlayer::ApplyFallStep() {
	this->verticalSpeed -= this->fallStep;
	float limit = -this->stats->fallLimit;
	if (this->verticalSpeed < limit) {
		this->verticalSpeed = limit;
	}
}

// Address: 0x00091930
// Status: matching
void CPlayer::EnterLightHit() {
	this->deceleration = -(this->speedForwards / this->params->decelDivisor);
	this->movementState = MOVESTATE_DMGLIGHT;
	this->hitAnimationOver = 0;
	this->requestedAnimation = IsFallingBackward() ? ePLAYERANIMATION_LANDBACKWARD : ePLAYERANIMATION_LANDFORWARD;
}

// The same as SetJumpCurve.
// Address: 0x00091980
// Status: matching
void CPlayer::SetJumpSteps(float distance, UINT riseFrames, UINT fallFrames) {
	UINT rise = 0;
	for (UINT i = 0; i < riseFrames; i++) {
		rise += i + 1;
	}
	this->riseStep = distance / rise;
	this->verticalSpeed = riseFrames * this->riseStep;
	UINT fall = 0;
	for (UINT j = 0; j < fallFrames; j++) {
		fall += j + 1;
	}
	this->fallStep = distance / fall;
}

// Address: 0x00091A10
// Status: matching
void CPlayer::SetFallStep(float distance, UINT fallFrames) {
	UINT fall = 0;
	for (UINT i = 0; i < fallFrames; i++) {
		fall += i + 1;
	}
	this->fallStep = distance / fall;
	this->verticalSpeed = 0.0f;
}

// Address: 0x00091A60
// Status: matching
// The pitch from the slope: its angle when the player moves up it, forwards or backwards, 0 when it moves
// down; with groundObjectHeld the other way round.
void CPlayer::SetPitchFromSlope() {
	int contact = this->slopeAngle;
	this->angles[0] = 0;
	this->angles[2] = 0;
	if (this->groundObjectHeld != 0) {
		if (contact <= 0) {
			if (this->speedForwards < 0.0f) {
				this->pitch = 0;
			} else {
				this->pitch = contact;
			}
		} else {
			if (this->speedForwards < 0.0f) {
				this->pitch = contact;
			} else {
				this->pitch = 0;
			}
		}
	} else {
		if (contact > 0) {
			if (this->speedForwards < 0.0f) {
				this->pitch = 0;
			} else {
				this->pitch = contact;
			}
		} else {
			if (this->speedForwards < 0.0f) {
				this->pitch = contact;
			} else {
				this->pitch = 0;
			}
		}
	}
}

// Address: 0x00091AB0
// Status: matching
void CPlayer::UpdateStageFallFrame() {
	PlaceBackTag();
}

// Address: 0x00091AC0
// Status: matching
void CPlayer::UpdateDrown() {
	this->position.x += this->respawnStepX;
	this->position.y += this->respawnStepY;
	this->position.z += this->respawnStepZ;
	FollowTagStamina();
	ClearOverlayState();
	if (--this->respawnTimer == 0) {
		CPlayerInput * state = (CPlayerInput *)getParentAction();
		state->playerMember->startSpeed = 0.0f;
		state->playerMember->startPosition.x = this->deathWarpPosition.x;
		state->playerMember->startPosition.y = this->deathWarpPosition.y;
		state->playerMember->startPosition.z = this->deathWarpPosition.z;
		state->playerMember->startAngles[0] = this->deathWarpAngles[0];
		state->playerMember->startAngles[1] = this->deathWarpAngles[1];
		state->playerMember->startAngles[2] = this->deathWarpAngles[2];
		ResetAtStart(state->playerMember, this->willPlayVictoryDance);
		if (this->racePathMember != NULL) {
			this->racePathMember->section = this->deathWarpSection;
		}
		this->cameraMode = CAMMODE_DEFAULT;
		this->requestedAnimation = ePLAYERANIMATION_CLIMB;
		this->movementState = MOVESTATE_CLIMB;
		SetCameraFade(0, 1.0f / 60.0f);
		StopFallVoice();
		DealDamage(this->stats->damageStageFall, -1, eHITEFFECT_NONE, 0);
	}
}

// Address: 0x00091C00
// Status: matching
void CPlayer::SkateWhenAnimationDone() {
	FollowTagStamina();
	ClearOverlayState();
	if (this->animationDone) {
		EnterSkate(eLANDING_PLAIN);
	}
}

// Address: 0x00091C30
// Status: matching
void CPlayer::UpdatePitToStart() {
	this->position.x += this->respawnStepX;
	this->position.y += this->respawnStepY;
	this->position.z += this->respawnStepZ;
	FollowTagStamina();
	ClearOverlayState();
	if (--this->respawnTimer == 0) {
		CPlayerInput * state = (CPlayerInput *)getParentAction();
		state->playerMember->startSpeed = 0.0f;
		state->playerMember->startPosition.x = this->startPosition.x;
		state->playerMember->startPosition.y = this->startPosition.y;
		state->playerMember->startPosition.z = this->startPosition.z;
		state->playerMember->startAngles[0] = this->startAngles[0];
		state->playerMember->startAngles[1] = this->startAngles[1];
		state->playerMember->startAngles[2] = this->startAngles[2];
		ResetAtStart(state->playerMember, this->willPlayVictoryDance);
		if (this->racePathMember != NULL) {
			this->racePathMember->section = this->startSection;
		}
		this->cameraMode = CAMMODE_DEFAULT;
		this->requestedAnimation = ePLAYERANIMATION_RESPAWN;
		this->movementState = MOVESTATE_RESPAWNATSTART;
		SetCameraFade(0, 1.0f / 60.0f);
		StopFallVoice();
		DealDamage(this->stats->damageStageFall, -1, eHITEFFECT_NONE, 0);
	}
}

// Address: 0x00091D70
// Status: matching
void CPlayer::UpdatePit() {
	this->position.x += this->respawnStepX;
	this->position.y += this->respawnStepY;
	this->position.z += this->respawnStepZ;
	FollowTagStamina();
	ClearOverlayState();
	if (--this->respawnTimer == 0) {
		CPlayerInput * state = (CPlayerInput *)getParentAction();
		state->playerMember->startSpeed = 0.0f;
		state->playerMember->startPosition.x = this->deathWarpPosition.x;
		state->playerMember->startPosition.y = this->deathWarpPosition.y;
		state->playerMember->startPosition.z = this->deathWarpPosition.z;
		state->playerMember->startAngles[0] = this->deathWarpAngles[0];
		state->playerMember->startAngles[1] = this->deathWarpAngles[1];
		state->playerMember->startAngles[2] = this->deathWarpAngles[2];
		ResetAtStart(state->playerMember, this->willPlayVictoryDance);
		if (this->racePathMember != NULL) {
			this->racePathMember->section = this->deathWarpSection;
		}
		this->cameraMode = CAMMODE_DEFAULT;
		this->requestedAnimation = ePLAYERANIMATION_RESPAWN;
		this->movementState = MOVESTATE_RESPAWN;
		SetCameraFade(0, 1.0f / 60.0f);
		StopFallVoice();
		DealDamage(this->stats->damageStageFall, -1, eHITEFFECT_NONE, 0);
	}
}

// Address: 0x00091EB0
// Status: matching
int CPlayer::ReverseLightHit() {
	this->cameraMode = CAMMODE_DEFAULT;
	this->deceleration = this->speedForwards / this->params->reverseDecelDivisor;
	this->skipRailSearch = 1;
	this->speedForwards = this->speedForwards * -1.0f;
	ApplyDeceleration();
	this->movementState = MOVESTATE_DMGLIGHT;
	this->hitAnimationOver = 0;
	this->requestedAnimation = IsOnHalfpipe() ? ePLAYERANIMATION_HITFRONT : ePLAYERANIMATION_HITSIDE;
	return 1;
}

// Address: 0x00091F30
// Status: matching
int CPlayer::ReverseHitDamaged() {
	this->cameraMode = CAMMODE_DEFAULT;
	this->deceleration = this->speedForwards / this->params->reverseDecelDivisor;
	this->skipRailSearch = 1;
	this->speedForwards = this->speedForwards * -1.0f;
	ApplyDeceleration();
	this->movementState = MOVESTATE_DMGLIGHT;
	this->hitAnimationOver = 0;
	this->requestedAnimation = ePLAYERANIMATION_HITFRONT;
	DealDamage(this->stats->damageReverseHit, 2, eHITEFFECT_SLAM, 1);
	return 1;
}

// Address: 0x00091FC0
// Status: matching
int CPlayer::ReverseHeavyHit() {
	this->speedForwards = this->speedForwards * -0.3f;
	this->cameraMode = CAMMODE_DEFAULT;
	this->deceleration = -(this->speedForwards / this->params->reverseDecelDivisor);
	this->skipRailSearch = 1;
	SetFallStep(this->stats->knockHeight, this->stats->knockFrames >> 1);
	SetPitchFromSlope();
	this->pitch = 0;
	this->movementState = MOVESTATE_DMGHEAVY;
	this->requestedAnimation = ePLAYERANIMATION_KNOCKBACKWARD;
	DealDamage(this->stats->damageReverseHit, 2, eHITEFFECT_SLAM, 1);
	return 1;
}

// Address: 0x00092060
// Status: matching
int CPlayer::ReverseHalfHeavyHit() {
	this->speedForwards = this->speedForwards * -0.5f;
	this->cameraMode = CAMMODE_DEFAULT;
	this->deceleration = -(this->speedForwards / this->params->reverseDecelDivisor);
	this->skipRailSearch = 1;
	SetFallStep(this->stats->knockHeight, this->stats->knockFrames >> 1);
	SetPitchFromSlope();
	this->pitch = 0;
	this->movementState = MOVESTATE_DMGHEAVY;
	this->requestedAnimation = ePLAYERANIMATION_KNOCKBACKWARD;
	DealDamage(this->stats->damageReverseHit, 2, eHITEFFECT_SLAM, 1);
	return 1;
}

// Address: 0x00092100
// Status: matching
int CPlayer::KnockBackward() {
	this->cameraMode = CAMMODE_DEFAULT;
	this->speedForwards = -0.92592591f;
	this->deceleration = 0.0f;
	this->skipRailSearch = 1;
	SetJumpSteps(this->stats->knockHeight, this->stats->knockFrames >> 1, this->stats->knockFrames >> 1);
	SetPitchFromSlope();
	this->triangleOffset = this->triangleMove;
	this->pitch = 0;
	this->movementState = MOVESTATE_DMGHEAVY;
	this->requestedAnimation = ePLAYERANIMATION_KNOCKBACKWARD;
	this->triangleOffset.y = 0;
	return 1;
}

// Address: 0x000921A0
// Status: matching
int CPlayer::ReverseFromFrontHit() {
	this->cameraMode = CAMMODE_DEFAULT;
	this->deceleration = this->speedForwards / this->params->decelDivisor;
	this->skipRailSearch = 1;
	this->movementState = MOVESTATE_DMGLIGHT;
	this->hitAnimationOver = 0;
	this->requestedAnimation = ePLAYERANIMATION_HITFRONT;
	this->speedForwards = this->speedForwards * -1.0f;
	return 1;
}

// Address: 0x00092200
// Status: matching
int CPlayer::ReverseFromSideHit() {
	this->cameraMode = CAMMODE_DEFAULT;
	this->deceleration = this->speedForwards / this->params->decelDivisor;
	this->skipRailSearch = 1;
	this->movementState = MOVESTATE_DMGLIGHT;
	this->hitAnimationOver = 0;
	this->requestedAnimation = ePLAYERANIMATION_HITSIDE;
	this->speedForwards = this->speedForwards * -1.0f;
	return 1;
}

// Address: 0x00092260
// Status: matching
int CPlayer::KnockForward() {
	this->cameraMode = CAMMODE_DEFAULT;
	this->speedForwards = 0.92592591f;
	this->deceleration = 0.0f;
	this->skipRailSearch = 1;
	SetJumpSteps(this->stats->knockHeight, this->stats->knockFrames >> 1, this->stats->knockFrames >> 1);
	SetPitchFromSlope();
	this->triangleOffset = this->triangleMove;
	this->pitch = 0;
	this->movementState = MOVESTATE_DMGHEAVY;
	this->requestedAnimation = ePLAYERANIMATION_KNOCKFORWARD;
	this->triangleOffset.y = 0;
	return 1;
}

// Address: 0x00092300
// Status: matching
int CPlayer::BrakeFromRearHit() {
	this->cameraMode = CAMMODE_DEFAULT;
	this->deceleration = -(this->speedForwards / this->params->decelDivisor);
	this->skipRailSearch = 1;
	this->movementState = MOVESTATE_DMGLIGHT;
	this->hitAnimationOver = 0;
	this->requestedAnimation = ePLAYERANIMATION_HITREAR;
	return 1;
}

// Address: 0x00092350
// Status: matching
int CPlayer::BrakeFromRearSideHit() {
	this->cameraMode = CAMMODE_DEFAULT;
	this->deceleration = -(this->speedForwards / this->params->decelDivisor);
	this->skipRailSearch = 1;
	this->movementState = MOVESTATE_DMGLIGHT;
	this->hitAnimationOver = 0;
	this->requestedAnimation = ePLAYERANIMATION_HITREARSIDE;
	return 1;
}

// Address: 0x000923A0
// Status: matching
int CPlayer::KnockBackwardInAir() {
	this->cameraMode = CAMMODE_DEFAULT;
	this->speedForwards = -0.92592591f;
	this->deceleration = 0.0f;
	this->skipRailSearch = 1;
	SetJumpSteps(this->stats->knockHeight, this->stats->knockFrames >> 1, this->stats->knockFrames >> 1);
	SetPitchFromSlope();
	this->pitch = 0;
	this->movementState = MOVESTATE_DMGHEAVY;
	this->requestedAnimation = ePLAYERANIMATION_KNOCKBACKWARD;
	return 1;
}

// Address: 0x00092410
// Status: matching
int CPlayer::FallFromFrontHit() {
	this->speedForwards = this->speedForwards * 0.3f;
	this->cameraMode = CAMMODE_DEFAULT;
	this->deceleration = 0.0f;
	this->skipRailSearch = 1;
	SetFallStep(this->stats->knockHeight, this->stats->knockFrames >> 1);
	SetPitchFromSlope();
	this->pitch = 0;
	this->movementState = MOVESTATE_DMGHEAVY;
	this->requestedAnimation = ePLAYERANIMATION_HITFRONT;
	return 1;
}

// Address: 0x00092490
// Status: matching
int CPlayer::KnockForwardInAir() {
	this->cameraMode = CAMMODE_DEFAULT;
	this->speedForwards = 0.92592591f;
	this->deceleration = 0.0f;
	this->skipRailSearch = 1;
	SetJumpSteps(this->stats->knockHeight, this->stats->knockFrames >> 1, this->stats->knockFrames >> 1);
	this->pitch = 0;
	this->movementState = MOVESTATE_DMGHEAVY;
	this->requestedAnimation = ePLAYERANIMATION_KNOCKFORWARD;
	return 1;
}

// Address: 0x00092500
// Status: matching
int CPlayer::FallFromRearHit() {
	this->speedForwards = this->speedForwards * 0.3f;
	this->cameraMode = CAMMODE_DEFAULT;
	this->deceleration = 0.0f;
	this->skipRailSearch = 1;
	SetFallStep(this->stats->knockHeight, this->stats->knockFrames >> 1);
	SetPitchFromSlope();
	this->pitch = 0;
	this->movementState = MOVESTATE_DMGHEAVY;
	this->requestedAnimation = ePLAYERANIMATION_KNOCKFORWARD;
	return 1;
}

// Address: 0x00092580
// Status: matching
int CPlayer::Drown() {
	this->cameraMode = CAMMODE_STAGEFALL;
	this->respawnTimer = 60;
	PlayDrownSound();
	CEffectManager * mission = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
	if (mission != NULL) {
		mission->CreateEffect(eEFFECT_SPLASH, &this->deathWarpHit, NULL);
	}
	this->requestedAnimation = ePLAYERANIMATION_DROWN;
	SetCameraFade(0xFF000000, 1.0f / 60.0f);
	float x = this->deathWarpHit.x;
	this->position.x = x;
	float z = this->deathWarpHit.z;
	this->movementState = MOVESTATE_DROWN;
	this->position.z = z;
	this->respawnStepX = (x - this->lastPosition.x) * 0.5f;
	this->respawnStepY = (this->position.y - this->lastPosition.y) * 0.3f;
	this->respawnStepZ = (z - this->lastPosition.z) * 0.5f;
	PlayProfKDrown();
	this->respawnPosition = this->deathWarpPosition;
	this->respawnAngles[0] = this->deathWarpAngles[0];
	this->respawnAngles[1] = this->deathWarpAngles[1];
	this->respawnAngles[2] = this->deathWarpAngles[2];
	return 1;
}

// Address: 0x00092690
// Status: matching
int CPlayer::PitFallToStart() {
	this->cameraMode = CAMMODE_STAGEFALL;
	this->respawnTimer = 60;
	this->requestedAnimation = ePLAYERANIMATION_LONGFALL;
	SetCameraFade(0xFF000000, 1.0f / 60.0f);
	this->respawnStepX = this->position.x - this->lastPosition.x;
	this->movementState = MOVESTATE_PITTOSTART;
	this->respawnStepY = this->position.y - this->lastPosition.y;
	this->respawnStepZ = this->position.z - this->lastPosition.z;
	PlayProfKPit();
	this->respawnPosition = this->startPosition;
	this->respawnAngles[0] = this->startAngles[0];
	this->respawnAngles[1] = this->startAngles[1];
	this->respawnAngles[2] = this->startAngles[2];
	return 1;
}

// Address: 0x00092750
// Status: matching
int CPlayer::PitFall() {
	this->cameraMode = CAMMODE_STAGEFALL;
	this->respawnTimer = 60;
	this->requestedAnimation = ePLAYERANIMATION_LONGFALL;
	SetCameraFade(0xFF000000, 1.0f / 60.0f);
	this->respawnStepX = this->position.x - this->lastPosition.x;
	this->movementState = MOVESTATE_PIT;
	this->respawnStepY = this->position.y - this->lastPosition.y;
	this->respawnStepZ = this->position.z - this->lastPosition.z;
	PlayProfKPit();
	this->respawnPosition = this->deathWarpPosition;
	this->respawnAngles[0] = this->deathWarpAngles[0];
	this->respawnAngles[1] = this->deathWarpAngles[1];
	this->respawnAngles[2] = this->deathWarpAngles[2];
	return 1;
}

// Address: 0x00092810
// Status: matching
void CPlayer::dropBall() {
	D3DVECTOR direction;
	direction.x = 0.0f;
	direction.y = 1.0f;
	direction.z = 0.0f;
	if (this->heldItem == ITEM_BALL) {
		g_CarriedBall.ThrowBall(this->controllerIndex, -1, &this->attachPointsWorld[ePLAYERPOINT_THROW], &direction, this->bodyPoints, 2);
		this->heldItem = ITEM_NONE;
	}
}

// Address: 0x00092870
// Status: matching
void CPlayer::ThrowHeldBall() {
	D3DVECTOR forward;
	D3DVECTOR direction;
	forward.x = 0.0f;
	forward.y = 0.0f;
	forward.z = 1.0f;
	if (this->heldItem == ITEM_BALL) {
		PushIdentityMatrix();
		RotateX(this->angles[0]);
		RotateZ(this->angles[2]);
		RotateY(this->angles[1]);
		TransformNormal(&direction.x, &forward.x);
		PopMatrix();
		g_CarriedBall.ThrowBall(this->controllerIndex, -1, &this->attachPointsWorld[ePLAYERPOINT_THROW], &direction, this->bodyPoints, 3);
		this->heldItem = ITEM_NONE;
	}
}

// Address: 0x00092910
// Status: matching
void CPlayer::PassBall(int controllerIndex, int team) {
	if (controllerIndex != -1 && this->heldItem == ITEM_BALL) {
		CPlayerInput * state = (CPlayerInput *)g_lpActMan->GetAction((eACTID)(controllerIndex + eACTID_PLAYERINPUT_MIN));
		if (state != NULL) {
			CPlayer * other = (CPlayer *)g_lpActMan->GetAction(state->childActID);
			if (other != NULL && other->movementState != MOVESTATE_DEAD) {
				other->heldItem = ITEM_BALL;
				this->heldItem = ITEM_NONE;
				g_CarriedBall.SetState(CCarriedBall::STATE_PASSED);
				g_CarriedBall.PickUp(controllerIndex, team);
				return;
			}
		}
	}
	dropBall();
}

// Address: 0x000929A0
// Status: matching
void CPlayer::EnterHeavyHit() {
	SetFallStep(this->stats->knockHeight, this->stats->knockFrames >> 1);
	SetPitchFromSlope();
	this->pitch = 0;
	this->movementState = MOVESTATE_DMGHEAVY;
	this->requestedAnimation = IsFallingBackward() ? ePLAYERANIMATION_FALLBACKWARD : ePLAYERANIMATION_FALLFORWARD;
}

// Address: 0x00092A00
// Status: matching
int CPlayer::CrashLand() {
	this->cameraMode = CAMMODE_DEFAULT;
	this->deceleration = -(this->speedForwards / this->params->reverseDecelDivisor);
	this->skipRailSearch = 1;
	ApplyDeceleration();
	this->movementState = MOVESTATE_DMGLIGHT;
	this->hitAnimationOver = 0;
	this->requestedAnimation = ePLAYERANIMATION_CRASH;
	DealDamage(this->stats->damageFall, 3, eHITEFFECT_SLAM, 1);
	ThrowHeldBall();
	return 1;
}

// A contact with another player on the ground: the handler of the side from the table for the two speeds
// (slow, middle and fast, parted at 0.6944444 and 1.3888888).
// Address: 0x00092A80
// Status: matching
void CPlayer::GroundPlayerContact(int side, float hitSpeed) {
	if (this->speedForwards > 1.3888888f) {
		if (hitSpeed > 1.3888888f) {
			(this->*g_groundPlayerFastHardHandlers[side])();
		} else if (hitSpeed > 0.6944444f) {
			(this->*g_groundPlayerFastMidHandlers[side])();
		} else {
			(this->*g_groundPlayerFastSoftHandlers[side])();
		}
	} else if (this->speedForwards > 0.6944444f) {
		if (hitSpeed > 1.3888888f) {
			(this->*g_groundPlayerMidHardHandlers[side])();
		} else if (hitSpeed > 0.6944444f) {
			(this->*g_groundPlayerMidMidHandlers[side])();
		} else {
			(this->*g_groundPlayerMidSoftHandlers[side])();
		}
	} else {
		if (hitSpeed > 1.3888888f) {
			(this->*g_groundPlayerSlowHardHandlers[side])();
		} else if (hitSpeed > 0.6944444f) {
			(this->*g_groundPlayerSlowMidHandlers[side])();
		} else {
			(this->*g_groundPlayerSlowSoftHandlers[side])();
		}
	}
	this->invulnerableTimer = this->params->invulnerableTime;
}

// Address: 0x00092C10
// Status: matching
void CPlayer::AirPlayerContact(int side, float hitSpeed) {
	if (this->speedForwards > 1.3888888f) {
		if (hitSpeed > 1.3888888f) {
			(this->*g_airPlayerFastHardHandlers[side])();
		} else if (hitSpeed > 0.6944444f) {
			(this->*g_airPlayerFastMidHandlers[side])();
		} else {
			(this->*g_airPlayerFastSoftHandlers[side])();
		}
	} else if (this->speedForwards > 0.6944444f) {
		if (hitSpeed > 1.3888888f) {
			(this->*g_airPlayerMidHardHandlers[side])();
		} else if (hitSpeed > 0.6944444f) {
			(this->*g_airPlayerMidMidHandlers[side])();
		} else {
			(this->*g_airPlayerMidSoftHandlers[side])();
		}
	} else {
		if (hitSpeed > 1.3888888f) {
			(this->*g_airPlayerSlowHardHandlers[side])();
		} else if (hitSpeed > 0.6944444f) {
			(this->*g_airPlayerSlowMidHandlers[side])();
		} else {
			(this->*g_airPlayerSlowSoftHandlers[side])();
		}
	}
	this->invulnerableTimer = this->params->invulnerableTime;
}

// A contact with another player on a rail: the handler of the side from the table for the two speeds. Its
// result tells UpdateGrindState whether to stop.
// Address: 0x00092DA0
// Status: matching
int CPlayer::GrindPlayerContact(int side, float hitSpeed) {
	int result;
	if (this->speedForwards > 1.3888888f) {
		if (hitSpeed > 1.3888888f) {
			result = (this->*g_grindPlayerFastHardHandlers[side])();
		} else {
			result = (this->*g_grindPlayerFastSoftHandlers[side])();
		}
	} else {
		if (hitSpeed > 1.3888888f) {
			result = (this->*g_grindPlayerNotFastHardHandlers[side])();
		} else {
			result = (this->*g_grindPlayerNotFastSoftHandlers[side])();
		}
	}
	this->invulnerableTimer = this->params->invulnerableTime;

	return result;
}

// Address: 0x00092E40
// Status: matching
int CPlayer::ResetBoost(int side, float hitSpeed) {
	this->boostTimer = 0;
	this->speedForwards = this->params->speedLimit;
	return 0;
}

// Address: 0x00092E70
// Status: matching
void CPlayer::GrindRammedContact(int side, float hitSpeed) {
	(this->*g_grindRammedHandlers[side])();
	this->invulnerableTimer = this->params->invulnerableTime;
}

// Address: 0x00092E90
// Status: matching
int CPlayer::GunContact(int side, float hitSpeed) {
	this->cameraMode = CAMMODE_DEFAULT;
	return (this->*g_gunContactHandlers[side])();
}

// Address: 0x00092EB0
// Status: matching
int CPlayer::AirGunContact(int side, float hitSpeed) {
	this->cameraMode = CAMMODE_DEFAULT;
	return (this->*g_airGunContactHandlers[side])();
}

// Address: 0x00092ED0
// Status: matching
void CPlayer::EnterDrop() {
	if (this->dead != 0 && this->willPlayVictoryDance == 0) {
		die(ePLAYERANIMATION_DIE);
		return;
	}
	this->movementState = MOVESTATE_DROP;
	this->cameraMode = CAMMODE_DEFAULT;
	this->dropFrames = this->stats->dropTime * 60.0f;
	this->speedForwards = this->speedForwards * 0.5f;
	this->deceleration = -(this->speedForwards / this->params->decelDivisor);
	this->dropFade = 1.0f;
	this->invulnerableTimer = this->params->invulnerableTime;
	this->requestedAnimation = ePLAYERANIMATION_DROP;
}

// Address: 0x00092F60
// Status: matching
int CPlayer::ResetBoostToFlatSkate(int side, float hitSpeed) {
	this->boostTimer = 0;
	this->speedForwards = this->stats->move[this->invincible].flatSkateSpeed;
	return 0;
}

// Address: 0x00092F90
// Status: matching
void CPlayer::GroundRammedContact(int side, float hitSpeed) {
	this->cameraMode = CAMMODE_DEFAULT;
	(this->*g_groundRammedHandlers[side])();
	this->invulnerableTimer = this->params->invulnerableTime;
}

// Address: 0x00092FC0
// Status: matching
void CPlayer::AirRammedContact(int side, float hitSpeed) {
	this->cameraMode = CAMMODE_DEFAULT;
	(this->*g_airRammedHandlers[side])();
	this->invulnerableTimer = this->params->invulnerableTime;
}

// Address: 0x0020DADC
UINT g_contactTypeOrder[8] = {
	eCOLLIDERTYPE_EXPLOSION,
	eCOLLIDERTYPE_BARRICADE,
	eCOLLIDERTYPE_FIRE,
	eCOLLIDERTYPE_TRAIN,
	eCOLLIDERTYPE_SLAM,
	eCOLLIDERTYPE_SHOT,
	eCOLLIDERTYPE_PLAYER,
	eCOLLIDERTYPE_ENEMY
};

extern int g_vsItems[8];
// Address: 0x0020DAFC
int g_vsItems[8] = { 1, 2, 3, 4, 6, 7, 8, 9 };


// Address: 0x0020DB1C
PlayerAngleMethod g_lightHitMoveResultMethods[4] = {
	&CPlayer::DispatchLightHitInAir,
	&CPlayer::DispatchLightHitOnGround,
	&CPlayer::DispatchLightHitOnRail,
	&CPlayer::DispatchLightHitOnWall
};

// Address: 0x0020DB2C
PlayerMethod g_lightHitInAirHandlers[8] = {
	&CPlayer::EnterHeavyHit,
	&CPlayer::EnterHeavyHit,
	&CPlayer::EnterHeavyHit,
	&CPlayer::EnterHeavyHit,
	&CPlayer::EnterHeavyHit,
	&CPlayer::EnterHeavyHit,
	&CPlayer::EnterHeavyHit,
	&CPlayer::EnterHeavyHit
};

// Address: 0x0020DB4C
PlayerMethod g_lightHitOnGroundHandlers[8] = {
	&CPlayer::GroundCoast,
	&CPlayer::GroundStop,
	&CPlayer::GroundStop,
	&CPlayer::GroundStop,
	&CPlayer::GroundStop,
	&CPlayer::GroundStop,
	&CPlayer::GroundStop,
	&CPlayer::GroundStop
};

// Address: 0x0020DB6C
PlayerMethod g_lightHitOnRailHandlers[8] = {
	&CPlayer::EnterHeavyHit,
	&CPlayer::EnterHeavyHit,
	&CPlayer::EnterHeavyHit,
	&CPlayer::EnterHeavyHit,
	&CPlayer::EnterHeavyHit,
	&CPlayer::EnterHeavyHit,
	&CPlayer::EnterHeavyHit,
	&CPlayer::EnterHeavyHit
};

// Address: 0x0020DB8C
PlayerMethod g_lightHitOnWallHandlers[8] = {
	&CPlayer::GroundCoast,
	&CPlayer::GroundCoast,
	&CPlayer::GroundCoast,
	&CPlayer::GroundCoast,
	&CPlayer::GroundCoast,
	&CPlayer::GroundCoast,
	&CPlayer::GroundCoast,
	&CPlayer::GroundCoast
};

// Address: 0x0020DBAC
PlayerAngleMethod g_heavyHitMoveResultMethods[4] = {
	&CPlayer::DispatchHeavyHitInAir,
	&CPlayer::DispatchHeavyHitOnGround,
	&CPlayer::DispatchHeavyHitOnRail,
	&CPlayer::DispatchHeavyHitOnWall
};

// Address: 0x0020DBBC
PlayerMethod g_heavyHitInAirHandlers[8] = {
	&CPlayer::ApplyFallStep,
	&CPlayer::ApplyFallStep,
	&CPlayer::ApplyFallStep,
	&CPlayer::ApplyFallStep,
	&CPlayer::ApplyFallStep,
	&CPlayer::ApplyFallStep,
	&CPlayer::ApplyFallStep,
	&CPlayer::ApplyFallStep
};

// Address: 0x0020DBDC
PlayerMethod g_heavyHitOnGroundHandlers[8] = {
	&CPlayer::EnterLightHit,
	&CPlayer::EnterLightHit,
	&CPlayer::EnterLightHit,
	&CPlayer::EnterLightHit,
	&CPlayer::EnterLightHit,
	&CPlayer::EnterLightHit,
	&CPlayer::EnterLightHit,
	&CPlayer::EnterLightHit
};

// Address: 0x0020DBFC
PlayerMethod g_heavyHitOnRailHandlers[8] = {
	&CPlayer::ApplyFallStep,
	&CPlayer::ApplyFallStep,
	&CPlayer::ApplyFallStep,
	&CPlayer::ApplyFallStep,
	&CPlayer::ApplyFallStep,
	&CPlayer::ApplyFallStep,
	&CPlayer::ApplyFallStep,
	&CPlayer::ApplyFallStep
};

// Address: 0x0020DC1C
PlayerMethod g_heavyHitOnWallHandlers[8] = {
	&CPlayer::ApplyFallStep,
	&CPlayer::ApplyFallStep,
	&CPlayer::ApplyFallStep,
	&CPlayer::ApplyFallStep,
	&CPlayer::ApplyFallStep,
	&CPlayer::ApplyFallStep,
	&CPlayer::ApplyFallStep,
	&CPlayer::ApplyFallStep
};

// Address: 0x0020DC3C
PlayerIntMethod g_groundPlayerFastHardHandlers[12] = { &CPlayer::ReverseRamHitFront, &CPlayer::ReverseRamFlinchLeft, &CPlayer::ReverseRamFlinchRight, &CPlayer::methodReturn0, &CPlayer::methodReturn0, &CPlayer::methodReturn0, &CPlayer::GroundRamPush, &CPlayer::RamPushFlinchLeft, &CPlayer::RamPushFlinchRight, &CPlayer::methodReturn0, &CPlayer::methodReturn0, &CPlayer::methodReturn0 };

// Address: 0x0020DC6C
PlayerIntMethod g_groundPlayerFastMidHandlers[12] = { &CPlayer::ShoutBump, &CPlayer::ShoutBump, &CPlayer::ShoutBump, &CPlayer::methodReturn0, &CPlayer::methodReturn0, &CPlayer::methodReturn0, &CPlayer::methodReturn0, &CPlayer::methodReturn0, &CPlayer::methodReturn0, &CPlayer::methodReturn0, &CPlayer::methodReturn0, &CPlayer::methodReturn0 };

// Address: 0x0020DC9C
PlayerIntMethod g_groundPlayerFastSoftHandlers[12] = { &CPlayer::ShoutBump, &CPlayer::ShoutBump, &CPlayer::ShoutBump, &CPlayer::ShoutBump, &CPlayer::ShoutBump, &CPlayer::ShoutBump, &CPlayer::methodReturn0, &CPlayer::methodReturn0, &CPlayer::methodReturn0, &CPlayer::methodReturn0, &CPlayer::methodReturn0, &CPlayer::methodReturn0 };

// Address: 0x0020DCCC
PlayerIntMethod g_groundPlayerMidHardHandlers[12] = { &CPlayer::PassBallKnockBackward, &CPlayer::PassBallKnockBackward, &CPlayer::PassBallKnockBackward, &CPlayer::SlowRamHitFront, &CPlayer::SlowRamFlinchLeft, &CPlayer::SlowRamFlinchRight, &CPlayer::GroundRamPush, &CPlayer::RamPushFlinchLeft, &CPlayer::RamPushFlinchRight, &CPlayer::methodReturn0, &CPlayer::methodReturn0, &CPlayer::methodReturn0 };

// Address: 0x0020DCFC
PlayerIntMethod g_groundPlayerMidMidHandlers[12] = { &CPlayer::ReverseRamHitFront, &CPlayer::ReverseRamFlinchLeft, &CPlayer::ReverseRamFlinchRight, &CPlayer::ReverseLightContact, &CPlayer::FlinchLeft, &CPlayer::FlinchRight, &CPlayer::GroundRamPush, &CPlayer::RamPushFlinchLeft, &CPlayer::RamPushFlinchRight, &CPlayer::methodReturn0, &CPlayer::methodReturn0, &CPlayer::methodReturn0 };

// Address: 0x0020DD2C
PlayerIntMethod g_groundPlayerMidSoftHandlers[12] = { &CPlayer::ReverseRamHitFront, &CPlayer::ReverseRamFlinchLeft, &CPlayer::ReverseRamFlinchRight, &CPlayer::ReverseLightContact, &CPlayer::FlinchLeft, &CPlayer::FlinchRight, &CPlayer::methodReturn0, &CPlayer::methodReturn0, &CPlayer::methodReturn0, &CPlayer::methodReturn0, &CPlayer::methodReturn0, &CPlayer::methodReturn0 };

// Address: 0x0020DD5C
PlayerIntMethod g_groundPlayerSlowHardHandlers[12] = { &CPlayer::PassBallKnockBackward, &CPlayer::PassBallKnockBackward, &CPlayer::PassBallKnockBackward, &CPlayer::SlowRamHitFront, &CPlayer::SlowRamFlinchLeft, &CPlayer::SlowRamFlinchRight, &CPlayer::PassBallKnockForward, &CPlayer::PassBallKnockForward, &CPlayer::PassBallKnockForward, &CPlayer::methodReturn0, &CPlayer::methodReturn0, &CPlayer::methodReturn0 };

// Address: 0x0020DD8C
PlayerIntMethod g_groundPlayerSlowMidHandlers[12] = { &CPlayer::PassBallReverseHit, &CPlayer::SlowRamFlinchLeft, &CPlayer::SlowRamFlinchRight, &CPlayer::SlowRamHitFront, &CPlayer::SlowRamFlinchLeft, &CPlayer::SlowRamFlinchRight, &CPlayer::GroundRamPush, &CPlayer::RamPushFlinchLeft, &CPlayer::RamPushFlinchRight, &CPlayer::methodReturn0, &CPlayer::methodReturn0, &CPlayer::methodReturn0 };

// Address: 0x0020DDBC
PlayerIntMethod g_groundPlayerSlowSoftHandlers[12] = { &CPlayer::PassBallReverseLight, &CPlayer::SlowRamFlinchLeft, &CPlayer::SlowRamFlinchRight, &CPlayer::ReverseLightContact, &CPlayer::FlinchLeft, &CPlayer::FlinchRight, &CPlayer::GroundRamPush, &CPlayer::RamPushFlinchLeft, &CPlayer::RamPushFlinchRight, &CPlayer::methodReturn0, &CPlayer::methodReturn0, &CPlayer::methodReturn0 };

// Address: 0x0020DDEC
PlayerIntMethod g_airPlayerFastHardHandlers[12] = { &CPlayer::DropBallReverseHalfHeavy, &CPlayer::DropBallFlinchLeft, &CPlayer::DropBallFlinchRight, &CPlayer::DealRamDamage, &CPlayer::DealRamDamage, &CPlayer::DealRamDamage, &CPlayer::AirRamPush, &CPlayer::RamPushFlinchLeft, &CPlayer::RamPushFlinchRight, &CPlayer::methodReturn0, &CPlayer::methodReturn0, &CPlayer::methodReturn0 };

// Address: 0x0020DE1C
PlayerIntMethod g_airPlayerFastMidHandlers[12] = { &CPlayer::BumpRam, &CPlayer::BumpRam, &CPlayer::BumpRam, &CPlayer::DealRamDamage, &CPlayer::DealRamDamage, &CPlayer::DealRamDamage, &CPlayer::methodReturn0, &CPlayer::methodReturn0, &CPlayer::methodReturn0, &CPlayer::methodReturn0, &CPlayer::methodReturn0, &CPlayer::methodReturn0 };

// Address: 0x0020DE4C
PlayerIntMethod g_airPlayerFastSoftHandlers[12] = { &CPlayer::BumpRam, &CPlayer::BumpRam, &CPlayer::BumpRam, &CPlayer::BumpRam, &CPlayer::BumpRam, &CPlayer::BumpRam, &CPlayer::methodReturn0, &CPlayer::methodReturn0, &CPlayer::methodReturn0, &CPlayer::methodReturn0, &CPlayer::methodReturn0, &CPlayer::methodReturn0 };

// Address: 0x0020DE7C
PlayerIntMethod g_airPlayerMidHardHandlers[12] = { &CPlayer::PassBallKnockBackwardInAir, &CPlayer::PassBallKnockBackwardInAir, &CPlayer::PassBallKnockBackwardInAir, &CPlayer::SlowRamHitFront, &CPlayer::SlowRamFlinchLeft, &CPlayer::SlowRamFlinchRight, &CPlayer::AirRamPush, &CPlayer::RamPushFlinchLeft, &CPlayer::RamPushFlinchRight, &CPlayer::methodReturn0, &CPlayer::methodReturn0, &CPlayer::methodReturn0 };

// Address: 0x0020DEAC
PlayerIntMethod g_airPlayerMidMidHandlers[12] = { &CPlayer::DropBallReverseHalfHeavy, &CPlayer::DropBallFlinchLeft, &CPlayer::DropBallFlinchRight, &CPlayer::RamReverseHeavy, &CPlayer::RamFlinchLeft, &CPlayer::RamFlinchRight, &CPlayer::AirRamPush, &CPlayer::RamPushFlinchLeft, &CPlayer::RamPushFlinchRight, &CPlayer::methodReturn0, &CPlayer::methodReturn0, &CPlayer::methodReturn0 };

// Address: 0x0020DEDC
PlayerIntMethod g_airPlayerMidSoftHandlers[12] = { &CPlayer::DropBallReverseHalfHeavy, &CPlayer::DropBallFlinchLeft, &CPlayer::DropBallFlinchRight, &CPlayer::RamReverseHeavy, &CPlayer::RamFlinchLeft, &CPlayer::RamFlinchRight, &CPlayer::methodReturn0, &CPlayer::methodReturn0, &CPlayer::methodReturn0, &CPlayer::methodReturn0, &CPlayer::methodReturn0, &CPlayer::methodReturn0 };

// Address: 0x0020DF0C
PlayerIntMethod g_airPlayerSlowHardHandlers[12] = { &CPlayer::PassBallKnockBackwardInAir, &CPlayer::PassBallKnockBackwardInAir, &CPlayer::PassBallKnockBackwardInAir, &CPlayer::SlowRamHitFront, &CPlayer::SlowRamFlinchLeft, &CPlayer::SlowRamFlinchRight, &CPlayer::PassBallKnockForwardInAir, &CPlayer::PassBallKnockForwardInAir, &CPlayer::PassBallKnockForwardInAir, &CPlayer::methodReturn0, &CPlayer::methodReturn0, &CPlayer::methodReturn0 };

// Address: 0x0020DF3C
PlayerIntMethod g_airPlayerSlowMidHandlers[12] = { &CPlayer::PassBallReverseHeavy, &CPlayer::SlowRamFlinchLeft, &CPlayer::SlowRamFlinchRight, &CPlayer::SlowRamHitFront, &CPlayer::SlowRamFlinchLeft, &CPlayer::SlowRamFlinchRight, &CPlayer::AirRamPush, &CPlayer::RamPushFlinchLeft, &CPlayer::RamPushFlinchRight, &CPlayer::methodReturn0, &CPlayer::methodReturn0, &CPlayer::methodReturn0 };

// Address: 0x0020DF6C
PlayerIntMethod g_airPlayerSlowSoftHandlers[12] = { &CPlayer::PassBallReverseHeavy, &CPlayer::SlowRamFlinchLeft, &CPlayer::SlowRamFlinchRight, &CPlayer::RamReverseHeavy, &CPlayer::RamFlinchLeft, &CPlayer::RamFlinchRight, &CPlayer::AirRamPush, &CPlayer::RamPushFlinchLeft, &CPlayer::RamPushFlinchRight, &CPlayer::methodReturn0, &CPlayer::methodReturn0, &CPlayer::methodReturn0 };

// Address: 0x0020DF9C
PlayerIntMethod g_grindPlayerFastHardHandlers[12] = { &CPlayer::ReverseDropBall, &CPlayer::ReverseDropBall, &CPlayer::ReverseDropBall, &CPlayer::LoseSpeedDamage, &CPlayer::LoseSpeedDamage, &CPlayer::LoseSpeedDamage, &CPlayer::GrindRamPush, &CPlayer::GrindRamPush, &CPlayer::GrindRamPush, &CPlayer::methodReturn0, &CPlayer::methodReturn0, &CPlayer::methodReturn0 };

// Address: 0x0020DFCC
PlayerIntMethod g_grindPlayerFastSoftHandlers[12] = { &CPlayer::LoseSpeedDamage, &CPlayer::LoseSpeedDamage, &CPlayer::LoseSpeedDamage, &CPlayer::LoseSpeedDamage, &CPlayer::LoseSpeedDamage, &CPlayer::LoseSpeedDamage, &CPlayer::methodReturn0, &CPlayer::methodReturn0, &CPlayer::methodReturn0, &CPlayer::methodReturn0, &CPlayer::methodReturn0, &CPlayer::methodReturn0 };

// Address: 0x0020DFFC
PlayerIntMethod g_grindPlayerNotFastHardHandlers[12] = { &CPlayer::PassBallKnockBackwardInAir, &CPlayer::PassBallKnockBackwardInAir, &CPlayer::PassBallKnockBackwardInAir, &CPlayer::methodReturn0, &CPlayer::methodReturn0, &CPlayer::methodReturn0, &CPlayer::PassBallKnockForwardInAir, &CPlayer::PassBallKnockForwardInAir, &CPlayer::PassBallKnockForwardInAir, &CPlayer::methodReturn0, &CPlayer::methodReturn0, &CPlayer::methodReturn0 };

// Address: 0x0020E02C
PlayerIntMethod g_grindPlayerNotFastSoftHandlers[12] = { &CPlayer::ReverseDropBall, &CPlayer::ReverseDropBall, &CPlayer::ReverseDropBall, &CPlayer::LoseSpeedDamage, &CPlayer::LoseSpeedDamage, &CPlayer::LoseSpeedDamage, &CPlayer::GrindRamPush, &CPlayer::GrindRamPush, &CPlayer::GrindRamPush, &CPlayer::methodReturn0, &CPlayer::methodReturn0, &CPlayer::methodReturn0 };

// Address: 0x0020E05C
PlayerIntMethod g_grindRammedHandlers[12] = { &CPlayer::GrindTiredKnockBackward, &CPlayer::GrindTiredKnockBackward, &CPlayer::GrindTiredKnockBackward, &CPlayer::GrindTiredRamPush, &CPlayer::GrindTiredRamPush, &CPlayer::GrindTiredRamPush, &CPlayer::GrindTiredRamPush, &CPlayer::GrindTiredRamPush, &CPlayer::GrindTiredRamPush, &CPlayer::GrindTiredRamPush, &CPlayer::GrindTiredRamPush, &CPlayer::GrindTiredRamPush };

// Address: 0x0020E08C
PlayerIntMethod g_slamContactHandlers[12] = { &CPlayer::KnockBackward, &CPlayer::KnockBackward, &CPlayer::KnockBackward, &CPlayer::ReverseFromFrontHit, &CPlayer::ReverseFromSideHit, &CPlayer::ReverseFromSideHit, &CPlayer::KnockForward, &CPlayer::KnockForward, &CPlayer::KnockForward, &CPlayer::BrakeFromRearHit, &CPlayer::BrakeFromRearSideHit, &CPlayer::BrakeFromRearSideHit };

// Address: 0x0020E0BC
PlayerIntMethod g_airMiscHandlers[12] = { &CPlayer::KnockBackwardInAir, &CPlayer::KnockBackwardInAir, &CPlayer::KnockBackwardInAir, &CPlayer::FallFromFrontHit, &CPlayer::FallFromFrontHit, &CPlayer::FallFromFrontHit, &CPlayer::KnockForwardInAir, &CPlayer::KnockForwardInAir, &CPlayer::KnockForwardInAir, &CPlayer::FallFromRearHit, &CPlayer::FallFromRearHit, &CPlayer::FallFromRearHit };

// Address: 0x0020E0EC
PlayerIntMethod g_gunContactHandlers[12] = { &CPlayer::GunHitRandomSide, &CPlayer::GunHitLeft, &CPlayer::GunHitRight, &CPlayer::GunHitRandomSide, &CPlayer::GunHitLeft, &CPlayer::GunHitRight, &CPlayer::GunHitRandomSide, &CPlayer::GunHitLeft, &CPlayer::GunHitRight, &CPlayer::GunHitRandomSide, &CPlayer::GunHitLeft, &CPlayer::GunHitRight };

// Address: 0x0020E11C
PlayerIntMethod g_airGunContactHandlers[12] = { &CPlayer::AirGunHitRandomSide, &CPlayer::AirGunHitLeft, &CPlayer::AirGunHitRight, &CPlayer::AirGunHitRandomSide, &CPlayer::AirGunHitLeft, &CPlayer::AirGunHitRight, &CPlayer::AirGunHitRandomSide, &CPlayer::AirGunHitLeft, &CPlayer::AirGunHitRight, &CPlayer::AirGunHitRandomSide, &CPlayer::AirGunHitLeft, &CPlayer::AirGunHitRight };

// Address: 0x0020E14C
PlayerIntMethod g_explosionContactHandlers[12] = { &CPlayer::KnockBackward, &CPlayer::KnockBackward, &CPlayer::KnockBackward, &CPlayer::KnockBackward, &CPlayer::KnockBackward, &CPlayer::KnockBackward, &CPlayer::KnockForward, &CPlayer::KnockForward, &CPlayer::KnockForward, &CPlayer::KnockForward, &CPlayer::KnockForward, &CPlayer::KnockForward };

// Address: 0x0020E17C
PlayerIntMethod g_airExplosionHandlers[12] = { &CPlayer::KnockBackwardInAir, &CPlayer::KnockBackwardInAir, &CPlayer::KnockBackwardInAir, &CPlayer::KnockBackwardInAir, &CPlayer::KnockBackwardInAir, &CPlayer::KnockBackwardInAir, &CPlayer::KnockForwardInAir, &CPlayer::KnockForwardInAir, &CPlayer::KnockForwardInAir, &CPlayer::KnockForwardInAir, &CPlayer::KnockForwardInAir, &CPlayer::KnockForwardInAir };

// Address: 0x0020E1AC
PlayerIntMethod g_unusedGroundEnemyMidHandlers[12] = { &CPlayer::ReverseHitDamagedDrop, &CPlayer::HalfSpeedHitSide, &CPlayer::HalfSpeedHitSide, &CPlayer::ReverseLightDrop, &CPlayer::HalfSpeedHitSide, &CPlayer::HalfSpeedHitSide, &CPlayer::HalfSpeedHitRear, &CPlayer::HalfSpeedHitSide, &CPlayer::HalfSpeedHitSide, &CPlayer::HalfSpeedHitRear, &CPlayer::methodReturn0, &CPlayer::methodReturn0 };

// Address: 0x0020E1DC
PlayerIntMethod g_unusedGroundEnemySoftHandlers[12] = { &CPlayer::ReverseLightDrop, &CPlayer::HalfSpeedHitSide, &CPlayer::HalfSpeedHitSide, &CPlayer::methodReturn0, &CPlayer::methodReturn0, &CPlayer::methodReturn0, &CPlayer::methodReturn0, &CPlayer::methodReturn0, &CPlayer::methodReturn0, &CPlayer::methodReturn0, &CPlayer::methodReturn0, &CPlayer::methodReturn0 };

// Address: 0x0020E20C
PlayerIntMethod g_groundEnemyMidHandlers[12] = { &CPlayer::ReverseHitDamagedDrop, &CPlayer::HalfSpeedHitSide, &CPlayer::HalfSpeedHitSide, &CPlayer::ReverseLightDrop, &CPlayer::HalfSpeedHitSide, &CPlayer::HalfSpeedHitSide, &CPlayer::HalfSpeedHitRear, &CPlayer::HalfSpeedHitSide, &CPlayer::HalfSpeedHitSide, &CPlayer::HalfSpeedHitRear, &CPlayer::methodReturn0, &CPlayer::methodReturn0 };

// Address: 0x0020E23C
PlayerIntMethod g_groundEnemySoftHandlers[12] = { &CPlayer::ReverseLightDrop, &CPlayer::HalfSpeedHitSide, &CPlayer::HalfSpeedHitSide, &CPlayer::ReverseLightDrop, &CPlayer::HalfSpeedHitSide, &CPlayer::HalfSpeedHitSide, &CPlayer::methodReturn0, &CPlayer::methodReturn0, &CPlayer::methodReturn0, &CPlayer::methodReturn0, &CPlayer::methodReturn0, &CPlayer::methodReturn0 };

// Address: 0x0020E26C
PlayerIntMethod g_unusedAirEnemyMidHandlers[12] = { &CPlayer::StopHitAir, &CPlayer::AirHitLeft, &CPlayer::AirHitRight, &CPlayer::StopHitAir, &CPlayer::AirHitLeft, &CPlayer::AirHitRight, &CPlayer::methodReturn0, &CPlayer::AirHitLeft, &CPlayer::AirHitRight, &CPlayer::methodReturn0, &CPlayer::methodReturn0, &CPlayer::methodReturn0 };

// Address: 0x0020E29C
PlayerIntMethod g_unusedAirEnemySoftHandlers[12] = { &CPlayer::StopHitAir, &CPlayer::AirHitLeft, &CPlayer::AirHitRight, &CPlayer::methodReturn0, &CPlayer::methodReturn0, &CPlayer::methodReturn0, &CPlayer::methodReturn0, &CPlayer::methodReturn0, &CPlayer::methodReturn0, &CPlayer::methodReturn0, &CPlayer::methodReturn0, &CPlayer::methodReturn0 };

// Address: 0x0020E2CC
PlayerIntMethod g_airEnemyMidHandlers[12] = { &CPlayer::StopHitAir, &CPlayer::AirHitLeft, &CPlayer::AirHitRight, &CPlayer::StopHitAir, &CPlayer::AirHitLeft, &CPlayer::AirHitRight, &CPlayer::methodReturn0, &CPlayer::AirHitLeft, &CPlayer::AirHitRight, &CPlayer::methodReturn0, &CPlayer::methodReturn0, &CPlayer::methodReturn0 };

// Address: 0x0020E2FC
PlayerIntMethod g_airEnemySoftHandlers[12] = { &CPlayer::StopHitAir, &CPlayer::AirHitLeft, &CPlayer::AirHitRight, &CPlayer::StopHitAir, &CPlayer::AirHitLeft, &CPlayer::AirHitRight, &CPlayer::methodReturn0, &CPlayer::methodReturn0, &CPlayer::methodReturn0, &CPlayer::methodReturn0, &CPlayer::methodReturn0, &CPlayer::methodReturn0 };

// Address: 0x0020E32C
PlayerIntMethod g_barricadeContactHandlers[12] = { &CPlayer::KnockBackward, &CPlayer::KnockBackward, &CPlayer::KnockBackward, &CPlayer::KnockBackward, &CPlayer::KnockBackward, &CPlayer::KnockBackward, &CPlayer::KnockForward, &CPlayer::KnockForward, &CPlayer::KnockForward, &CPlayer::KnockForward, &CPlayer::KnockForward, &CPlayer::KnockForward };

// Address: 0x0020E35C
PlayerIntMethod g_airBarricadeHandlers[12] = { &CPlayer::KnockBackwardInAir, &CPlayer::KnockBackwardInAir, &CPlayer::KnockBackwardInAir, &CPlayer::KnockBackwardInAir, &CPlayer::KnockBackwardInAir, &CPlayer::KnockBackwardInAir, &CPlayer::KnockForwardInAir, &CPlayer::KnockForwardInAir, &CPlayer::KnockForwardInAir, &CPlayer::KnockForwardInAir, &CPlayer::KnockForwardInAir, &CPlayer::KnockForwardInAir };

// Address: 0x0020E38C
PlayerIntMethod g_groundRammedHandlers[12] = { &CPlayer::TurnTiredKnockBackward, &CPlayer::TurnTiredKnockBackward, &CPlayer::TurnTiredKnockBackward, &CPlayer::GroundTiredRamPush, &CPlayer::GroundTiredRamPush, &CPlayer::GroundTiredRamPush, &CPlayer::GroundTiredRamPush, &CPlayer::GroundTiredRamPush, &CPlayer::GroundTiredRamPush, &CPlayer::GroundTiredRamPush, &CPlayer::GroundTiredRamPush, &CPlayer::GroundTiredRamPush };

// Address: 0x0020E3BC
PlayerIntMethod g_airRammedHandlers[12] = { &CPlayer::TurnTiredKnockBackwardInAir, &CPlayer::TurnTiredKnockBackwardInAir, &CPlayer::TurnTiredKnockBackwardInAir, &CPlayer::AirTiredRamPush, &CPlayer::AirTiredRamPush, &CPlayer::AirTiredRamPush, &CPlayer::AirTiredRamPush, &CPlayer::AirTiredRamPush, &CPlayer::AirTiredRamPush, &CPlayer::AirTiredRamPush, &CPlayer::AirTiredRamPush, &CPlayer::AirTiredRamPush };

// Address: 0x0020E3EC
PlayerContactMethod g_unusedSkateContactMethods[12] = { 0, (PlayerContactMethod)&CPlayer::GroundPlayerContact, &CPlayer::GroundEnemyContact, &CPlayer::GroundEnemyContact, &CPlayer::SlamContact, &CPlayer::BarricadeContact, &CPlayer::ExplosionContact, &CPlayer::FireContact, &CPlayer::GunContact, &CPlayer::ResetBoostToFlatSkate, (PlayerContactMethod)&CPlayer::GroundRammedContact, &CPlayer::SlamContact };

// Address: 0x00257BF8
// Layout: stand-in (12 bytes of the original's .bss that no code reads, ahead of the contact tables; they are
// not CEndingPictures's, but whose of the objects linked from there to here they are is not known)
DWORD g_unusedLandWords[3] = { 0 };

// Address: 0x00257C04
PlayerContactMethod g_lightHitContactMethods[12] = { 0 };

// Address: 0x00257C34
PlayerContactMethod g_heavyHitContactMethods[12] = { 0 };
