/* JSRF Decompilation: JSRF/Actor/CTrain.cpp
Object 0x000F0CF0-0x000F208F: the class CTrain (vtable 0x001CF02C, 0x1AC
bytes), derived directly from the abstract CMissionComponent, with the sound
callback that its factory 0x000F1FC0 stores in the owner and the factory. It
poses two models (the second also with the animations in pairs), keeps four
tags, effects on the probes, a sound point and the three sounds of the
motion; the state machine that the factory makes with it (CTrainMachine,
0xAC bytes, vtable 0x001CF040) is the next object (CTrainMachine).

The motion of the owner (its speed at 0x5C, a float) is eased toward a
target by 0x000F1480, which also starts, follows and stops the three sounds
by the speed and by how far the player is.
*/

#include <string.h>
#include "CTrain.hpp"
#include "CTrainMachine.hpp" // CTrainMachine
#include "../Files/Files.hpp"
#include "../Core/KeyframeAnimation.hpp"

void PoseTreeAdded(struct ModelMesh * root, struct Motion * dst, int frame, struct Motion * a, float timeA, struct Motion * b, float timeB);

// Address: 0x0021A9C8
static TagMarkSource g_leftTagMark = {
	{ {
		{ -24.669006f, -14.703517f, -121.084885f },
		{ 0.018405f, -14.703517f, -121.084885f },
		{ 0.018405f, -14.703517f, -21.865479f },
		{ -24.669006f, -14.703517f, -21.865479f },
		{ 0.018405f, -14.703517f, -121.084885f },
		{ -24.669006f, 43.626434f, -121.084885f }
	}, {
		{ -1.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, -1.0f },
		{ 1.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 1.0f },
		{ 0.0f, -1.0f, 0.0f },
		{ 0.0f, 1.0f, 0.0f }
	} },
	{ -11.052032f, 33.810177f, -66.90617f },
	{ -11.052032f, 30.999596f, -59.361923f }
};

// Address: 0x0021AA70
static TagData g_leftTag = {
	{ {
		{ -24.669006f, -14.703517f, -121.084885f },
		{ 0.018405f, -14.703517f, -121.084885f },
		{ 0.018405f, -14.703517f, -21.865479f },
		{ -24.669006f, -14.703517f, -21.865479f },
		{ 0.018405f, -14.703517f, -121.084885f },
		{ -24.669006f, 43.626434f, -121.084885f }
	}, {
		{ -1.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, -1.0f },
		{ 1.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 1.0f },
		{ 0.0f, -1.0f, 0.0f },
		{ 0.0f, 1.0f, 0.0f }
	} },
	{ -11.052032f, 33.810177f, -66.90617f },
	&g_leftTagMark, 1,
	(eTAGTYPE)3, 0, NULL, NULL, NULL
};

// Address: 0x0021AB28
static TagMarkSource g_rightTagMark = {
	{ {
		{ -0.223405f, -14.703517f, -121.084885f },
		{ 60.033707f, -14.703517f, -121.084885f },
		{ 60.033707f, -14.703517f, -21.865479f },
		{ -0.223405f, -14.703517f, -21.865479f },
		{ 60.033707f, -14.703517f, -121.084885f },
		{ -0.223405f, 43.626434f, -121.084885f }
	}, {
		{ -1.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, -1.0f },
		{ 1.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 1.0f },
		{ 0.0f, -1.0f, 0.0f },
		{ 0.0f, 1.0f, 0.0f }
	} },
	{ 11.052f, 33.810177f, -66.90617f },
	{ 11.052f, 30.999596f, -59.361923f }
};

// Address: 0x0021ABD0
static TagData g_rightTag = {
	{ {
		{ -0.223405f, -14.703517f, -121.084885f },
		{ 60.033707f, -14.703517f, -121.084885f },
		{ 60.033707f, -14.703517f, -21.865479f },
		{ -0.223405f, -14.703517f, -21.865479f },
		{ 60.033707f, -14.703517f, -121.084885f },
		{ -0.223405f, 43.626434f, -121.084885f }
	}, {
		{ -1.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, -1.0f },
		{ 1.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 1.0f },
		{ 0.0f, -1.0f, 0.0f },
		{ 0.0f, 1.0f, 0.0f }
	} },
	{ 11.052f, 33.810177f, -66.90617f },
	&g_rightTagMark, 1,
	(eTAGTYPE)3, 0, NULL, NULL, NULL
};

// Address: 0x0021AC88
static TagMarkSource g_leftTagMark2 = {
	{ {
		{ -59.808437f, -14.703517f, -121.084885f },
		{ 0.022929f, -14.703517f, -121.084885f },
		{ 0.022929f, -14.703517f, -21.865479f },
		{ -59.808437f, -14.703517f, -21.865479f },
		{ 0.022929f, -14.703517f, -121.084885f },
		{ -59.808437f, 43.626434f, -121.084885f }
	}, {
		{ -1.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, -1.0f },
		{ 1.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 1.0f },
		{ 0.0f, -1.0f, 0.0f },
		{ 0.0f, 1.0f, 0.0f }
	} },
	{ -10.9918f, 33.81023f, -69.27284f },
	{ -10.9918f, 27.495293f, -63.50392f }
};

// Address: 0x0021AD30
static TagData g_leftTag2 = {
	{ {
		{ -59.808437f, -14.703517f, -121.084885f },
		{ 0.022929f, -14.703517f, -121.084885f },
		{ 0.022929f, -14.703517f, -21.865479f },
		{ -59.808437f, -14.703517f, -21.865479f },
		{ 0.022929f, -14.703517f, -121.084885f },
		{ -59.808437f, 43.626434f, -121.084885f }
	}, {
		{ -1.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, -1.0f },
		{ 1.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 1.0f },
		{ 0.0f, -1.0f, 0.0f },
		{ 0.0f, 1.0f, 0.0f }
	} },
	{ -10.9918f, 33.81023f, -69.27284f },
	&g_leftTagMark2, 1,
	(eTAGTYPE)3, 0, NULL, NULL, NULL
};

// Address: 0x0021ADE8
static TagMarkSource g_rightTagMark2 = {
	{ {
		{ 0.075549f, -14.703517f, -121.084885f },
		{ 24.379906f, -14.703517f, -121.084885f },
		{ 24.379906f, -14.703517f, -21.865479f },
		{ 0.075549f, -14.703517f, -21.865479f },
		{ 24.379906f, -14.703517f, -121.084885f },
		{ 0.075549f, 43.626434f, -121.084885f }
	}, {
		{ -1.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, -1.0f },
		{ 1.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 1.0f },
		{ 0.0f, -1.0f, 0.0f },
		{ 0.0f, 1.0f, 0.0f }
	} },
	{ 10.9918f, 33.81023f, -69.27284f },
	{ 10.9918f, 27.495293f, -63.50392f }
};

// Address: 0x0021AE90
static TagData g_rightTag2 = {
	{ {
		{ 0.075549f, -14.703517f, -121.084885f },
		{ 24.379906f, -14.703517f, -121.084885f },
		{ 24.379906f, -14.703517f, -21.865479f },
		{ 0.075549f, -14.703517f, -21.865479f },
		{ 24.379906f, -14.703517f, -121.084885f },
		{ 0.075549f, 43.626434f, -121.084885f }
	}, {
		{ -1.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, -1.0f },
		{ 1.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 1.0f },
		{ 0.0f, -1.0f, 0.0f },
		{ 0.0f, 1.0f, 0.0f }
	} },
	{ 10.9918f, 33.81023f, -69.27284f },
	&g_rightTagMark2, 1,
	(eTAGTYPE)3, 0, NULL, NULL, NULL
};

// The spheres of the two kinds of probes: the first is behind the model, the
// second in front of it
// Address: 0x0021AF48
static ColliderSpherePart g_backProbePart[1] = {
	{ { 0.0f, 20.0f, -75.0f, 25.0f }, { 0.0f, 0.0f, 0.0f }, eCOLLIDERTYPE_TRAIN, eENEMY_TRAIN }
};
// Address: 0x0021AF6C
static ColliderSpherePart g_frontProbePart[1] = {
	{ { 0.0f, 20.0f, 36.0f, 25.0f }, { 0.0f, 0.0f, 0.0f }, eCOLLIDERTYPE_TRAIN, eENEMY_TRAIN }
};
// Address: 0x0021AF90
static ColliderSphere g_backProbe = { g_backProbePart, 1, { 0.0f, 20.0f, -75.0f, 25.0f } };
// Address: 0x0021AFA8
static ColliderSphere g_frontProbe = { g_frontProbePart, 1, { 0.0f, 20.0f, 36.0f, 25.0f } };

// The parts of the models (LoadMeshMatrix) that the effects and tags sit on,
// and the places in the space of those parts
// Address: 0x0021AFC0
static int g_tagPartsModel2[4] = { 1, 1, 2, 2 };
// Address: 0x0021AFD0
static int g_tagParts[4] = { 8, 8, 21, 21 };
// Address: 0x0021AFE0
static D3DVECTOR g_tagHitPlaces[4] = {
	{ -10.5907f, 7.9532f, -48.8944f },
	{ 10.5907f, 7.9532f, -48.8944f },
	{ -10.5907f, 7.9532f, -48.8944f },
	{ 10.5907f, 7.9532f, -48.8944f }
};
// Address: 0x0021B010
static int g_backProbeParts[2] = { 8, 21 };
// Address: 0x0021B018
static int g_frontProbeParts[2] = { 13, 26 };
// Address: 0x0021B020
static D3DVECTOR g_wreckEffectPlaces[4] = {
	{ -10.5907f, 7.9532f, -48.8944f },
	{ 10.5907f, 7.9532f, -48.8944f },
	{ -10.5907f, 7.9532f, -48.8944f },
	{ 10.5907f, 7.9532f, -48.8944f }
};
// Address: 0x0021B050
static D3DVECTOR g_freeTagEffectPlaces[4] = {
	{ -10.5907f, 7.9532f, -48.8944f },
	{ 10.5907f, 7.9532f, -48.8944f },
	{ -10.5907f, 7.9532f, -48.8944f },
	{ 10.5907f, 7.9532f, -48.8944f }
};
// Address: 0x0021B080
static int g_trailParts[4] = { 8, 10, 21, 23 };
// Address: 0x0021B090
static D3DVECTOR g_trailPlaces[4] = {
	{ 12.8338f, 0.0f, -75.5782f },
	{ 12.8338f, 0.0f, -20.5562f },
	{ -12.8338f, 0.0f, -75.5782f },
	{ -12.8338f, 0.0f, -20.5562f }
};
// Address: 0x0021B0C0
static D3DVECTOR g_sparkPlaces[3] = {
	{ -5.7226f, 261.7773f, 22.1887f },
	{ 17.1193f, 250.672f, 75.5132f },
	{ 0.0f, 266.8083f, 103.706f }
};
// Address: 0x0021B0E4
static D3DVECTOR g_lastSparkPlace[1] = {
	{ -2.6017f, 220.2679f, -35.5908f }
};

// Address: 0x000F0CF0
// Status: matching
// The sound for an event of the owner (the callback that the factory stores
// in it): the events 3 and 58 give the same sound, 3 on another bank.
int __cdecl PlayTrainSound(int event, D3DVECTOR * position) {
	int group = g_missionGeometry->GetSoundGroup(13);
	int id;
	switch (event) {
	case eENEMYSOUND_TRAINRUNS:
		id = 0;
		break;
	case eENEMYSOUND_TRAINSTANDS:
		id = 1;
		break;
	case eENEMYSOUND_TRAINFAR:
		id = 2;
		break;
	case eENEMYSOUND_RIBBON:
		id = 4;
		break;
	case eENEMYSOUND_TRAINGUN:
		id = 5;
		break;
	case eENEMYSOUND_TRAINGUNOPENS:
		id = 6;
		break;
	case eENEMYSOUND_TRAINSHOT:
		id = 7;
		break;
	case 63:
		id = 8;
		break;
	case eENEMYSOUND_BLOWUP:
		group = 0x22;
	case eENEMYSOUND_TRAINEFFECT:
		id = 3;
		break;
	default:
		return -1;
	}
	return g_missionPlayer->RequestSound(group, id, position);
}

// Address: 0x000F0DE0
// Status: matching
// Counts the tags that are painted over and updates the rest; one that has just been finished puts up an
// effect and stops the sounds. With all four finished the train is beaten.
void CTrain::LateUpdate() {
	CMissionObject * owner = this->owner;
	if (!(owner->flags & eOBJECTFLAG_BEATEN)) {
		UINT count = 0;
		float sum = 0.0f;
		D3DVECTOR place;
		owner->flags &= ~eTRAINFLAG_FLEES;
		for (UINT i = 0; i < 4; i++) {
			UINT * tag = &this->tags[i];
			if (*tag != -1) {
				if (g_missionGeometry->UpdateTag(tag, &this->tagOffsets[i], &this->tagFractions[i])) {
					this->model->LoadMeshMatrix(g_tagParts[i]);
					TransformVertex(&place.x, &g_tagHitPlaces[i].x);
					CEffectManager * effects = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
					if (effects != NULL) {
						effects->CreateEffect(eEFFECT_SMALLEXPLOSION2, &place, NULL);
					}
					this->owner->StopSoundHandle(&this->sounds[0]);
					this->owner->StopSoundHandle(&this->sounds[1]);
					this->owner->StopSoundHandle(&this->sounds[2]);
				}
			} else {
				count++;
			}
			float * last = &this->lastTagFractions[i];
			if (*last != this->tagFractions[i]) {
				this->owner->flags |= eTRAINFLAG_FLEES;
			}
			sum += this->tagFractions[i];
			*last = this->tagFractions[i];
		}
		if (sum >= 2.0f) {
			this->owner->flags |= eTRAINFLAG_HALFPAINTED;
		}
		if (count >= 4) {
			this->owner->flags |= eOBJECTFLAG_BEATEN;
			this->owner->flags |= eOBJECTFLAG_OVER;
			this->owner->CountDefeated(1);
			this->releasePoint = 1;
			return;
		}
		AddMapObject(this->owner->kind, &this->owner->position);
	}
}

// Address: 0x000F0F70
// Status: matching
// Slot 2: poses the models with the tags' fractions and offsets (the second model,
// or the third one when the owner is beaten, with the animations 20 and
// 21), then draws the tags and the sound point at the owner's place.
void CTrain::Draw(unsigned phase) {
	if (phase == eDRAWPHASE_OPAQUE1) {
		float scale = this->tagFractions[0] + this->tagFractions[0];
		if (!(this->owner->flags & eOBJECTFLAG_BEATEN)) {
			this->model2->paintAmount[0] = scale;
			this->model2->paintOffset[0] = this->tagOffsets[0];
			this->model2->paintAmount[1] = this->tagFractions[1] + this->tagFractions[1];
			this->model2->paintOffset[1] = this->tagOffsets[1];
			this->model2->paintAmount[2] = this->tagFractions[2] + this->tagFractions[2];
			this->model2->paintOffset[2] = this->tagOffsets[2];
			this->model2->paintAmount[3] = this->tagFractions[3] + this->tagFractions[3];
			this->model2->paintOffset[3] = this->tagOffsets[3];
			this->model->Draw(this->pose, 0.0f);
			this->model2->Draw(this->pose2, 0.0f);
			PushMatrix();
			TranslateCoord(&this->owner->position.x);
			if (this->releasePoint != 0) {
				g_missionGeometry->ReleasePoint(&this->point);
				this->releasePoint = 0;
				this->point = -1;
			}
			g_missionGeometry->UpdatePointSprite(this->point);
			for (UINT i = 0; i < 4; i++) {
				this->model2->LoadMeshMatrix(g_tagPartsModel2[i]);
				g_missionGeometry->DrawTagMarker(this->tags[i]);
			}
			PopMatrix();
			return;
		}
		this->wreckModel->paintAmount[0] = scale;
		this->wreckModel->paintOffset[0] = this->tagOffsets[0];
		this->wreckModel->paintAmount[1] = this->tagFractions[1] + this->tagFractions[1];
		this->wreckModel->paintOffset[1] = this->tagOffsets[1];
		this->wreckModel->paintAmount[2] = this->tagFractions[2] + this->tagFractions[2];
		this->wreckModel->paintOffset[2] = this->tagOffsets[2];
		this->wreckModel->paintAmount[3] = this->tagFractions[3] + this->tagFractions[3];
		this->wreckModel->paintOffset[3] = this->tagOffsets[3];
		this->model->Draw(this->animations[0x14], 0.0f);
		this->wreckModel->Draw(this->animations[0x15], 0.0f);
	}
}

// Address: 0x000F1170
// Status: matching
// Slot 3: as slot 2, without the tags and the sound point.
void CTrain::DrawFreezeCam(unsigned phase) {
	if (phase == eDRAWPHASE_OPAQUE1) {
		float scale = this->tagFractions[0] + this->tagFractions[0];
		if (!(this->owner->flags & eOBJECTFLAG_BEATEN)) {
			this->model2->paintAmount[0] = scale;
			this->model2->paintOffset[0] = this->tagOffsets[0];
			this->model2->paintAmount[1] = this->tagFractions[1] + this->tagFractions[1];
			this->model2->paintOffset[1] = this->tagOffsets[1];
			this->model2->paintAmount[2] = this->tagFractions[2] + this->tagFractions[2];
			this->model2->paintOffset[2] = this->tagOffsets[2];
			this->model2->paintAmount[3] = this->tagFractions[3] + this->tagFractions[3];
			this->model2->paintOffset[3] = this->tagOffsets[3];
			this->model->Draw(this->pose, 0.0f);
			this->model2->Draw(0, 0);
			return;
		}
		this->wreckModel->paintAmount[0] = scale;
		this->wreckModel->paintOffset[0] = this->tagOffsets[0];
		this->wreckModel->paintAmount[1] = this->tagFractions[1] + this->tagFractions[1];
		this->wreckModel->paintOffset[1] = this->tagOffsets[1];
		this->wreckModel->paintAmount[2] = this->tagFractions[2] + this->tagFractions[2];
		this->wreckModel->paintOffset[2] = this->tagOffsets[2];
		this->wreckModel->paintAmount[3] = this->tagFractions[3] + this->tagFractions[3];
		this->wreckModel->paintOffset[3] = this->tagOffsets[3];
		this->model->Draw(this->animations[0x14], 0.0f);
		this->wreckModel->Draw(this->animations[0x15], 0.0f);
	}
}

// Address: 0x000F12E0
// Status: matching
// Poses the two models with the first two animations and then with each
// animation that is playing on top (the frames in pairs for the second).
void CTrain::PoseModels() {
	PoseTreeAtTime(this->model->meshes, this->pose, 0, this->animations[0], this->baseFrame);
	PoseTreeAtTime(this->model2->meshes, this->pose2, 0, this->animations[1], this->baseFrame);
	for (int i = 0; i < 4; i++) {
		if (this->clips[i] != NULL) {
			PoseTreeOverlaid(this->model->meshes, this->pose, 0, this->pose, 0, this->clips[i], this->frames[i]);
		}
	}
	for (int i = 0; i < 2; i++) {
		if (this->gunClips[i] != NULL) {
			PoseTreeOverlaid(this->model->meshes, this->pose, 0, this->pose, 0, this->gunClips[i], this->gunFrames[i]);
		}
		if (this->secondGunClips[i] != NULL) {
			PoseTreeAdded(this->model2->meshes, this->pose2, 0, this->pose2, 0.0f, this->secondGunClips[i], this->gunFrames[i]);
		}
	}
}

// Address: 0x000F13D0
// Status: matching
// Puts the probes on the parts of the model, queues them and poses the
// collision of the object.
void CTrain::PlaceProbes() {
	PushMatrix();
	ColliderSphereQuery * query = &this->queries[0];
	for (UINT i = 0; i < 2; i++) {
		this->model->LoadMeshMatrix(g_backProbeParts[i]);
		g_collisionManager.TransformSphereCollider(query[0].collider, &g_backProbe);
		g_collisionManager.addColliderSphereQuery(&query[0]);
		this->model->LoadMeshMatrix(g_frontProbeParts[i]);
		g_collisionManager.TransformSphereCollider(query[2].collider, &g_frontProbe);
		g_collisionManager.addColliderSphereQuery(&query[2]);
		query++;
	}
	PopMatrix();
	g_collisionManager.MoveObjectCollision(this->entry.collision, this->pose, 0.0f);
	g_collisionManager.registerObjectCollisions(&this->entry);
}

// Address: 0x000F1480
// Status: matching
// Eases the speed of the owner toward the target that goes with how far the
// player is and starts, follows or stops the sounds of the motion (0x37 when
// it moves, 0x38 when it has just started, 0x39 when the player is far).
void CTrain::EaseSpeed() {
	float limit;
	float step;
	BOOL distant = FALSE;
	if (this->owner->flags & eTRAINFLAG_FLEES) {
		if (this->owner->playerDistance < 250.0f) {
			limit = 3.2407408f;
			step = 0.008333334f;
		} else {
			this->owner->flags &= ~eTRAINFLAG_FLEES;
			limit = 2.2685184f;
			step = 0.013888889f;
		}
	} else if (this->owner->playerDistance > 300.0f) {
		limit = 0.0f;
		step = 0.013888889f;
		distant = TRUE;
	} else {
		if (this->owner->flags & eTRAINFLAG_SLOW) {
			limit = 1.8518518f;
		} else {
			limit = 2.2685184f;
		}
		step = 0.013888889f;
	}
	if (!distant) {
		this->owner->StopSoundHandle(&this->sounds[2]);
		if (this->owner->speed > 0.46296296f) {
			this->owner->StopSoundHandle(&this->sounds[1]);
			if (this->owner->IsSoundHandlePlaying(this->sounds[0])) {
				this->owner->MoveSoundHandle(this->sounds[0], &this->owner->position);
			} else {
				this->sounds[0] = this->owner->RunCallback(eENEMYSOUND_TRAINRUNS, &this->owner->position);
			}
		} else if (this->owner->speed == 0.0f) {
			this->sounds[1] = this->owner->RunCallback(eENEMYSOUND_TRAINSTANDS, &this->owner->position);
		} else if (this->owner->IsSoundHandlePlaying(this->sounds[1])) {
			this->owner->MoveSoundHandle(this->sounds[1], &this->owner->position);
		} else if (this->owner->IsSoundHandlePlaying(this->sounds[0])) {
			this->owner->MoveSoundHandle(this->sounds[0], &this->owner->position);
		} else {
			this->sounds[0] = this->owner->RunCallback(eENEMYSOUND_TRAINRUNS, &this->owner->position);
		}
	} else {
			this->owner->StopSoundHandle(&this->sounds[1]);
			if (this->owner->IsSoundHandlePlaying(this->sounds[2])) {
				this->owner->MoveSoundHandle(this->sounds[2], &this->owner->position);
			} else {
				this->sounds[2] = this->owner->RunCallback(eENEMYSOUND_TRAINFAR, &this->owner->position);
			}
	}
	if (this->owner->speed < limit) {
		this->owner->speed = step + this->owner->speed;
		if (this->owner->speed > limit) {
			this->owner->speed = limit;
		}
	} else if (this->owner->speed > limit) {
		this->owner->speed = this->owner->speed - 0.027777778f;
		if (this->owner->speed < limit) {
			this->owner->speed = limit;
		}
	}
	AdvanceMotionFrame(this->animations[0], &this->baseFrame, this->owner->speed * 0.36f, FALSE);
}

// Address: 0x000F16C0
// Status: matching
// The update when the owner is beaten: poses the first model with the
// animation 20, finishes the effects of the tags and puts the effect 0x34 on
// the four parts, then poses the collision with that animation.
void CTrain::UpdateWreck() {
	PushMatrix();
	this->model->Animate(this->animations[0x14], 0.0f);
	this->model->LoadMeshMatrix(0);
	PushMatrix();
	TranslateZ(-250.0f);
	TransformVertex(&this->owner->position.x, NULL);
	PopMatrix();
	CEffectManager * effects = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
	if (effects != NULL) {
		if (this->sparkEffects[0] != 0) {
			for (int i = 0; i < 4; i++) {
				effects->DeleteEffect(this->sparkEffects[i]);
				this->sparkEffects[i] = 0;
			}
		}
		if (this->trailEffects[0] != 0) {
			for (int i = 0; i < 4; i++) {
				effects->DeleteEffect(this->trailEffects[i]);
				this->trailEffects[i] = 0;
			}
		}
		D3DVECTOR place;
		for (UINT i = 0; i < 4; i++) {
			this->model->LoadMeshMatrix(g_tagParts[i]);
			TransformVertex(&place.x, &g_wreckEffectPlaces[i].x);
			if (this->tagEffects[i] != 0) {
				effects->SetPosition(this->tagEffects[i], &place);
			} else {
				this->tagEffects[i] = effects->CreateEffect(eEFFECT_TRAINTAG, &place, NULL);
			}
		}
	}
	PopMatrix();
	g_collisionManager.MoveObjectCollision(this->entry.collision, this->animations[0x14], 0.0f);
	g_collisionManager.registerObjectCollisions(&this->entry);
}

// Address: 0x000F1820
// Status: matching
CTrain::CTrain(CMissionObject * owner) {
	EnemyFile * file = (EnemyFile *)FileGet(eFILETYPE_ENEMY, eENEMY_TRAIN, 0, 0);
	memset(this->sparkEffects, 0, 3 * sizeof(int));
	this->sparkEffects[3] = -1;
	memset(this->trailEffects, 0, sizeof(this->trailEffects));
	memset(this->tagEffects, 0, sizeof(this->tagEffects));
	this->trailStopped = 0;
	this->model = file->models[0];
	this->model2 = (CPaintModel *)file->models[1];
	this->wreckModel = (CPaintModel *)file->models[4];
	this->animations = file->animations;
	memset(this->clips, 0, sizeof(this->clips));
	memset(this->gunClips, 0, sizeof(this->gunClips));
	memset(this->secondGunClips, 0, sizeof(this->secondGunClips));
	this->pose = NewAnimation(this->animations[0], 1);
	this->pose2 = NewAnimation(this->animations[0], 1);
	this->baseFrame = 200.0f;
	memset(this->frames, 0, sizeof(this->frames));
	memset(this->gunFrames, 0, sizeof(this->gunFrames));
	for (int i = 0; i < 2; i++) {
		this->queries[i].collider = g_collisionManager.createColliderSphere(&g_backProbe);
		this->queries[i].mask1 = 1 << eCOLLIDERTYPE_TRAIN;
		this->queries[i].mask2 = 1 << eCOLLIDERTYPE_MANIKIN;
		this->queries[i].results = NULL;
		this->queries[i + 2].collider = g_collisionManager.createColliderSphere(&g_frontProbe);
		this->queries[i + 2].mask1 = 1 << eCOLLIDERTYPE_TRAIN;
		this->queries[i + 2].mask2 = 1 << eCOLLIDERTYPE_MANIKIN;
		this->queries[i + 2].results = NULL;
	}
	this->entry.collision = g_collisionManager.MakeObject(file->collisions[0], owner->m_ActID);
	this->tags[0] = g_lpTagManager.AddTag(&g_leftTag, -1, -1, TRUE, 2.5f, 2, owner->m_ActID, -1);
	this->tags[1] = g_lpTagManager.AddTag(&g_rightTag, -1, -1, TRUE, 2.5f, 2, owner->m_ActID, -1);
	this->tags[2] = g_lpTagManager.AddTag(&g_leftTag2, -1, -1, TRUE, 2.5f, 2, owner->m_ActID, -1);
	this->tags[3] = g_lpTagManager.AddTag(&g_rightTag2, -1, -1, TRUE, 2.5f, 2, owner->m_ActID, -1);
	memset(this->tagFractions, 0, sizeof(this->tagFractions));
	memset(this->tagOffsets, 0, sizeof(this->tagOffsets));
	memset(this->lastTagFractions, 0, sizeof(this->lastTagFractions));
	this->point = g_pointRegistry.AddPoint(ePOINTTYPE_ENEMY, FALSE, -1, -1);
	owner->speed = 0.0f;
	this->releasePoint = 0;
	this->sounds[2] = -1;
	this->sounds[1] = -1;
	this->sounds[0] = -1;
}

// Address: 0x000F1AE0
// Status: matching
CTrain::~CTrain() {
	this->owner->StopSoundHandle(&this->sounds[0]);
	this->owner->StopSoundHandle(&this->sounds[1]);
	this->owner->StopSoundHandle(&this->sounds[2]);
	CEffectManager * effects = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
	if (effects != NULL) {
		for (int i = 0; i < 4; i++) {
			effects->DeleteEffect(this->sparkEffects[i]);
			effects->DeleteEffect(this->trailEffects[i]);
			effects->DeleteEffect(this->tagEffects[i]);
		}
	}
	if (this->point != -1) {
		g_pointRegistry.RemovePoint(this->point);
	}
	for (int i = 0; i < 4; i++) {
		if (this->tags[i] != -1) {
			g_lpTagManager.RemoveTag(this->tags[i]);
		}
	}
	if (this->entry.collision != NULL) {
		g_collisionManager.RemoveObject(this->entry.collision);
	}
	for (int i = 0; i < 4; i++) {
		if (this->queries[i].collider != NULL) {
			g_collisionManager.freeCollider(this->queries[i].collider);
		}
	}
	FreeAnimation(this->pose2);
	FreeAnimation(this->pose);
}

// Address: 0x000F1C30
// Status: matching
// Slot 0: poses the models, puts the effects of the trail, of the sparks and
// of the tags and queues the probes. When the owner is beaten it
// only runs UpdateWreck.
void CTrain::Update() {
	if (this->owner->flags & eOBJECTFLAG_BEATEN) {
		this->UpdateWreck();
		return;
	}
	this->PoseModels();
	D3DVECTOR ends[2] = { { 0.0f, 0.0f, -50.0f }, { 0.0f, 0.0f, -50.0f } };
	D3DVECTOR place;
	PushMatrix();
	this->model->Animate(this->pose, 0.0f);
	this->model2->Animate(this->pose2, 0.0f);
	this->model->LoadMeshMatrix(8);
	TransformVertex(&ends[0].x, &ends[0].x);
	this->model->LoadMeshMatrix(0x15);
	TransformVertex(&ends[1].x, &ends[1].x);
	vLerp(&this->owner->position, &ends[0], &ends[1], 0.5f);
	CEffectManager * effects = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
	if (effects != NULL) {
		this->model->LoadMeshMatrix(0);
		D3DVECTOR * v = g_sparkPlaces;
		int * effect = this->sparkEffects;
		for (int n = 3; n != 0; n--) {
			TransformVertex(&place.x, &v->x);
			if (*effect != 0) {
				effects->SetPosition(*effect, &place);
			} else {
				*effect = effects->CreateEffect(eEFFECT_TRAINSPARKS, &place, NULL);
			}
			effect++;
			v++;
		}
		if (effects->IsOver(this->sparkEffects[3])) {
			if (g_missionPlayer->random->get() < 0.01f) {
				TransformVertex(&place.x, &g_lastSparkPlace[0].x);
				this->sparkEffects[3] = effects->CreateEffect(eEFFECT_TRAINSPARKS2, &place, NULL);
			}
		} else {
			TransformVertex(&place.x, &g_lastSparkPlace[0].x);
			effects->SetPosition(this->sparkEffects[3], &place);
		}
		if (this->owner->speed > 0.0f) {
			for (UINT i = 0; i < 4; i++) {
				this->model->LoadMeshMatrix(g_trailParts[i]);
				TransformVertex(&place.x, &g_trailPlaces[i].x);
				if (this->trailStopped != 0) {
					effects->SetEmissionStopped(this->trailEffects[i], 0);
				}
				if (this->trailEffects[i] != 0) {
					effects->SetPosition(this->trailEffects[i], &place);
				} else {
					this->trailEffects[i] = effects->CreateEffect(eEFFECT_TRAINTRAIL, &place, NULL);
				}
			}
			this->trailStopped = 0;
		} else if (this->trailStopped == 0) {
			effects->SetEmissionStopped(this->trailEffects[0], 1);
			effects->SetEmissionStopped(this->trailEffects[1], 1);
			effects->SetEmissionStopped(this->trailEffects[2], 1);
			effects->SetEmissionStopped(this->trailEffects[3], 1);
			this->trailStopped = 1;
		}
		for (UINT i = 0; i < 4; i++) {
			if (this->tags[i] == -1) {
				this->model->LoadMeshMatrix(g_tagParts[i]);
				TransformVertex(&place.x, &g_freeTagEffectPlaces[i].x);
				if (this->tagEffects[i] != 0) {
					effects->SetPosition(this->tagEffects[i], &place);
				} else {
					this->tagEffects[i] = effects->CreateEffect(eEFFECT_TRAINTAG, &place, NULL);
				}
			}
		}
	}
	for (UINT i = 0; i < 4; i++) {
		if (this->tags[i] != -1) {
			this->model2->LoadMeshMatrix(g_tagPartsModel2[i]);
			g_missionGeometry->RefreshTagPosition(this->tags[i]);
		}
	}
	PopMatrix();
	this->PlaceProbes();
	if (this->point != -1) {
		place = this->owner->position;
		place.y += 20.0f;
		g_pointRegistry.SetPointPosition(this->point, &place);
	}
	this->EaseSpeed();
}

// Address: 0x000F1FC0
// Status: matching
// Makes the object and its state machine for a mission object and gives the
// owner its sound callback.
void __cdecl MakeTrain(CMissionObject * owner) {
	CTrain * object = new CTrain(owner);
	CTrainMachine * machine = new CTrainMachine(owner);
	owner->m_ActFlag = (eACTFLAG)(owner->m_ActFlag | eACTFLAG_OPAQUE1);
	object->owner = owner;
	machine->owner = owner;
	machine->body = object;
	owner->walker = object;
	owner->attack = machine;
	owner->callback = PlayTrainSound;
}

// Address: 0x000F2070
// Status: matching
// CTrain::`scalar_deleting_destructor', generated with the vtable.
