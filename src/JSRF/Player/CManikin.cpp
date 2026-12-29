/* JSRF Decompilation: JSRF/Player/CManikin.cpp
CManikin (vtable 0x001CED80), the component of a manikin: a state machine (g_manikinStateList) with a model
and its animations (g_manikinAnimationStates), three probes of the stage, a sphere collider and a tag. Players
push it aside or knock it over.
*/

#include "CManikin.hpp"
#include "../Files/Files.hpp"
#include "../Core/KeyframeAnimation.hpp"

// The mark of the manikin's tag
// Address: 0x00218BD0
static TagMarkSource g_manikinTagMark = {
	{ {
		{ -30.0f, -40.0f, -30.0f },
		{ 30.0f, -40.0f, -30.0f },
		{ 30.0f, -40.0f, 30.0f },
		{ -30.0f, -40.0f, 30.0f },
		{ 30.0f, -40.0f, -30.0f },
		{ -30.0f, 40.0f, -30.0f }
	}, {
		{ -1.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, -1.0f },
		{ 1.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 1.0f },
		{ 0.0f, -1.0f, 0.0f },
		{ 0.0f, 1.0f, 0.0f }
	} },
	{ 0.0f, 24.067516f, 0.0f },
	{ 0.0f, 14.110692f, 0.0f }
};

// Address: 0x00218C78
static TagData g_manikinTag = {
	{ {
		{ -30.0f, -40.0f, -30.0f },
		{ 30.0f, -40.0f, -30.0f },
		{ 30.0f, -40.0f, 30.0f },
		{ -30.0f, -40.0f, 30.0f },
		{ 30.0f, -40.0f, -30.0f },
		{ -30.0f, 40.0f, -30.0f }
	}, {
		{ -1.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, -1.0f },
		{ 1.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 1.0f },
		{ 0.0f, -1.0f, 0.0f },
		{ 0.0f, 1.0f, 0.0f }
	} },
	{ 0.0f, 24.067516f, 0.0f },
	&g_manikinTagMark, 1,
	(eTAGTYPE)0, 0, NULL, NULL, NULL
};

// The parts of the collider: two spheres of radius 4 within one of 9
// Address: 0x00218D30
static ColliderSpherePart g_manikinSphereParts[2] = {
	{ { { 0.0f, 14.0f, 0.0f }, 4.0f }, { 0.0f, 0.0f, 0.0f }, eCOLLIDERTYPE_MANIKIN, eENEMY_MANIKIN },
	{ { { 0.0f, 4.0f, 0.0f }, 4.0f }, { 0.0f, 0.0f, 0.0f }, eCOLLIDERTYPE_MANIKIN, eENEMY_MANIKIN }
};
// Address: 0x00218D78
static ColliderSphere g_manikinSphere = { g_manikinSphereParts, 2, { { 0.0f, 9.0f, 0.0f }, 9.0f } };

// Address: 0x000E5450
// Status: matching
// Draws the model where the manikin is, steps its animation and puts the tag where the player can see it.
void CManikin::Draw(unsigned phase) {
	if (phase == eDRAWPHASE_OPAQUE1) {
		TranslateCoord(&this->owner->position.x);
		RotateY(this->heading + 0x8000);
		this->model->layerAlpha[0] = this->tagFraction;
		this->model->layerV[0] = this->tagOffset;
		this->model->stage1VOffset = this->light;
		this->model->Draw(this->clip, this->frame);
		g_missionGeometry->UpdatePointSprite(this->point);
		if (!(this->owner->flags & eOBJECTFLAG_BEATEN) && (this->owner->flags & FLAG_LIES)) {
			g_missionGeometry->DrawTagMarker(this->tag);
		}
	}
}

// Address: 0x000E54F0
// Status: matching
// STATE_STAND: turns to the heading of its record and measures the light there.
void CManikin::Place() {
	D3DVECTOR direction;
	this->owner->flags = 0;
	this->position = this->owner->home;
	this->owner->position = this->owner->home;
	this->owner->verticalSpeed = 0.0f;
	this->owner->speed = 0.0f;
	this->counter = 0;
	this->state = STATE_STAND;
	direction.x = 0.0f;
	direction.y = 0.0f;
	direction.z = -1.0f;
	PushIdentityMatrix();
	RotateCoord(&this->owner->angles.x, 0);
	TransformNormal(&direction.x, &direction.x);
	PopMatrix();
	g_missionGeometry->TurnTowards(&this->owner->angles.x, &direction, 0x8000);
	this->owner->angles.z = 0;
	this->owner->angles.x = 0;
	this->heading = this->owner->angles.y;
	this->light = g_lightStack.LightValue(&this->owner->position, -1);
}

// Address: 0x000E55D0
// Status: matching
void CManikin::LieAhead() {
	this->counter++;
	if (this->counter > 0xF0) {
		this->phase = eANIMATIONPHASE_START;
		this->counter = 0;
		this->state = STATE_GET_UP_AHEAD;
		this->animation = ANIMATION_GET_UP_AHEAD;
		this->owner->flags &= ~(FLAG_STILL | FLAG_KNOCKED);
	}
}

// Address: 0x000E5610
// Status: matching
void CManikin::LieBehind() {
	this->counter++;
	if (this->counter > 0xF0) {
		this->phase = eANIMATIONPHASE_START;
		this->counter = 0;
		this->state = STATE_GET_UP_BEHIND;
		this->animation = ANIMATION_GET_UP_BEHIND;
		this->owner->flags &= ~(FLAG_STILL | FLAG_KNOCKED);
	}
}

// Address: 0x000E5650
// Status: matching
void CManikin::LandBehind() {
	if (this->phase == eANIMATIONPHASE_OVER) {
		this->state = STATE_LIE_BEHIND;
		this->counter = 0;
	}
}

// Address: 0x000E5670
// Status: matching
void CManikin::LandAhead() {
	if (this->phase == eANIMATIONPHASE_OVER) {
		this->state = STATE_LIE_AHEAD;
		this->counter = 0;
	}
}

// Address: 0x000E5690
// Status: matching
// Loops the animation at half speed.
void CManikin::PlayStand() {
	if (this->phase == eANIMATIONPHASE_START) {
		this->clip = this->animations[0];
		this->frame = 0.0f;
		this->phase = eANIMATIONPHASE_PLAYS;
		return;
	}
	AdvanceMotionFrame(this->clip, &this->frame, 0.5f, FALSE);
}

// Address: 0x000E56D0
// Status: matching
// Plays the animation once, at half speed.
void CManikin::PlayKnockAheadSlow() {
	if (this->phase == eANIMATIONPHASE_START) {
		this->clip = this->animations[6];
		this->frame = 0.0f;
		this->phase = eANIMATIONPHASE_PLAYS;
		return;
	}
	if (AdvanceMotionFrame(this->clip, &this->frame, 0.5f, TRUE)) {
		this->phase = eANIMATIONPHASE_OVER;
	}
}

// Address: 0x000E5720
// Status: matching
void CManikin::PlayKnockAheadFast() {
	if (this->phase == eANIMATIONPHASE_START) {
		this->clip = this->animations[7];
		this->frame = 0.0f;
		this->phase = eANIMATIONPHASE_PLAYS;
		return;
	}
	if (AdvanceMotionFrame(this->clip, &this->frame, 0.5f, TRUE)) {
		this->phase = eANIMATIONPHASE_OVER;
	}
}

// Address: 0x000E5770
// Status: matching
void CManikin::PlayLandAhead() {
	if (this->phase == eANIMATIONPHASE_START) {
		this->clip = this->animations[8];
		this->frame = 0.0f;
		this->phase = eANIMATIONPHASE_PLAYS;
		return;
	}
	if (AdvanceMotionFrame(this->clip, &this->frame, 0.5f, TRUE)) {
		this->phase = eANIMATIONPHASE_OVER;
	}
}

// Address: 0x000E57C0
// Status: matching
void CManikin::PlayGetUpAhead() {
	if (this->phase == eANIMATIONPHASE_START) {
		this->clip = this->animations[2];
		this->frame = 0.0f;
		this->phase = eANIMATIONPHASE_PLAYS;
		return;
	}
	if (AdvanceMotionFrame(this->clip, &this->frame, 0.5f, TRUE)) {
		this->phase = eANIMATIONPHASE_OVER;
	}
}

// Address: 0x000E5810
// Status: matching
void CManikin::PlayKnockBehindSlow() {
	if (this->phase == eANIMATIONPHASE_START) {
		this->clip = this->animations[3];
		this->frame = 0.0f;
		this->phase = eANIMATIONPHASE_PLAYS;
		return;
	}
	if (AdvanceMotionFrame(this->clip, &this->frame, 0.5f, TRUE)) {
		this->phase = eANIMATIONPHASE_OVER;
	}
}

// Address: 0x000E5860
// Status: matching
void CManikin::PlayKnockBehindFast() {
	if (this->phase == eANIMATIONPHASE_START) {
		this->clip = this->animations[4];
		this->frame = 0.0f;
		this->phase = eANIMATIONPHASE_PLAYS;
		return;
	}
	if (AdvanceMotionFrame(this->clip, &this->frame, 0.5f, TRUE)) {
		this->phase = eANIMATIONPHASE_OVER;
	}
}

// Address: 0x000E58B0
// Status: matching
void CManikin::PlayLandBehind() {
	if (this->phase == eANIMATIONPHASE_START) {
		this->clip = this->animations[5];
		this->frame = 0.0f;
		this->phase = eANIMATIONPHASE_PLAYS;
		return;
	}
	if (AdvanceMotionFrame(this->clip, &this->frame, 0.5f, TRUE)) {
		this->phase = eANIMATIONPHASE_OVER;
	}
}

// Address: 0x000E5900
// Status: matching
void CManikin::PlayGetUpBehind() {
	if (this->phase == eANIMATIONPHASE_START) {
		this->clip = this->animations[1];
		this->frame = 0.0f;
		this->phase = eANIMATIONPHASE_PLAYS;
		return;
	}
	if (AdvanceMotionFrame(this->clip, &this->frame, 0.5f, TRUE)) {
		this->phase = eANIMATIONPHASE_OVER;
	}
}

// Address: 0x000E5950
// Status: matching
void CManikin::PlayKnockSideBehind() {
	if (this->phase == eANIMATIONPHASE_START) {
		this->clip = this->animations[9];
		this->frame = 0.0f;
		this->phase = eANIMATIONPHASE_PLAYS;
		return;
	}
	if (AdvanceMotionFrame(this->clip, &this->frame, 0.5f, TRUE)) {
		this->phase = eANIMATIONPHASE_OVER;
	}
}

// Address: 0x000E59A0
// Status: matching
void CManikin::PlayLandSideBehind() {
	if (this->phase == eANIMATIONPHASE_START) {
		this->clip = this->animations[10];
		this->frame = 0.0f;
		this->phase = eANIMATIONPHASE_PLAYS;
		return;
	}
	if (AdvanceMotionFrame(this->clip, &this->frame, 0.5f, TRUE)) {
		this->phase = eANIMATIONPHASE_OVER;
	}
}

// Address: 0x000E59F0
// Status: matching
void CManikin::PlayKnockSideAhead() {
	if (this->phase == eANIMATIONPHASE_START) {
		this->clip = this->animations[11];
		this->frame = 0.0f;
		this->phase = eANIMATIONPHASE_PLAYS;
		return;
	}
	if (AdvanceMotionFrame(this->clip, &this->frame, 0.5f, TRUE)) {
		this->phase = eANIMATIONPHASE_OVER;
	}
}

// Address: 0x000E5A40
// Status: matching
void CManikin::PlayLandSideAhead() {
	if (this->phase == eANIMATIONPHASE_START) {
		this->clip = this->animations[12];
		this->frame = 0.0f;
		this->phase = eANIMATIONPHASE_PLAYS;
		return;
	}
	if (AdvanceMotionFrame(this->clip, &this->frame, 0.5f, TRUE)) {
		this->phase = eANIMATIONPHASE_OVER;
	}
}

// Address: 0x000E5A90
// Status: matching
// Only the else comes: the caller goes here for speeds above 1.3888888.
void CManikin::StartKnockAhead(ColliderResult * hit) {
	int angles[3];
	if (this->owner->speed < 1.1574074f) {
		this->owner->speed = this->owner->speed * 0.7f;
		this->owner->verticalSpeed = 0.9259259f;
		this->state = STATE_KNOCK_AHEAD_SLOW;
		this->animation = ANIMATION_KNOCK_AHEAD_SLOW;
	} else {
		this->owner->speed = this->owner->speed * 0.8f;
		this->owner->verticalSpeed = 1.3888888f;
		this->state = STATE_KNOCK_AHEAD_FAST;
		this->animation = ANIMATION_KNOCK_AHEAD_FAST;
	}
	this->phase = eANIMATIONPHASE_START;
	g_missionGeometry->TurnTowards(angles, &this->velocity, 0x8000);
	this->angle = angles[1];
}

// Address: 0x000E5B20
// Status: matching
void CManikin::StartKnockBehind(ColliderResult * hit) {
	int angles[3];
	D3DVECTOR inverse;
	if (this->owner->speed < 1.1574074f) {
		this->owner->speed = this->owner->speed * 0.7f;
		this->owner->verticalSpeed = 0.9259259f;
		this->state = STATE_KNOCK_BEHIND_SLOW;
		this->animation = ANIMATION_KNOCK_BEHIND_SLOW;
	} else {
		this->owner->speed = this->owner->speed * 0.8f;
		this->owner->verticalSpeed = 1.3888888f;
		this->state = STATE_KNOCK_BEHIND_FAST;
		this->animation = ANIMATION_KNOCK_BEHIND_FAST;
	}
	this->phase = eANIMATIONPHASE_START;
	vNegate(&inverse, &this->velocity);
	g_missionGeometry->TurnTowards(angles, &inverse, 0x8000);
	this->angle = angles[1];
}

// Address: 0x000E5BC0
// Status: matching
void CManikin::StartKnockSideBehind(ColliderResult * hit) {
	int angles[3];
	D3DVECTOR inverse;
	if (this->owner->speed < 1.1574074f) {
		this->owner->speed = this->owner->speed * 0.7f;
		this->owner->verticalSpeed = 0.9259259f;
	} else {
		this->owner->speed = this->owner->speed * 0.8f;
		this->owner->verticalSpeed = 1.3888888f;
	}
	this->state = STATE_KNOCK_SIDE_BEHIND;
	this->animation = ANIMATION_KNOCK_SIDE_BEHIND;
	this->phase = eANIMATIONPHASE_START;
	vNegate(&inverse, &this->velocity);
	g_missionGeometry->TurnTowards(angles, &inverse, 0x8000);
	this->angle = angles[1];
}

// Address: 0x000E5C50
// Status: matching
void CManikin::StartKnockSideAhead(ColliderResult * hit) {
	int angles[3];
	if (this->owner->speed < 1.1574074f) {
		this->owner->speed = this->owner->speed * 0.7f;
		this->owner->verticalSpeed = 0.9259259f;
	} else {
		this->owner->speed = this->owner->speed * 0.8f;
		this->owner->verticalSpeed = 1.3888888f;
	}
	this->state = STATE_KNOCK_SIDE_AHEAD;
	this->animation = ANIMATION_KNOCK_SIDE_AHEAD;
	this->phase = eANIMATIONPHASE_START;
	g_missionGeometry->TurnTowards(angles, &this->velocity, 0x8000);
	this->angle = angles[1];
}

// Address: 0x000E5CD0
// Status: matching
// Queues the three probes (at the model's nodes 0 and 1 and above the head) and the collider while
// the manikin moves or was hit.
void CManikin::QueueQueries() {
	UINT flags = this->owner->flags;
	if (!(flags & FLAG_STILL) && (this->owner->speed != 0.0f || this->owner->verticalSpeed != 0.0f || this->distance != 0.0f || (flags & eOBJECTFLAG_INAIR))) {
		D3DVECTOR offset;
		offset.x = 0.0f;
		offset.y = 3.5f;
		offset.z = 0.0f;
		PushMatrix();
		this->model->LoadMeshMatrix(0);
		TransformVertex(&this->probes[0].x, &offset.x);
		g_collisionManager.makeAABB(&this->queries[0].bounds, &this->probes[0], 1, 3.5f);
		g_collisionManager.addQuery(&this->queries[0], -1);
		this->model->LoadMeshMatrix(1);
		TransformVertex(&this->probes[1].x, NULL);
		g_collisionManager.makeAABB(&this->queries[1].bounds, &this->probes[1], 1, 3.5f);
		g_collisionManager.addQuery(&this->queries[1], -1);
		offset.y = 5.0f;
		TransformVertex(&this->probes[2].x, &offset.x);
		PopMatrix();
		g_collisionManager.makeAABB(&this->queries[2].bounds, &this->probes[2], 1, 3.5f);
		g_collisionManager.addQuery(&this->queries[2], -1);
	} else {
		memset(&this->queries[0].results, 0, sizeof(CollisionQueryResults));
		memset(&this->queries[1].results, 0, sizeof(CollisionQueryResults));
		memset(&this->queries[2].results, 0, sizeof(CollisionQueryResults));
	}
	if (!(this->owner->flags & FLAG_KNOCKED) && this->owner->playerDistance < 100.0f) {
		g_collisionManager.TransformSphereCollider(this->body.collider, &g_manikinSphere);
		g_collisionManager.addColliderSphereQuery(&this->body);
		return;
	}
	this->body.results = NULL;
}

// Address: 0x000E5EA0
// Status: matching
// Moves the manikin by the mean of the normals of the contacts. Returns whether one of them is ground.
BOOL CManikin::PushOutOfContacts(CollisionQuery * query, D3DVECTOR * position) {
	BOOL result = FALSE;
	SegmentHits contacts;
	D3DVECTOR sum;
	if (g_collisionManager.TraceSphere(&query->results, position, 3.5f, &contacts, eSURFACEMASK_ALL, -1)) {
		UINT i;
		sum.x = 0.0f;
		sum.y = 0.0f;
		sum.z = 0.0f;
		SegmentStageHit * stage = contacts.stage;
		for (i = 0; i < contacts.stageCnt; i++, stage++) {
			vAdd(&sum, &stage->offset);
			if (stage->flags & (eSURFACE_FLOOR | eSURFACE_FLOOR2 | eSURFACE_SLIDE | eSURFACE_ENEMYFLOOR | eSURFACE_THROWSUP)) {
				result = TRUE;
				if (this->owner->flags & FLAG_KNOCKED) {
					this->position.y = stage->point.y;
				}
			}
		}
		SegmentObjectHit * object = contacts.object;
		for (i = 0; i < contacts.objectCnt; i++) {   // a defect: object is never stepped, so the first counts for all
			vAdd(&sum, &object->offset);
			if (object->flags & (eSURFACE_FLOOR | eSURFACE_FLOOR2 | eSURFACE_SLIDE | eSURFACE_ENEMYFLOOR | eSURFACE_THROWSUP)) {
				result = TRUE;
				if (this->owner->flags & FLAG_KNOCKED) {
					this->position.y = object->point.y;
				}
			}
		}
		vProd(&sum, &sum, 1.0f / (float)(contacts.stageCnt + contacts.objectCnt));
		vAdd(&this->position, &sum);
	}
	return result;
}

// Address: 0x000E6820
// Status: matching
// Makes the component of a mission object: it starts where the record puts the
// object, with the angles of the record.
void __cdecl MakeManikin(CMissionObject * object, MissionRecord * record) {
	CManikin * machine = new CManikin(object);
	object->m_ActFlag = (eACTFLAG)(object->m_ActFlag | eACTFLAG_OPAQUE1);
	machine->owner = object;
	object->walker = machine;
	object->firstMember = NULL;
	MissionRecordData * data = record->data;
	object->home = data->position;
	object->position = data->position;
	object->angles = data->targetAngles;
}

// Address: 0x000E5FF0
// Status: matching
CManikin::CManikin(CMissionObject * owner) {
	EnemyFile * file = (EnemyFile *)FileGet(eFILETYPE_ENEMY, eENEMY_MANIKIN, 0, 0);
	this->model = (CLayeredModel *)file->models[0];
	this->animations = file->animations;
	this->clip = this->animations[0];
	this->frame = 0.0f;
	this->distance = 0.0f;
	this->state = STATE_PLACE;
	this->animation = ANIMATION_STAND;
	this->phase = eANIMATIONPHASE_START;
	memset(this->queries, 0, sizeof(this->queries));
	this->queries[0].mask = eSURFACEMASK_ALL & ~(eSURFACE_NOSTANDING | eSURFACE_RAILS);
	this->queries[1].mask = eSURFACEMASK_ALL & ~(eSURFACE_NOSTANDING | eSURFACE_RAILS);
	this->queries[2].mask = eSURFACEMASK_ALL & ~(eSURFACE_NOSTANDING | eSURFACE_RAILS);
	this->body.collider = g_collisionManager.createColliderSphere(&g_manikinSphere);
	this->body.mask1 = 1 << eCOLLIDERTYPE_MANIKIN;
	this->body.mask2 = 1 << eCOLLIDERTYPE_PLAYER;
	this->body.results = NULL;
	this->tag = g_lpTagManager.AddTag(&g_manikinTag, -1, -1, TRUE, 0.1f, eTAGTARGET_ENEMY, owner->m_ActID, -1);
	g_lpTagManager.SetTagActive(this->tag, FALSE);
	this->tagFraction = 0.0f;
	this->tagOffset = 0.0f;
	this->point = g_pointRegistry.AddPoint(ePOINTTYPE_ENEMY, FALSE, -1, -1);
}

// Address: 0x000E68E0
// Status: matching
// CManikin::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x000E6900
// Status: matching
// Moves the manikin out of the stage and finds its tag again.
void CManikin::LateUpdate() {
	D3DVECTOR offset;
	this->ResolveProbes();
	vDiff(&offset, &this->position, &this->owner->position);
	this->distance = vNorm(&offset);
	AddMapObject(this->owner->kind, &this->owner->position);
	if (g_missionGeometry->CheckTagPainted(&this->tag, &this->tagOffset, &this->tagFraction)) {
		this->owner->flags |= eOBJECTFLAG_BEATEN;
	}
}

// Address: 0x000E6980
// Status: matching
void CManikin::Stand() {
	this->position.y += this->owner->verticalSpeed;
	this->ReactToContact();
}

// Address: 0x000E69A0
// Status: matching
void CManikin::GetUp() {
	this->position.y += this->owner->verticalSpeed;
	if (this->phase == eANIMATIONPHASE_OVER) {
		this->animation = ANIMATION_STAND;
		this->phase = eANIMATIONPHASE_START;
		this->state = STATE_STAND;
		this->owner->flags &= ~FLAG_LIES;
	}
	this->ReactToContact();
}

// Address: 0x00218D90
ManikinState g_manikinStateList[16] = {
	&CManikin::Place, &CManikin::Stand, &CManikin::KnockAheadSlow, &CManikin::KnockAheadFast,
	&CManikin::LandAhead, &CManikin::LieAhead, &CManikin::GetUp, &CManikin::KnockBehindSlow,
	&CManikin::KnockBehindFast, &CManikin::LandBehind, &CManikin::LieBehind, &CManikin::GetUp,
	&CManikin::KnockSideBehind, &CManikin::LandBehind, &CManikin::KnockSideAhead, &CManikin::LandAhead
};

// Address: 0x00218DD0
ManikinState g_manikinAnimationStates[13] = {
	&CManikin::PlayStand, &CManikin::PlayKnockAheadSlow, &CManikin::PlayKnockAheadFast, &CManikin::PlayLandAhead,
	&CManikin::PlayGetUpAhead, &CManikin::PlayKnockBehindSlow, &CManikin::PlayKnockBehindFast, &CManikin::PlayLandBehind,
	&CManikin::PlayGetUpBehind, &CManikin::PlayKnockSideBehind, &CManikin::PlayLandSideBehind, &CManikin::PlayKnockSideAhead,
	&CManikin::PlayLandSideAhead
};

// Address: 0x000E6100
// Status: matching
CManikin::~CManikin() {
	if (this->point != -1) {
		g_pointRegistry.RemovePoint(this->point);
	}
	if (this->tag != -1) {
		g_lpTagManager.RemoveTag(this->tag);
	}
	if (this->body.collider != NULL) {
		g_collisionManager.freeCollider(this->body.collider);
	}
}

// Address: 0x000E6180
// Status: matching
// Runs the state, draws the manikin and shows its tag while the player is near.
void CManikin::Update() {
	D3DVECTOR place;
	this->owner->position = this->position;
	this->heading = this->owner->angles.y;
	(this->*g_manikinStateList[this->state])();
	(this->*g_manikinAnimationStates[this->animation])();
	PushIdentityMatrix();
	TranslateCoord(&this->position.x);
	RotateY(this->owner->angles.y + 0x8000);
	this->model->Animate(this->clip, this->frame);
	this->QueueQueries();
	PopMatrix();
	PushMatrix();
	TranslateCoord(&this->owner->position.x);
	RotateY(this->heading + 0x8000);
	this->model->Animate(this->clip, this->frame);
	if ((this->owner->flags & FLAG_LIES) && this->tag != -1) {
		g_lpTagManager.SetTagActive(this->tag, TRUE);
		g_missionGeometry->RefreshTagPosition(this->tag);
	} else {
		g_lpTagManager.SetTagActive(this->tag, FALSE);
	}
	this->model->LoadMeshMatrix(1);
	TransformVertex(&place.x, NULL);
	g_pointRegistry.SetPointPosition(this->point, &place);
	PopMatrix();
}

// Address: 0x000E62B0
// Status: matching
void CManikin::KnockAheadSlow() {
	this->position.x += this->velocity.x * this->owner->speed;
	this->position.y += this->owner->verticalSpeed;
	this->position.z += this->velocity.z * this->owner->speed;
	this->owner->angles.y = g_missionGeometry->MoveAngleTowards(this->owner->angles.y, this->angle, 0x444);
	if (this->phase == eANIMATIONPHASE_OVER) {
		this->counter = 0;
		this->state = STATE_LIE_AHEAD;
		this->owner->speed = 0.0f;
		this->owner->flags |= FLAG_STILL | FLAG_LIES;
	}
}

// Address: 0x000E6320
// Status: matching
void CManikin::KnockAheadFast() {
	this->position.x += this->velocity.x * this->owner->speed;
	this->position.y += this->owner->verticalSpeed;
	this->position.z += this->velocity.z * this->owner->speed;
	this->owner->angles.y = g_missionGeometry->MoveAngleTowards(this->owner->angles.y, this->angle, 0x444);
	if (this->phase == eANIMATIONPHASE_OVER && !(this->owner->flags & eOBJECTFLAG_INAIR)) {
		this->state = STATE_LAND_AHEAD;
		this->animation = ANIMATION_LAND_AHEAD;
		this->phase = eANIMATIONPHASE_START;
		this->owner->speed = 0.0f;
		this->owner->flags |= FLAG_STILL | FLAG_LIES;
	}
}

// Address: 0x000E63A0
// Status: matching
void CManikin::KnockBehindSlow() {
	this->position.x += this->velocity.x * this->owner->speed;
	this->position.y += this->owner->verticalSpeed;
	this->position.z += this->velocity.z * this->owner->speed;
	this->owner->angles.y = g_missionGeometry->MoveAngleTowards(this->owner->angles.y, this->angle, 0x444);
	if (this->phase == eANIMATIONPHASE_OVER) {
		this->counter = 0;
		this->state = STATE_LIE_BEHIND;
		this->owner->speed = 0.0f;
		this->owner->flags |= FLAG_STILL | FLAG_LIES;
	}
}

// Address: 0x000E6410
// Status: matching
void CManikin::KnockBehindFast() {
	this->position.x += this->velocity.x * this->owner->speed;
	this->position.y += this->owner->verticalSpeed;
	this->position.z += this->velocity.z * this->owner->speed;
	this->owner->angles.y = g_missionGeometry->MoveAngleTowards(this->owner->angles.y, this->angle, 0x444);
	if (this->phase == eANIMATIONPHASE_OVER && !(this->owner->flags & eOBJECTFLAG_INAIR)) {
		this->state = STATE_LAND_BEHIND;
		this->animation = ANIMATION_LAND_BEHIND;
		this->phase = eANIMATIONPHASE_START;
		this->owner->speed = 0.0f;
		this->owner->flags |= FLAG_STILL | FLAG_LIES;
	}
}

// Address: 0x000E6490
// Status: matching
void CManikin::KnockSideBehind() {
	this->position.x += this->velocity.x * this->owner->speed;
	this->position.y += this->owner->verticalSpeed;
	this->position.z += this->velocity.z * this->owner->speed;
	this->owner->angles.y = g_missionGeometry->MoveAngleTowards(this->owner->angles.y, this->angle, 0x444);
	if (this->phase == eANIMATIONPHASE_OVER && !(this->owner->flags & eOBJECTFLAG_INAIR)) {
		this->state = STATE_LAND_SIDE_BEHIND;
		this->animation = ANIMATION_LAND_SIDE_BEHIND;
		this->phase = eANIMATIONPHASE_START;
		this->owner->speed = 0.0f;
		this->owner->flags |= FLAG_STILL | FLAG_LIES;
	}
}

// Address: 0x000E6510
// Status: matching
void CManikin::KnockSideAhead() {
	this->position.x += this->velocity.x * this->owner->speed;
	this->position.y += this->owner->verticalSpeed;
	this->position.z += this->velocity.z * this->owner->speed;
	this->owner->angles.y = g_missionGeometry->MoveAngleTowards(this->owner->angles.y, this->angle, 0x444);
	if (this->phase == eANIMATIONPHASE_OVER && !(this->owner->flags & eOBJECTFLAG_INAIR)) {
		this->state = STATE_LAND_SIDE_AHEAD;
		this->animation = ANIMATION_LAND_SIDE_AHEAD;
		this->phase = eANIMATIONPHASE_START;
		this->owner->speed = 0.0f;
		this->owner->flags |= FLAG_STILL | FLAG_LIES;
	}
}

// Address: 0x000E6590
// Status: matching
// Reacts to a player's touch: a slow one pushes the manikin aside, one above 1.3888888 knocks it over, the
// way by the turn between its heading and the push.
void CManikin::ReactToContact() {
	ColliderResult * hit = this->body.results;
	while (hit != NULL) {
		if (hit->otherType == eCOLLIDERTYPE_PLAYER) {
			break;
		}
		hit = hit->next;
	}
	if (hit == NULL) {
		return;
	}
	g_missionGeometry->ReflectContact(&this->velocity, hit, 0.0f, 1.0f);
	BOOL slide = TRUE;
	float speed;
	D3DVECTOR forward;
	D3DVECTOR cross;
	if (this->velocity.x != 0.0f || this->velocity.z != 0.0f) {
		this->velocity.y = 0.0f;
		vNormalized(&this->velocity, &this->velocity);
		speed = g_missionPlayer->playerSpeed;
		if (speed > 1.3888888f) {
			slide = FALSE;
		}
	}
	if (slide) {
		vProd(&this->velocity, &hit->normal, -hit->depth);
		this->position.x += this->velocity.x;
		this->position.z += this->velocity.z;
	} else {
		g_missionGeometry->DirectionFromAngles(&this->owner->angles.x, &forward.x);
		float side = vDot(&this->velocity, &forward);
		this->owner->speed = speed;
		if (side > 0.7f) {
			this->StartKnockAhead(hit);
		} else if (side < -0.7f) {
			this->StartKnockBehind(hit);
		} else {
			vVecProd(&cross, &forward, &this->velocity);
			if (cross.y >= 0.0f) {
				this->StartKnockSideBehind(hit);
			} else {
				this->StartKnockSideAhead(hit);
			}
		}
		if (this->owner->speed > 1.6203704f) {
			this->owner->speed = 1.6203704f;
		}
		g_missionGeometry->NudgeDirection(&g_missionPlayer->moveVector, &this->velocity);
		this->owner->flags |= FLAG_KNOCKED;
		this->owner->flags &= ~FLAG_LIES;
	}
}

// Address: 0x000E6720
// Status: matching
// Moves the manikin out of what the three probes touch, or lets it fall.
void CManikin::ResolveProbes() {
	BOOL hit = FALSE;
	if (this->queries[0].results.stageResultCnt > 0 || this->queries[0].results.objectResultCnt > 0) {
		hit = this->PushOutOfContacts(&this->queries[0], &this->probes[0]);
	}
	if (this->queries[1].results.stageResultCnt > 0 || this->queries[1].results.objectResultCnt > 0) {
		hit |= this->PushOutOfContacts(&this->queries[1], &this->probes[1]);
	}
	if (this->queries[2].results.stageResultCnt > 0 || this->queries[2].results.objectResultCnt > 0) {
		hit |= this->PushOutOfContacts(&this->queries[2], &this->probes[2]);
	}
	if (hit) {
		if (!(this->owner->flags & FLAG_KNOCKED)) {
			this->owner->verticalSpeed = 0.0f;
		}
		this->owner->flags &= ~eOBJECTFLAG_INAIR;
	} else {
		this->owner->verticalSpeed -= 0.05f;
		if (this->owner->verticalSpeed < -1.3888888f) {
			this->owner->verticalSpeed = -1.3888888f;
		}
		this->owner->flags |= eOBJECTFLAG_INAIR;
	}
}
