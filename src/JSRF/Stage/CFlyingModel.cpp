/* JSRF Decompilation: JSRF/Stage/CFlyingModel.cpp
CFlyingModel, a model that flies off from the player: along a curve on the screen (type 0) or through the
stage, where it falls and fades out (type 1).
*/

#include "CFlyingModel.hpp"
#include "../Files/Files.hpp"
#include "../Files/MotionFile.hpp"
#include "../Player/CPlayer.hpp"
#include "../Event/PlayerCamera.hpp"

// The functions of the two types: start, Exec0, Exec1 and draw
// Address: 0x0021FF98
static FlyingModelState g_flyingModelStarts[2] = {
	&CFlyingModel::AllocCurvePoints,
	&CFlyingModel::LaunchFromPlayer,
};
// Address: 0x0021FFA0
static FlyingModelState g_flyingModelUpdates[2] = {
	&CFlyingModel::MoveAlongCurve,
	&CFlyingModel::UpdateLaunch,
};
// Address: 0x0021FFA8
static FlyingModelState g_flyingModelExec1[2] = {
	&CFlyingModel::Nop0Arg,
	&CFlyingModel::EndWhenOutOfView,
};
// Address: 0x0021FFB0
static FlyingModelDraw g_flyingModelDraws[2] = {
	&CFlyingModel::DrawOnCurve,
	&CFlyingModel::DrawLaunch,
};

// Address: 0x00100F40
// Status: matching
// type 0 flies along a curve across the owner's window, type 1 is thrown into the stage; throwAngle is in
// degrees. modelKind 4 has two models.
CFlyingModel::CFlyingModel(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, eACTID ownerId, int type, int modelKind, float throwAngle) :
	CActBase(lpParent, ActID, ActFlag) {
	memset(&this->buffer, 0, sizeof(this->buffer) + sizeof(this->unused_0x190));
	this->model = NULL;
	this->animation = NULL;
	this->animFrame = 0.0f;
	this->model2 = NULL;
	this->unused_0x68 = 0;
	this->unused_0x6C = 0;
	this->curve = NULL;
	this->points = NULL;
	this->t = 0.0f;
	this->inView = 1;
	this->ownerId = ownerId;
	this->type = type;
	this->throwAngle = throwAngle;
	this->player = 0;
	CMissionWindow * owner = (CMissionWindow *)g_lpActMan->GetAction(ownerId);
	if (owner != NULL) {
		this->player = owner->GetViewportIndex();
	}
	this->state = STATE_START;
	this->radius = 1.0f;
	this->unused_0x12C = 0;
	this->alpha = 1.0f;
	this->counter = 0;
	this->flags = 0;
	this->speed = 0x1555;
	switch (modelKind) {
	case 1:
		this->model = (CModel *)FileGet(eFILETYPE_MISC, 0, eMISCDATA_MODEL, 1);
		break;
	case 2:
		this->model = (CModel *)FileGet(eFILETYPE_MISC, 0, eMISCDATA_MODEL, 3);
		break;
	case 3:
		this->model = (CModel *)FileGet(eFILETYPE_MISC, 0, eMISCDATA_MODEL, 0xB);
		break;
	case 4:
		this->model = (CModel *)FileGet(eFILETYPE_MISC, 0, eMISCDATA_MODEL, 0xC);
		this->model2 = (CModel *)FileGet(eFILETYPE_MISC, 0, eMISCDATA_MODEL, 0xD);
		break;
	default:
		this->model = (CModel *)FileGet(eFILETYPE_MISC, 0, eMISCDATA_MODEL, 0);
		break;
	}
	if (this->model != NULL) {
		SET_MODEL_FLAG(this->model, eMODELFLAG_CULLED, FALSE);
		this->radius = this->model->meshes->sphere.w;
	}
	if (this->model2 != NULL) {
		SET_MODEL_FLAG(this->model2, eMODELFLAG_CULLED, FALSE);
	}
	(this->*g_flyingModelStarts[this->type])();
	this->scale[0] = 1.0f;
	this->scale[1] = 1.0f;
	this->scale[2] = 1.0f;
	this->rotation[0] = 0;
	this->rotation[1] = 0;
	this->rotation[2] = 0;
}

// Address: 0x00101100
// Status: matching
CFlyingModel::~CFlyingModel() {
	if (this->buffer != NULL) {
		delete[] this->buffer;
	}
	if (this->points != NULL) {
		FreeAligned16(this->points);
	}
	if (this->curve != NULL) {
		this->curve->Release();
	}
}

// Address: 0x00101180
// Status: matching
void CFlyingModel::Exec0Default() {
	(this->*g_flyingModelUpdates[this->type])();
}

// Address: 0x00101190
// Status: matching
void CFlyingModel::Exec1Default() {
	(this->*g_flyingModelExec1[this->type])();
}

// Address: 0x001011A0
// Status: matching
void CFlyingModel::DrawListDefault(unsigned phase) {
	(this->*g_flyingModelDraws[this->type])(phase);
}

// Address: 0x001011B0
// Status: matching
void CFlyingModel::AllocCurvePoints() {
	this->points = (CurvePoint *)AllocAligned16(4 * sizeof(CurvePoint));
	this->offset.x = -32.0f;
	this->offset.y = 24.0f;
	this->offset.z = 0.0f;
	this->unused_0x124 = 0;
}

// Address: 0x001011E0
// Status: matching
// Type 1 starts at the player's attach point 3, with a velocity from the player's own
// and the angle of the throw.
void CFlyingModel::LaunchFromPlayer() {
	D3DVECTOR origin;
	origin.x = 0.0f;
	origin.y = 0.0f;
	origin.z = 0.0f;
	CMissionWindow * owner = (CMissionWindow *)g_lpActMan->GetAction(this->ownerId);
	CActBase * parent = g_lpActMan->GetAction(owner->cameraId)->m_lpParent;
	if (parent != NULL) {
		PushMatrix();
		TranslateCoord((float *)&((CPlayer *)parent)->attachPointsWorld[3]);
		TransformVertex(&this->position.x, &origin.x);
		this->lastPosition = this->position;
		this->launchPosition = this->position;
		PopMatrix();
		this->velocity = ((CPlayer *)parent)->moveVector;
		if (*(int *)&this->velocity.x == FLOAT_INDEFINITE) {
			this->velocity.x = 0.0f;
		}
		if (*(int *)&this->velocity.y == FLOAT_INDEFINITE) {
			this->velocity.y = 0.0f;
		}
		if (*(int *)&this->velocity.z == FLOAT_INDEFINITE) {
			this->velocity.z = 0.0f;
		}
		vNegate(&this->velocity, &this->velocity);
		this->velocity.x = this->velocity.x + (Sin((int)(this->throwAngle * 182.04444885f)) + 0.5f);
		this->velocity.y = Cos((int)(this->throwAngle * 182.04444885f)) * 0.5f;
		this->velocity.z = this->velocity.z + (Sin((int)(this->throwAngle * 182.04444885f)) + 0.5f);
		vNormalized(&this->velocity, &this->velocity);
	} else {
		this->state = STATE_FINISH;
	}
}

// Address: 0x00101370
// Status: matching
// Type 0 is under way for 60 frames, turning and growing.
void CFlyingModel::MoveAlongCurve() {
	switch (this->state) {
	case STATE_FINISH:
		this->SetDelete(this);
		this->SetDeleteChild(this->m_lpChild);
		break;
	case STATE_FLY:
		this->t += (1.0f / 60.0f);
		if (this->t >= 1.0f) {
			this->t = 1.0f;
			this->state = STATE_FINISH;
		}
		this->angle += this->speed;
		this->scale[0] = this->t + 1.0f;
		this->scale[1] = this->t + 1.0f;
		this->scale[2] = this->t + 1.0f;
		break;
	case STATE_START:
		this->speed = 0x1555;
		break;
	}
}

// Address: 0x00101410
// Status: matching
// Type 1 is thrown after 39 frames; it falls no faster than its radius a frame, and turns.
void CFlyingModel::UpdateLaunch() {
	switch (this->state) {
	case STATE_START:
		this->inView = 1;
		this->flags = 0;
		this->counter = 0;
		this->state = STATE_COUNT_DOWN;
	case STATE_COUNT_DOWN:
		this->inView = 1;
		this->counter++;
		if (this->counter >= 39.0) {
			this->counter = 0;
			this->flags |= 0x80000000;
			this->LaunchFromPlayer();
			this->state = STATE_FLY;
		}
		break;
	case STATE_FLY: {
		this->position.x += this->velocity.x;
		this->position.y += this->velocity.y;
		this->position.z += this->velocity.z;
		this->velocity.y -= 0.1f;
		float fall = -this->radius;
		if (this->velocity.y < fall) {
			this->velocity.y = fall;
		}
		float turnX = rint(this->velocity.z) * 5.0f;
		this->rotation[0] += (int)(turnX * 182.04444885f);
		float turnZ = rint(this->velocity.x) * -5.0f;
		this->rotation[2] += (int)(turnZ * 182.04444885f);
		this->lastPosition = this->position;
		break;
	}
	case STATE_FADE_OUT:
		this->alpha -= (1.0f / 30.0f);
		if (this->alpha <= 0.0f) {
			this->alpha = 0.0f;
			this->state = STATE_FINISH;
		}
		break;
	case STATE_FINISH:
		this->SetDelete(this);
		this->SetDeleteChild(this->m_lpChild);
		break;
	}
}

// Address: 0x001015E0
// Status: matching
// Type 1 ends once it was not drawn in view for a frame.
void CFlyingModel::EndWhenOutOfView() {
	if (this->inView == 0) {
		this->state = STATE_FINISH;
	}
	this->inView = 0;
}

// Address: 0x00101600
// Status: matching
// The first drawing makes the curve, from the player's attach point 3 on the screen to
// the place in g_curveOffsets.
void CFlyingModel::DrawOnCurve(unsigned phase) {
	CMissionWindow * owner = (CMissionWindow *)g_lpActMan->GetAction(this->ownerId);
	if (owner->partFlags & eWINDOWPART_ITEMFLIGHT) {
		PlayerCamera * camera = (PlayerCamera *)g_lpActMan->GetAction(owner->cameraId);
		D3DVECTOR origin;
		float screen[2];
		origin.x = 0.0f;
		origin.y = 0.0f;
		origin.z = 0.0f;
		switch (phase) {
		case eDRAWPHASE_OPAQUE1:
		case eDRAWPHASE_SORTED1:
		case eDRAWPHASE_OPAQUE2:
		case eDRAWPHASE_SORTED2:
			switch (this->state) {
			case STATE_START: {
				CActBase * parent = g_lpActMan->GetAction(owner->cameraId)->m_lpParent;
				if (parent == NULL) {
					this->state = STATE_FINISH;
					return;
				}
				PushIdentityMatrix();
				g_pMGameGLInterface->SetProjection(camera->finalFov, 1.0f, 4000.0f);
				LookAt(&camera->cameraPosition.x, &camera->cameraTarget.x, camera->cameraRoll);
				TranslateCoord((float *)&((CPlayer *)parent)->attachPointsWorld[3]);
				TransformVertex(&this->position.x, &origin.x);
				g_pMGameGLInterface->ProjectToScreen(screen, &this->position);
				PopMatrix();
				g_pMGameGLInterface->SetProjection(0x222, 1.0f, 4000.0f);
				float dir[2];
				dir[0] = Cos((int)(this->throwAngle * 182.04444885f)) * 50.0f;
				dir[1] = Sin((int)(this->throwAngle * 182.04444885f)) * 50.0f;
				this->points[0].x = screen[0] + g_curveOffsets[this->player + g_lpActMan->GetGlobal(eGLOBAL_NUMBEROFPLAYERCAMERASALLOCATED) * 4][0];
				this->points[0].y = screen[1] + g_curveOffsets[this->player + g_lpActMan->GetGlobal(eGLOBAL_NUMBEROFPLAYERCAMERASALLOCATED) * 4][1];
				this->points[0].z = 80.0f;
				this->points[1].x = dir[0] + g_curveOffsets[this->player + g_lpActMan->GetGlobal(eGLOBAL_NUMBEROFPLAYERCAMERASALLOCATED) * 4][2];
				this->points[1].y = dir[1] + g_curveOffsets[this->player + g_lpActMan->GetGlobal(eGLOBAL_NUMBEROFPLAYERCAMERASALLOCATED) * 4][3];
				this->points[1].z = 100.0f;
				this->points[2].x = dir[0] + g_curveOffsets[this->player + g_lpActMan->GetGlobal(eGLOBAL_NUMBEROFPLAYERCAMERASALLOCATED) * 4][4];
				this->points[2].y = dir[1] + g_curveOffsets[this->player + g_lpActMan->GetGlobal(eGLOBAL_NUMBEROFPLAYERCAMERASALLOCATED) * 4][5];
				this->points[2].z = 80.0f;
				this->points[3].x = dir[0] + g_curveOffsets[this->player + g_lpActMan->GetGlobal(eGLOBAL_NUMBEROFPLAYERCAMERASALLOCATED) * 4][6];
				this->points[3].y = dir[1] + g_curveOffsets[this->player + g_lpActMan->GetGlobal(eGLOBAL_NUMBEROFPLAYERCAMERASALLOCATED) * 4][7];
				this->points[3].z = 0.0f;
				if (MakeCubicCurve(this->points, 0x10, 4, &this->curve) < 0) {
					this->state = STATE_FINISH;
					return;
				}
				this->state = STATE_FLY;
			}
			case STATE_FLY:
				if (this->model != NULL) {
					__declspec(align(16)) D3DVECTOR4 point;
					float matrix[16];
					this->curve->GetPoint(&point, this->t);
					g_pMGameGLInterface->SetProjection(0x2AAA, 1.0f, 4000.0f);
					PushIdentityMatrix();
					TranslateCoord(&this->offset.x);
					origin.x = point.x * 0.1f;
					origin.z = point.z;
					origin.y = point.y * -0.1f;
					TranslateCoord(&origin.x);
					TranslateCoord(&this->model->meshes->sphere.x);
					RotateX(this->angle);
					TranslateNegativeCoord(&this->model->meshes->sphere.x);
					ScaleCoord(this->scale);
					StoreMatrix(matrix);
					owner->AddModel(this->model, matrix, 0, -23.0f, -1);
					if (this->model2 != NULL) {
						owner->AddModel(this->model2, matrix, 0, -23.0f, -1);
					}
					g_pMGameGLInterface->SetProjection(0x222, 1.0f, 4000.0f);
					PopMatrix();
				}
			}
			break;
		case eDRAWPHASE_DEPTH1:
		case eDRAWPHASE_DEPTH2:
			this->m_fZ = 0.9f;
			break;
		}
	}
}

// Address: 0x00101A70
// Status: matching
// The sorted and opaque phases draw the model where the depth phase placed it.
void CFlyingModel::DrawLaunch(unsigned phase) {
	CMissionWindow * owner = (CMissionWindow *)g_lpActMan->GetAction(this->ownerId);
	if (owner->partFlags & eWINDOWPART_THROWNMODEL) {
		switch (phase) {
		case eDRAWPHASE_OPAQUE1:
		case eDRAWPHASE_SORTED1:
		case eDRAWPHASE_OPAQUE2:
		case eDRAWPHASE_SORTED2:
			if ((this->flags & 0x80000000) && this->alpha > 0.0f && this->model != NULL) {
				PushMatrix();
				LoadMatrix(this->matrix);
				if (this->alpha < 1.0f) {
					this->model->alphaOverride = this->alpha;
				}
				this->model->Draw(this->animation, this->animFrame);
				if (this->alpha < 1.0f) {
					this->model->alphaOverride = 1.0f;
				}
				PopMatrix();
			}
			break;
		case eDRAWPHASE_DEPTH1:
		case eDRAWPHASE_DEPTH2:
			PushMatrix();
			TranslateCoord(&this->position.x);
			RotateCoord(this->rotation, 0);
			ScaleCoord(this->scale);
			StoreMatrix(this->matrix);
			if ((UINT)GetModelVisibility(this->model, &this->depth) <= eMODELVISIBILITY_FADES) {
				this->inView = 1;
			}
			PopMatrix();
			this->m_fZ = this->depth;
			break;
		}
	}
}

// Address: 0x00101BC0
// Status: matching
// CFlyingModel::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x0021FFB8
float g_curveOffsets[20][8] = { { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f }, { 50.0f, 0.0f, 450.0f, 200.0f, 600.0f, 140.0f, 300.0f, 130.0f }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f }, { 200.0f, 0.0f, 450.0f, 200.0f, 600.0f, 140.0f, 300.0f, 100.0f }, { -100.0f, 0.0f, 500.0f, 200.0f, 550.0f, 140.0f, 300.0f, 130.0f }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f }, { 240.0f, 150.0f, 450.0f, 300.0f, 600.0f, 200.0f, 300.0f, 180.0f }, { -100.0f, 150.0f, 500.0f, 300.0f, 550.0f, 200.0f, 300.0f, 180.0f }, { 240.0f, -50.0f, 500.0f, 300.0f, 600.0f, 200.0f, 300.0f, 180.0f }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f }, { 240.0f, 150.0f, 450.0f, 300.0f, 600.0f, 200.0f, 300.0f, 180.0f }, { -100.0f, 150.0f, 500.0f, 300.0f, 550.0f, 200.0f, 300.0f, 180.0f }, { 240.0f, -50.0f, 500.0f, 300.0f, 600.0f, 200.0f, 300.0f, 180.0f }, { -100.0f, -50.0f, 500.0f, 300.0f, 550.0f, 200.0f, 300.0f, 180.0f } };
