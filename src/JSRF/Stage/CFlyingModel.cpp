/* JSRF Decompilation: JSRF/Stage/CFlyingModel.cpp
Object 0x00100F40-0x00101BDD: the action CFlyingModel (vtable 0x001D1D48, 16
slots; the exception handler 0x00189868 serves its constructor and its
destructor).

Type 0 keeps four control points (points) of a curve (curve, made by
MakeCubicCurve) from the screen position of the player's attach point 3 to a place beside it and draws the model along the curve at t; type 1 starts at the player's attach point 3, flies off with a velocity, falls and turns and fades out.
Data: 0x0021FF98-0x0021FFB7 (the tables of states), 0x0021FFB8 (the offsets of
the curve, 8 floats per player and camera count; read, not written, here).
*/

#include "CFlyingModel.hpp"
#include "../Files/Files.hpp"
#include "../Files/MotionFile.hpp"
#include "../Player/CPlayer.hpp"
#include "../Event/PlayerCamera.hpp"

// The state functions of the two types: start, Exec0, Exec1, draw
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
// Makes the model modelKind (1-4, kind 4 has a second model) of the type type for the owner
// ownerId; throwAngle is the angle of the throw.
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
	this->state = 0;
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
		delete this->buffer;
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

// 0x00011C90 (folded): the empty Exec1 of the type 0

// Address: 0x001011B0
// Status: matching
// Type 0 starts: the four points of the curve and where the model starts.
void CFlyingModel::AllocCurvePoints() {
	this->points = (CurvePoint *)AllocAligned16(4 * sizeof(CurvePoint));
	this->offset.x = -32.0f;
	this->offset.y = 24.0f;
	this->offset.z = 0.0f;
	this->unused_0x124 = 0;
}

// Address: 0x001011E0
// Status: matching
// Type 1 starts: the attach point 3 of the owner's player (position and a velocity from the player's direction and the angle of the throw); without a player it ends at once.
void CFlyingModel::LaunchFromPlayer() {
	float origin[3];
	origin[0] = 0.0f;
	origin[1] = 0.0f;
	origin[2] = 0.0f;
	CMissionWindow * owner = (CMissionWindow *)g_lpActMan->GetAction(this->ownerId);
	CActBase * parent = g_lpActMan->GetAction(owner->cameraId)->m_lpParent;
	if (parent != NULL) {
		PushMatrix();
		TranslateCoord((float *)&((CPlayer *)parent)->attachPointsWorld[3]);
		TransformVertex(&this->position.x, origin);
		this->lastPosition = this->position;
		this->launchPosition = this->position;
		PopMatrix();
		this->velocity = ((CPlayer *)parent)->moveVector;
		if (*(int *)&this->velocity.x == -0x400000) {
			this->velocity.x = 0.0f;
		}
		if (*(int *)&this->velocity.y == -0x400000) {
			this->velocity.y = 0.0f;
		}
		if (*(int *)&this->velocity.z == -0x400000) {
			this->velocity.z = 0.0f;
		}
		vNegate(&this->velocity, &this->velocity);
		this->velocity.x = this->velocity.x + (Sin((int)(this->throwAngle * 182.04444885f)) + 0.5f);
		this->velocity.y = Cos((int)(this->throwAngle * 182.04444885f)) * 0.5f;
		this->velocity.z = this->velocity.z + (Sin((int)(this->throwAngle * 182.04444885f)) + 0.5f);
		vNormalized(&this->velocity, &this->velocity);
	} else {
		this->state = 6;
	}
}

// Address: 0x00101370
// Status: matching
// Type 0: state 0 sets the turning speed; 3 advances t (0.0167 per frame, 60 frames) while
// the model turns and grows; 6 deletes.
void CFlyingModel::MoveAlongCurve() {
	switch (this->state) {
	case 6:
		this->SetDelete(this);
		this->SetDeleteChild(this->m_lpChild);
		break;
	case 3:
		this->t += (1.0f / 60.0f);
		if (this->t >= 1.0f) {
			this->t = 1.0f;
			this->state = 6;
		}
		this->angle += this->speed;
		this->scale[0] = this->t + 1.0f;
		this->scale[1] = this->t + 1.0f;
		this->scale[2] = this->t + 1.0f;
		break;
	case 0:
		this->speed = 0x1555;
		break;
	}
}

// Address: 0x00101410
// Status: matching
// Type 1: 0 and 1 count 39 frames, 3 moves the model by its velocity (gravity 0.1 per frame,
// not faster than its radius) and turns it, 5 fades out, 6 deletes.
void CFlyingModel::UpdateLaunch() {
	switch (this->state) {
	case 0:
		this->inView = 1;
		this->flags = 0;
		this->counter = 0;
		this->state = 1;
	case 1:
		this->inView = 1;
		this->counter++;
		if (this->counter >= 39.0) {
			this->counter = 0;
			this->flags |= 0x80000000;
			this->LaunchFromPlayer();
			this->state = 3;
		}
		break;
	case 3: {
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
	case 5:
		this->alpha -= (1.0f / 30.0f);
		if (this->alpha <= 0.0f) {
			this->alpha = 0.0f;
			this->state = 6;
		}
		break;
	case 6:
		this->SetDelete(this);
		this->SetDeleteChild(this->m_lpChild);
		break;
	}
}

// Address: 0x001015E0
// Status: matching
// Type 1: ends when the model was not in view since the last call.
void CFlyingModel::EndWhenOutOfView() {
	if (this->inView == 0) {
		this->state = 6;
	}
	this->inView = 0;
}

// Address: 0x00101600
// Status: matching
// point is the aligned local: the cosine and sine of the throw are a pair that
// shares its place, and the 16 bytes above them are the padding of that
// alignment. screen belongs to the whole function, so point does not share its
// place instead.
// Type 0 draws (passes 0, 3, 5 and 8) the model at the point of the curve that starts at
// the attach point 3 of the owner's player on the screen and ends at the place of the
// table by player and camera count; passes 2 and 7 sort it in front. The owner must show
// the model (eWINDOWPART_ITEMFLIGHT).
void CFlyingModel::DrawOnCurve(unsigned phase) {
	CMissionWindow * owner = (CMissionWindow *)g_lpActMan->GetAction(this->ownerId);
	if (owner->partFlags & eWINDOWPART_ITEMFLIGHT) {
		PlayerCamera * camera = (PlayerCamera *)g_lpActMan->GetAction(owner->cameraId);
		float origin[3];
		float screen[2];
		origin[0] = 0.0f;
		origin[1] = 0.0f;
		origin[2] = 0.0f;
		switch (phase) {
		case eDRAWPHASE_OPAQUE1:
		case eDRAWPHASE_SORTED1:
		case eDRAWPHASE_OPAQUE2:
		case eDRAWPHASE_SORTED2:
			switch (this->state) {
			case 0: {
				CActBase * parent = g_lpActMan->GetAction(owner->cameraId)->m_lpParent;
				if (parent == NULL) {
					this->state = 6;
					return;
				}
				PushIdentityMatrix();
				g_pMGameGLInterface->SetProjection(camera->finalFov, 1.0f, 4000.0f);
				LookAt(camera->cameraPosition, camera->cameraTarget, camera->cameraRoll);
				TranslateCoord((float *)&((CPlayer *)parent)->attachPointsWorld[3]);
				TransformVertex(&this->position.x, origin);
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
					this->state = 6;
					return;
				}
				this->state = 3;
			}
			case 3:
				if (this->model != NULL) {
					__declspec(align(16)) D3DVECTOR4 point;
					float matrix[16];
					this->curve->GetPoint(&point, this->t);
					g_pMGameGLInterface->SetProjection(0x2AAA, 1.0f, 4000.0f);
					PushIdentityMatrix();
					TranslateCoord(&this->offset.x);
					origin[0] = point.x * 0.1f;
					origin[2] = point.z;
					origin[1] = point.y * -0.1f;
					TranslateCoord(origin);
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
// Type 1 draws the model at its position once it has been placed (passes 0, 3, 5 and 8),
// fading it by alpha; passes 2 and 7 find the matrix and the depth of the model.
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

// 0x00101BC0 is the scalar deleting destructor (slot 0), generated here.

// Address: 0x00101BC0
// Status: matching
// CFlyingModel::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x0021FFB8
float g_curveOffsets[20][8] = { { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f }, { 50.0f, 0.0f, 450.0f, 200.0f, 600.0f, 140.0f, 300.0f, 130.0f }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f }, { 200.0f, 0.0f, 450.0f, 200.0f, 600.0f, 140.0f, 300.0f, 100.0f }, { -100.0f, 0.0f, 500.0f, 200.0f, 550.0f, 140.0f, 300.0f, 130.0f }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f }, { 240.0f, 150.0f, 450.0f, 300.0f, 600.0f, 200.0f, 300.0f, 180.0f }, { -100.0f, 150.0f, 500.0f, 300.0f, 550.0f, 200.0f, 300.0f, 180.0f }, { 240.0f, -50.0f, 500.0f, 300.0f, 600.0f, 200.0f, 300.0f, 180.0f }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f }, { 240.0f, 150.0f, 450.0f, 300.0f, 600.0f, 200.0f, 300.0f, 180.0f }, { -100.0f, 150.0f, 500.0f, 300.0f, 550.0f, 200.0f, 300.0f, 180.0f }, { 240.0f, -50.0f, 500.0f, 300.0f, 600.0f, 200.0f, 300.0f, 180.0f }, { -100.0f, -50.0f, 500.0f, 300.0f, 550.0f, 200.0f, 300.0f, 180.0f } };
