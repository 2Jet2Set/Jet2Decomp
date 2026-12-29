// CompileFlags: /Ogityb2 /GF /GX /Gy
// Layout: stand-in (/Ob2 for this unit alone; a game project is built with one set of flags)
/* JSRF Decompilation: JSRF/Actor/CPeople.cpp
Object 0x000C2420-0x000C385F: the effect class CPeople (vtable 0x001CDCF8), the base of CPeopleBird
(CPeople) and CPeopleWalker (CPeopleWalker). The next function, 0x000C3860, is the constructor of the action
CPeopleList (CPeopleList), which makes these objects from a table.

Built with /Ob2: the empty destructor is an ordinary function that the scalar deleting destructor expands and the
object still holds (0x000C2470, called by the derived classes), and the states expand StepFrame the same way.

Order. Constructor, destructor, then the draw function, the states from 2 on and the update, and behind them the
functions those call. The first pass is the constructor, the destructor and the functions at the end of the file; the vcall
thunks of the state table (0x000C2F30-0x000C2FB0, defined here with the table) close it; the scalar deleting
destructor heads the rest, which waited for the functions behind it. States 4 and 7 call nothing that the image
shows: they step the frame through an inline function defined behind them.

Data. The state table 0x00215E50 is this object's (its thunks lie in this object's code), so the sound table
0x00215E90 behind it is too, although CPeopleBird in the object before uses it as well.
*/

#include "CPeople.hpp"
#include "../Sound/TrtSoundXbox.hpp"
#include "../../MUSASHI/MMath.hpp"

float __cdecl fmin(float x, float y);
float __cdecl fmax(float x, float y);

static BOOL stepToEnd(Motion * animation, float * frame);

// Address: 0x000C2420
// Status: matching
CPeople::CPeople(PeoplePathRecord * record) {
	this->record = record;
	this->state = STATE_PLACE;
	this->kind = record->kind;
	this->lastVariant = 0;
	this->cameraDistance = 0.0f;
	this->next = NULL;
	this->flags = FLAG_HIDDEN;
	memset(&this->query, 0, sizeof(this->query));
	this->query.mask = (eSURFACEMASK_ENEMYFLOORS | eSURFACEMASK_ENEMYWALLS) & ~eSURFACE_STEP;
}

// Address: 0x000C2470
// Status: matching
CPeople::~CPeople() {
}

// Address: 0x000C2FC0
// Status: matching
// CPeople::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x000C2FE0
// Status: matching
void CPeople::Draw() {
	TranslateCoord(&this->position.x);
	this->visibility = this->GetVisibility(g_peopleShared->models[this->kind]);
	if (this->visibility != VISIBILITY_HIDDEN && !(this->flags & FLAG_HIDDEN)) {
		if (this->visibility == VISIBILITY_FADES) {
			CModel * object = g_peopleShared->models[this->kind];
			RotateY(this->heading + 0x8000);
			object->stage1VOffset = this->light;
			object->alphaOverride = (400.0f - this->cameraDistance) * 0.01f;
			object->Draw(this->animation, this->frame);
		} else if (this->visibility != VISIBILITY_TOO_NEAR) {
			CModel * object = g_peopleShared->models[this->kind];
			RotateY(this->heading + 0x8000);
			object->stage1VOffset = this->light;
			object->alphaOverride = 1.0f;
			object->Draw(this->animation, this->frame);
		}
	}
}

// Address: 0x000C30C0
// Status: matching
// State 3: steps the animation, round to the start at its end.
void CPeople::Stand() {
	this->StepFrame(this->animation, &this->frame);
}

// Address: 0x000C3100
// Status: matching
// State 4: steps the animation to its last frame.
void CPeople::PlayToEnd() {
	stepToEnd(this->animation, &this->frame);
}

// Address: 0x000C3140
// Status: matching
// State 5: the time to fly by variant, the sound, the box.
void CPeople::StartFleeing() {
	this->frame = 0.0f;
	this->state = STATE_FLEE;
	if (this->variant == 0) {
		this->duration = 18.0f;
	} else if (this->variant == 1) {
		this->duration = 27.0f;
	} else if (this->variant == 4) {
		this->duration = 34.0f;
	} else if (this->variant == 2) {
		this->duration = 18.0f;
	}
	playSound(eSFXFILE_SE_PPLE, g_peopleSounds[this->kind].soundID, &this->position);
	this->QueryCollisions();
}

// Address: 0x000C31B0
// Status: matching
// State 6: flies on along its heading and lands when the animation ends, or already at frame 23 (variant 3)
// or 17 (the kinds 0x28 to 0x2F).
void CPeople::Flee() {
	if (!(this->flags & FLAG_SEEN)) {
		this->state = STATE_PLACE;
		return;
	}
	g_missionGeometry->DirectionFromAngles(&this->angles.x, &this->direction.x);
	this->target.x = this->direction.x * this->speed + this->target.x;
	this->target.y = this->vy + this->target.y;
	this->target.z = this->direction.z * this->speed + this->target.z;
	this->StepFrame(this->animation, &this->frame);
	float frame = this->frame;
	if (this->variant == 3) {
		if (frame >= 23.0f) {
			this->speed = 0.0f;
			this->frame = 0.0f;
			this->angles.y = this->heading;
			this->animation = g_peopleShared->sharedAnimations[11];
			this->state = STATE_STAY_LANDED;
		}
	} else if (this->duration <= frame) {
		this->angles.y = this->heading;
		this->speed = 0.0f;
		this->frame = 0.0f;
		if (this->record->playLandingFirst != 0) {
			this->animation = g_peopleShared->sharedAnimations[0];
			this->state = STATE_LANDING;
		} else {
			this->animation = g_peopleShared->sharedAnimations[2];
			this->state = STATE_STAY_LANDED;
		}
	}
	if (this->kind == 0x2C || this->kind == 0x2D || this->kind == 0x2E || this->kind == 0x2F) {
		if (this->frame >= 17.0f) {
			this->speed = 0.0f;
			this->angles.y = this->heading;
			this->animation = g_peopleShared->variantAnimations[38];
			this->frame = 0.0f;
			this->state = STATE_STAY_LANDED;
		}
	} else if (this->kind == 0x28 || this->kind == 0x29 || this->kind == 0x2A || this->kind == 0x2B) {
		if (this->frame >= 17.0f) {
			this->speed = 0.0f;
			this->angles.y = this->heading;
			this->animation = g_peopleShared->variantAnimations[36];
			this->frame = 0.0f;
			this->state = STATE_STAY_LANDED;
		}
	}
	this->QueryCollisions();
}

// Address: 0x000C3350
// Status: matching
// State 7: plays the animation to its last frame and goes on to state 8 with another.
void CPeople::PlayLanding() {
	if (!(this->flags & FLAG_SEEN)) {
		this->state = STATE_PLACE;
		return;
	}
	if (stepToEnd(this->animation, &this->frame)) {
		return;
	}
	this->animation = g_peopleShared->sharedAnimations[2];
	this->frame = 0.0f;
	this->state = STATE_STAY_LANDED;
}

// Address: 0x000C33C0
// Status: matching
// State 8: plays the animation in a loop.
void CPeople::StayLanded() {
	if (!(this->flags & FLAG_SEEN)) {
		this->state = STATE_PLACE;
		return;
	}
	this->StepFrame(this->animation, &this->frame);
}

// Address: 0x000C3410
// Status: matching
// Moves the object to its target on the ground: takes the height of the floor there, turns along a wall, and
// falls where there is no floor.
void CPeople::MoveOnGround() {
	D3DVECTOR from;
	D3DVECTOR to;
	if ((this->speed == 0.0f && this->vy == 0.0f) || !(this->flags & FLAG_SEEN)) {
		return;
	}
	if (this->query.results.stageResultCnt > 0 || this->query.results.objectResultCnt > 0) {
		SegmentHits probe;
		from = this->position;
		from.y = from.y + 3.0f;
		to = this->target;
		to.y = to.y - 1.0f;
		if (g_collisionManager.TraceSegment(&this->query.results, &from, &to, &probe, eSURFACEMASK_ALL, -1)) {
			void * hit;
			if (!g_collisionManager.NearestContact(&probe, &hit)) {
				SegmentStageHit * tri = (SegmentStageHit *)hit;
				if (g_missionGeometry->IsWallFlags(tri->flags)) {
					this->AlignToStageHit(tri);
					SegmentStageHit * stage = probe.stage;
					// a defect: stage is not stepped, so every turn tests the first hit
					for (UINT i = 0; i < probe.stageCnt; i++) {
						if (!g_missionGeometry->IsWallFlags(stage->flags)) {
							this->target.y = stage->point.y;
							goto moved;
						}
					}
				} else {
					this->target.x = tri->point.x;
					this->target.y = tri->point.y;
					this->target.z = tri->point.z;
					goto moved;
				}
			} else {
				SegmentObjectHit * object = (SegmentObjectHit *)hit;
				if (g_missionGeometry->IsWallFlags(object->flags)) {
					this->AlignToObjectHit(object);
					SegmentObjectHit * objects = (&probe)->object;   // not stepped either
					for (UINT i = 0; i < (&probe)->objectCnt; i++) {
						if (!g_missionGeometry->IsWallFlags(objects->flags)) {
							this->target.y = objects->point.y;
							goto moved;
						}
					}
				} else {
					this->target.x = object->point.x;
					this->target.y = object->point.y;
					this->target.z = object->point.z;
					goto moved;
				}
			}
		}
	}
	if (this->vy > 0.0f) {
		this->vy = 0.0f;
	}
	this->vy = this->vy - 0.027777778f;
	if (this->vy < -0.2777778f) {
		this->vy = -0.2777778f;
	}
	goto done;
moved:
	{
		D3DVECTOR direction;
		direction.x = this->target.x - this->position.x;
		direction.y = 0.0f;
		direction.z = this->target.z - this->position.z;
		g_missionGeometry->TurnTowards(&this->angles.x, &direction, 0x38E);
		this->vy = this->target.y - this->position.y;
	}
done:
	this->angles.x = 0;
	this->position = this->target;
}

// Address: 0x000C3670
// Status: matching
void CPeople::MoveAlongPath() {
	if (this->TurnToPathPoint()) {
		UINT index = this->pathIndex;
		if (!(index < (UINT)(this->record->count - 1))) {
			this->pathStep = -1;
		} else if (index <= 0) {
			this->pathStep = 1;
		}
		this->pathIndex = this->pathStep + index;
	}
	float forward[3];
	g_missionGeometry->DirectionFromAngles(&this->angles.x, forward);
	this->target.x = forward[0] * this->speed + this->target.x;
	this->target.y = forward[1] * this->speed + this->target.y;
	this->target.z = forward[2] * this->speed + this->target.z;
}

// Address: 0x000C36F0
// Status: matching
// Once the object is neither starting nor flying: when the nearest player
// comes, picks a variant that differs from the last, the animation of it and
// the speed to fly with.
void CPeople::TryFlee() {
	int add = 0;
	if (this->state == STATE_FLEE) {
		this->MoveOnGround();
		return;
	}
	if (this->state > STATE_WAIT_UNSEEN) {
		if (this->IsPlayerComing()) {
			this->state = STATE_START_FLEEING;
			if (this->distance < 18.0f) {
				add = 2;
			}
			while (this->variant == this->lastVariant) {
				this->variant = StepRng(&g_peopleShared->random) % 3 + add;
			}
			this->lastVariant = this->variant;
			this->TurnToPlayerSide(g_peopleShared->angles[this->nearest].y);
			if (this->variant == 3) {
				this->speed = g_peopleShared->speeds[this->nearest] * 3.5f;
			} else if (this->variant == 4) {
				this->speed = g_peopleShared->speeds[this->nearest] * 3.2f;
			} else {
				this->speed = g_peopleShared->speeds[this->nearest] * 1.1f;
			}
			if (this->speed < 0.23148148f) {
				this->speed = 0.23148148f;
			}
			if (this->speed > 0.6944444f) {
				this->speed = 0.6944444f;
			}
		}
	}
}

// Address: 0x000C3800
// Status: matching
// State 2: moves along the path.
void CPeople::Walk() {
	this->position = this->target;
	this->MoveAlongPath();
	this->StepFrame(this->animation, &this->frame);
}

// Address: 0x000C2480
// Status: matching
// Finds the nearest player, keeps the heading (except while flying or
// vanishing) and runs the function of the state.
void CPeople::Update() {
	this->distance = 1000.0f;
	this->nearest = 0;
	for (UINT i = 0; i < g_peopleShared->count; i++) {
		float distance = vDist(&this->position, &g_peopleShared->positions[i]);
		if (distance < this->distance) {
			this->distance = distance;
			this->nearest = i;
		}
	}
	if (this->state != STATE_FLEE && this->state != STATE_START_FLEEING) {
		this->heading = this->angles.y;
	}
	(this->*g_peopleStates[this->state])();
	this->flags &= ~FLAG_LOOKED_AT;
}

// Address: 0x000C2500
// Status: matching
void CPeople::DrawFaded() {
	TranslateCoord(&this->position.x);
	RotateY(this->heading + 0x8000);
	g_peopleShared->models[this->kind]->alphaOverride = this->cameraDistance * 0.06666667f;
	g_peopleShared->models[this->kind]->Draw(this->animation, this->frame);
}

// Address: 0x000C2560
// Status: matching
void CPeople::DrawShadow() {
	if (this->record->variant < 0x10 || this->record->variant > 0x15) {
		TranslateCoord(&this->position.x);
		RotateY(g_peopleShared->shadowAngle);
		if (this->kind < 0x28) {
			g_peopleShared->models[39]->Draw(0, 0);
		} else {
			g_peopleShared->models[48]->Draw(0, 0);
		}
	}
}

// Address: 0x000C25D0
// Status: matching
void CPeople::DrawOutline() {
	TranslateCoord(&this->position.x);
	RotateY(this->heading + 0x8000);
	g_peopleShared->models[this->kind]->Animate(this->animation, this->frame);
	g_peopleShared->models[this->kind]->DrawOutline();
}

// Address: 0x000C2630
// Status: matching
// State 0: takes the first point of the path and the angles of the record, the
// speed of its variant and the animation, and starts at a random frame.
void CPeople::Place() {
	this->position = *this->record->path;
	this->target = *this->record->path;
	this->angles = this->record->angles;
	this->speed = g_peopleSpeeds[this->record->variant].speed;
	this->vy = 0.0f;
	this->flags = FLAG_HIDDEN;
	this->state = STATE_WAIT_UNSEEN;
	this->pathIndex = 1;
	this->pathStep = 1;
	this->animation = g_peopleShared->variantAnimations[this->record->variant];
	this->frame = g_peopleShared->random.get() * ((float)this->animation->frames - 1.0f);
	this->light = g_lightStack.LightValue(&this->position, -1);
}

// Address: 0x000C2700
// Status: matching
void CPeople::WaitUnseen() {
	if (!(this->flags & FLAG_SEEN)) {
		this->flags &= ~FLAG_HIDDEN;
		if (this->record->count == 1) {
			this->state = STATE_STAND;
			this->speed = 0.0f;
		} else {
			this->state = STATE_WALK;
		}
	}
}

// Address: 0x000C2730
// Status: matching
// Makes the box that the object sweeps between its positions and queries the
// collisions of it; without a speed the results are cleared.
void CPeople::QueryCollisions() {
	if ((this->speed == 0.0f && this->vy == 0.0f) || !(this->flags & FLAG_SEEN)) {
		this->query.results.objectResultCnt = 0;
		this->query.results.stageResultCnt = 0;
		return;
	}
	D3DVECTOR from = this->position;
	from.y = from.y + 3.0f;
	D3DVECTOR to = this->target;
	to.y = to.y - 1.0f;
	this->query.bounds.min.x = fmin(from.x, to.x);
	this->query.bounds.min.y = fmin(from.y, to.y);
	this->query.bounds.min.z = fmin(from.z, to.z);
	this->query.bounds.max.x = fmax(from.x, to.x);
	this->query.bounds.max.y = fmax(from.y, to.y);
	this->query.bounds.max.z = fmax(from.z, to.z);
	g_collisionManager.addQuery(&this->query, -1);
}

// Address: 0x000C2840
// Status: matching
// Takes the place and the heading from a stage triangle that was hit: the
// object goes three times the horizontal slope on.
void CPeople::AlignToStageHit(SegmentStageHit * hit) {
	PaddedVector forward;
	PaddedVector slope;
	PaddedVector side;
	g_missionGeometry->DirectionFromAngles(&this->angles.x, &forward.x);
	slope.x = hit->normal.x;
	slope.z = hit->normal.z;
	forward.y = 0.0f;
	slope.y = 0.0f;
	this->target.x = slope.x * 3.0f + hit->point.x;
	this->target.y = hit->point.y;
	this->target.z = slope.z * 3.0f + hit->point.z;
	vVecProd(&side, &slope, &forward);
	int angle = ATan(slope.x, slope.z);
	if (side.y > 0.0f) {
		angle -= 0x4000;
	} else {
		angle += 0x4000;
	}
	this->angles.y = angle;
}

// Address: 0x000C2900
// Status: matching
// The same for a triangle of an object.
void CPeople::AlignToObjectHit(SegmentObjectHit * hit) {
	PaddedVector forward;
	PaddedVector slope;
	PaddedVector side;
	g_missionGeometry->DirectionFromAngles(&this->angles.x, &forward.x);
	slope.x = hit->normal.x;
	slope.z = hit->normal.z;
	forward.y = 0.0f;
	slope.y = 0.0f;
	this->target.x = slope.x * 3.0f + hit->point.x;
	this->target.y = hit->point.y;
	this->target.z = slope.z * 3.0f + hit->point.z;
	vVecProd(&side, &slope, &forward);
	int angle = ATan(slope.x, slope.z);
	if (side.y > 0.0f) {
		angle -= 0x4000;
	} else {
		angle += 0x4000;
	}
	this->angles.y = angle;
}

// Address: 0x000C29C0
// Status: matching
// How visible the object is: 0 not at all, 1 near (up to 15), 2 up to 300, 3 beyond. FLAG_SEEN says it is seen.
int CPeople::GetVisibility(CModel * object) {
	int result;
	D3DVECTOR4 sphere = object->wholeMesh->sphere;
	result = VISIBILITY_HIDDEN;
	TransformVertex(&sphere.x, &sphere.x);
	float depth = FAbs(sphere.z);
	this->cameraDistance = depth;
	if (!(this->flags & FLAG_LOOKED_AT)) {
		this->flags = (this->flags & ~FLAG_SEEN) | FLAG_LOOKED_AT;
	}
	if (depth < 400.0f) {
		if (g_pMGameGLInterface->SphereVisibility(&sphere)) {
			this->flags |= FLAG_SEEN;
			if (this->cameraDistance <= 15.0f) {
				result = VISIBILITY_TOO_NEAR;
			} else {
				if (this->cameraDistance < 300.0f) {
					result = VISIBILITY_SHOWN;
				} else {
					result = VISIBILITY_FADES;
				}
			}
		}
	}
	return result;
}

// Address: 0x000C2AA0
// Status: matching
BOOL CPeople::IsPlayerComing() {
	float strength = g_peopleShared->speeds[this->nearest];
	if (strength == 0.0f) {
		return FALSE;
	}
	if (!(this->distance > 12.0f)) {
		return TRUE;
	}
	PaddedVector toObject;
	vDiff(&toObject, &this->position, &g_peopleShared->positions[this->nearest]);
	float length = vNormalizedEx(&toObject, &toObject);
	if (length > strength * 30.0) {
		return FALSE;
	}
	if (vDot(&toObject, (D3DVECTOR *)g_peopleShared->directions[this->nearest]) < 0.866f) {
		return FALSE;
	}
	vVecProd(&toObject, &toObject, (D3DVECTOR *)g_peopleShared->directions[this->nearest]);
	this->nearestSide = toObject.y;
	return TRUE;
}

// Address: 0x000C2B70
// Status: matching
// Turns the object to the side of the nearest player (angle + a half turn)
// and chooses the animation for its kind and variant.
void CPeople::TurnToPlayerSide(int angle) {
	int turned = angle + 0x8000;
	if (this->nearestSide > 0.0f) {
		this->angles.y = turned + 0x4000;
		if (this->kind == 0x2C || this->kind == 0x2D || this->kind == 0x2E || this->kind == 0x2F) {
			this->animation = g_peopleShared->sharedAnimations[17];
		} else if (this->kind == 0x28 || this->kind == 0x29 || this->kind == 0x2A || this->kind == 0x2B) {
			this->animation = g_peopleShared->sharedAnimations[15];
		} else if (this->variant == 0) {
			this->animation = g_peopleShared->sharedAnimations[5];
		} else if (this->variant == 1) {
			this->animation = g_peopleShared->sharedAnimations[7];
		} else if (this->variant == 4) {
			this->animation = g_peopleShared->sharedAnimations[9];
		} else if (this->variant == 3) {
			int side = g_peopleShared->angles[this->nearest].y;
			turned = side + 0x8000;
			this->angles.y = side - 0x1555;
			this->animation = g_peopleShared->sharedAnimations[10];
		} else if (this->variant == 2) {
			this->animation = g_peopleShared->sharedAnimations[13];
		}
	} else {
		this->angles.y = turned - 0x4000;
		if (this->kind == 0x2C || this->kind == 0x2D || this->kind == 0x2E || this->kind == 0x2F) {
			this->animation = g_peopleShared->sharedAnimations[16];
		} else if (this->kind == 0x28 || this->kind == 0x29 || this->kind == 0x2A || this->kind == 0x2B) {
			this->animation = g_peopleShared->sharedAnimations[14];
		} else if (this->variant == 0) {
			this->animation = g_peopleShared->sharedAnimations[4];
		} else if (this->variant == 1) {
			this->animation = g_peopleShared->sharedAnimations[6];
		} else if (this->variant == 4) {
			this->animation = g_peopleShared->sharedAnimations[8];
		} else if (this->variant == 3) {
			int side = g_peopleShared->angles[this->nearest].y;
			turned = side + 0x8000;
			this->angles.y = side + 0x1555;
			this->animation = g_peopleShared->sharedAnimations[10];
		} else if (this->variant == 2) {
			this->animation = g_peopleShared->sharedAnimations[12];
		}
	}
	this->heading = turned;
}

// Address: 0x000C2DE0
// Status: matching
// Turns towards the next point of the path; tells whether the object is
// there (within the radius of the table). tolerance is the original's
// float read from 0x00215E7C.
BOOL CPeople::TurnToPathPoint() {
	PaddedVector toPoint;
	D3DVECTOR cross;
	D3DVECTOR toPlayer;
	float limit = g_pathTolerance;
	vDiff(&toPoint, &this->record->path[this->pathIndex], &this->position);
	g_missionGeometry->TurnTowards(&this->angles.x, &toPoint, 0x38E);
	toPoint.y = 0.0f;
	if (this->distance < 12.0f) {
		toPlayer.x = g_peopleShared->positions[this->nearest].x - this->position.x;
		toPlayer.y = 0.0f;
		toPlayer.z = g_peopleShared->positions[this->nearest].z - this->position.z;
		if (vDot(&toPlayer, &toPoint) > 0.0f) {
			vVecProd(&cross, &toPoint, &toPlayer);
			if (cross.y < 0.0f) {
				this->angles.y += 0x500;
			} else {
				this->angles.y -= 0x500;
			}
		}
	}
	if (toPoint.x * toPoint.x + toPoint.z * toPoint.z > limit * limit) {
		return FALSE;
	}
	return TRUE;
}

// Address: 0x000C2EF0
// Status: matching
void CPeople::StepFrame(Motion * animation, float * frame) {
	float next = *frame + 0.5f;
	*frame = next;
	if (next >= (float)animation->frames) {
		*frame = 0.0f;
	}
}

// Steps a frame up to the last one of the animation; FALSE once it is there.
static inline BOOL stepToEnd(Motion * animation, float * frame) {
	if (*frame < (float)animation->frames - 1.0f) {
		*frame += 0.5f;
		return TRUE;
	}
	return FALSE;
}

// Address: 0x00215E50
PeopleState g_peopleStates[9] = {
	&CPeople::Place,
	&CPeople::WaitUnseen,
	&CPeople::Walk,
	&CPeople::Stand,
	&CPeople::PlayToEnd,
	&CPeople::StartFleeing,
	&CPeople::Flee,
	&CPeople::PlayLanding,
	&CPeople::StayLanded
};

// Address: 0x00215E74
float g_unusedPeopleSpeeds[2] = {
	0.0f, 1.3888888f
};

// Address: 0x00215E7C
float g_pathTolerance = 10.0f;


// Address: 0x00215E80
float g_unusedPeopleDistances[4] = {
	170.0f, 300.0f, 20.0f, 1.0f
};

// Address: 0x00215E90
PeopleSound g_peopleSounds[47] = {
	{ 0, 0, 0 },
	{ 0, 1, 0 },
	{ 0, 2, 0 },
	{ 0, 3, 0 },
	{ 0, 4, 0 },
	{ 0, 5, 0 },
	{ 0, 6, 0 },
	{ 0, 0, 0 },
	{ 0, 1, 0 },
	{ 0, 2, 0 },
	{ 0, 3, 0 },
	{ 0, 4, 0 },
	{ 0, 7, 0 },
	{ 0, 8, 0 },
	{ 0, 9, 0 },
	{ 0, 0xa, 0 },
	{ 0, 0xb, 0 },
	{ 0, 0xc, 0 },
	{ 0, 0xd, 0 },
	{ 0, 0xe, 0 },
	{ 0, 0xf, 0 },
	{ 0, 7, 0 },
	{ 0, 8, 0 },
	{ 0, 9, 0 },
	{ 0, 0xa, 0 },
	{ 0, 0xb, 0 },
	{ 0, 0xc, 0 },
	{ 0, 0xd, 0 },
	{ 0, 0xe, 0 },
	{ 0, 0xf, 0 },
	{ 0, 7, 0 },
	{ 0, 8, 0 },
	{ 0, 9, 0 },
	{ 0, 0x1f, 0 },
	{ 0, 0x1e, 0 },
	{ 0, 5, 0 },
	{ 0, 0xa, 0 },
	{ 0, 6, 0 },
	{ 0, 0xb, 0 },
	{ 0, -1, 0 },
	{ 0, -1, 0 },
	{ 0, -1, 0 },
	{ 0, -1, 0 },
	{ 0, -1, 0 },
	{ 0, -1, 0 },
	{ 0, -1, 0 },
	{ 0, -1, 0 }
};

// Address: 0x00216008
PeopleSpeed g_peopleSpeeds[40] = {
	{ 0.1388889f, 0 },
	{ 0.1388889f, 0 },
	{ 0.09259259f, 0 },
	{ 0.1388889f, 0 },
	{ 0.23148148f, 0 },
	{ 0.18518518f, 0 },
	{ 0.0f, 0 },
	{ 0.0f, 0 },
	{ 0.0f, 0 },
	{ 0.0f, 0 },
	{ 0.0f, 0 },
	{ 0.0f, 0 },
	{ 0.0f, 0 },
	{ 0.0f, 0 },
	{ 0.0f, 0 },
	{ 0.0f, 0 },
	{ 0.0f, 0 },
	{ 0.0f, 0 },
	{ 0.0f, 0 },
	{ 0.0f, 0 },
	{ 0.0f, 0 },
	{ 0.0f, 0 },
	{ 0.0f, 0 },
	{ 0.0f, 0 },
	{ 0.0f, 0 },
	{ 0.0f, 0 },
	{ 0.46296296f, 0 },
	{ 0.46296296f, 0 },
	{ 0.46296296f, 0 },
	{ 0.46296296f, 0 },
	{ 0.0f, 0 },
	{ 0.0f, 0 },
	{ 0.7407407f, 0 },
	{ 0.7407407f, 0 },
	{ 0.7407407f, 0 },
	{ 0.7407407f, 0 },
	{ 0.0f, 0 },
	{ 0.0f, 0 },
	{ 0.0f, 0 },
	{ 0.0f, 0 }
};
