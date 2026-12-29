/* JSRF Decompilation: JSRF/Effect/CLensFlare.cpp
CLensFlare, the sun and its lens flare, and CSunFlareSpawner, which makes it for the stages that have one.
*/

#include <string.h>
#include "CLensFlare.hpp"
#include "../Files/SaveData.hpp"
#include "../Mission/CMission.hpp"
#include "../../MUSASHI/MMatrix.hpp"
#include "LightStack.hpp"
#include "../Stage/CStageRegions.hpp"
#include "../Core/CTextureSlots.hpp"
#include "../Files/Files.hpp"
#include "../Files/MotionFile.hpp"
#include "../../MUSASHI/CDrawFactory.hpp"
#include "../../MUSASHI/CMGameGL.hpp"
#include "../Event/PlayerCamera.hpp"
#include "../Event/CEventCamera.hpp"

float __fastcall Cos(int x);
float FSqrt(float x);
UINT  getMissionFlags5Inverted();
void SetStageAnimGroup(int animGroup);
void * AllocVirtual(DWORD size);
void   virtualFree(void * ptr);
BOOL IsMeshVisible(DWORD flags, ModelMesh * mesh);
void __fastcall vProd(D3DVECTOR * out, D3DVECTOR * v, float a);
extern const DWORD g_materialTextureOps[]; // texture stage 1 operations by material blend
extern const DWORD g_materialBlendFactors[][2]; // blend factors by material blend
extern const DWORD g_materialAnimPeriods[]; // animation frame lengths by material blend
extern DWORD g_modelLayouts[];    // vertex formats by CModel::+0x18
void DrawAnimated(struct CModel * model, struct ModelMesh * meshes, struct Motion * anim, float time, int kind);
extern UINT g_objectCount;

extern BOOL g_fogEnable;
extern BOOL g_alphaBlendEnabled;
extern BOOL g_lighting;
extern int  g_texIndexPerStage[4];
extern DWORD g_textureOps[4];

extern FlareElement g_flareElements[10];

extern FlareSettings g_flareSettings[2];

extern D3DVECTOR g_sunPositions[5];

extern float g_lensFlareQuad[4][5];

extern D3DVECTOR g_squareCorners[4];

extern LightSettings g_defaultLightPart;

extern LightStack g_lightStack;

extern D3DVECTOR4 g_partLightAxisX;

extern D3DVECTOR4 g_partLightAxisDown;

extern char g_saveFileName[];

extern WCHAR g_jsrfSaveGameName[];

// 0x10 bytes that no code reads; the empty destructor is still registered at the start
struct UnusedObject {
	BYTE bytes[0x10];

	~UnusedObject() { }
};

// Address: 0x0018ADC0
// Status: matching
// Symbol: _$E1
// Address: 0x0018C9E0
// Status: matching
// Symbol: _$E2
// Address: 0x00251DB0
UnusedObject g_unusedObject;

// Address: 0x00044940
// Status: matching
CLensFlare::CLensFlare(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, DWORD stageId,
                           int settingsIndex, D3DVECTOR * sunPosition, DWORD layers, BOOL fixedView) :
	CActBase(lpParent, ActID, ActFlag) {
	g_lpActMan->GetAction(eACTID_FILEMANAGER);
	memset(&this->unused_0x44, 0, sizeof *this - sizeof(CActBase));
	this->stageId  = stageId;
	this->fixedView = fixedView;
	this->layers = layers;
	this->drawStyle = DRAW_POINTS;
	if (sunPosition != NULL) {
		this->sunGiven      = TRUE;
		this->sunPosition.x = sunPosition->x;
		this->sunPosition.y = sunPosition->y;
		this->sunPosition.z = sunPosition->z;
	}
	if (this->quadBuffer == NULL) {
		g_drawFactory->CreateQuadBuffer(5, 5, 0, &this->quadBuffer);
		this->quadBuffer->RefillCopy((const DWORD *)g_lensFlareQuad, 1);
	}
	this->settings = g_flareSettings[settingsIndex];
	this->elements = new FlareElement[3];
	memset(this->elements, 0, sizeof(FlareElement) * 3);
	this->elements[0] = g_flareElements[0];
	this->elements[1] = g_flareElements[1];
	this->elements[2] = g_flareElements[2];
	this->vertices = new FlareVertex[3];
	memset(this->vertices, 0, sizeof(FlareVertex) * 3);
	this->cosFadeStart = Cos(0x271C);
	this->cosFadeEnd = Cos(0x38E3);
	this->filesPending = TRUE;
}

// Address: 0x00044AE0
// Status: matching
CLensFlare::~CLensFlare() {
	if (this->elements != NULL) {
		delete[] this->elements;
	}
	if (this->vertices != NULL) {
		delete[] this->vertices;
	}
	if (this->billboardQuads != NULL) {
		delete this->billboardQuads;
	}
	if (this->billboardVertices != NULL) {
		while (this->billboardVertices->Release() != 0) {
		}
	}
	if (this->quadBuffer != NULL) {
		while (this->quadBuffer->Release() != 0) {
		}
		this->quadBuffer = NULL;
	}
}

// Address: 0x00044BA0
// Status: matching
// Counts the fade down; at 0 a fade in (state 3) becomes visible (1) and a fade out (4) hidden (2).
void CLensFlare::UpdateFade() {
	if (this->timer != 0) {
		int t = this->timer - 1;
		this->timer = t;
		if (t <= 0) {
			if (this->state == STATE_FADES_IN) {
				this->state = STATE_VISIBLE;
			}
			if (this->state == STATE_FADES_OUT) {
				this->state = STATE_HIDDEN;
			}
		}
		if (this->settings.drawElements) {   // FALSE in both g_flareSettings
			int n;
			n = 6;
			if (t >= 0) {
				n = 6 - t;
				if (n < 0) {
					n = 0;
				}
			}
			this->elements[0].fadeStep = n;
			t = this->timer - 10;
			n = 6;
			if (t >= 0) {
				n = 6 - t;
				if (n < 0) {
					n = 0;
				}
			}
			this->elements[1].fadeStep = n;
			t = this->timer - 20;
			n = 6;
			if (t >= 0) {
				n = 6 - t;
				if (n < 0) {
					n = 0;
				}
			}
			this->elements[2].fadeStep = n;
		}
	}
}

inline void CLensFlare::Exec0Event() {
	this->Exec0Default();
}

// Address: 0x00046320
// Status: matching
// CLensFlare::`scalar_deleting_destructor', generated with the vtable.

inline void CLensFlare::Exec1FreezeCam() {
	this->Exec1Default();
}

inline void CLensFlare::Exec1UncoveredPause() {
	this->Exec1Default();
}

// Address: 0x00046340
// Status: matching
// Places the sun along the light's direction unless the constructor was given its place, and works out how
// directly the camera looks at it.
void CLensFlare::UpdateSunPosition() {
	CActBase * parent = this->getParentAction();
	if (parent != NULL) {
		D3DVECTOR * camera = (D3DVECTOR *)((CDrawBase *)parent)->cameraPosition;
		this->cameraPosition.x = camera->x;
		this->cameraPosition.y = camera->y;
		this->cameraPosition.z = camera->z;
	}
	if (g_lpActMan->GetAction(eACTID_LIGHTINGACTION) != NULL) {
		D3DVECTOR dir;
		if (!this->sunGiven) {
			LightSettings light;
			g_stageRegions.GetLightSettings(&this->cameraPosition, &light);
			dir.x = -light.lightDirection1.x;
			dir.y = -light.lightDirection1.y;
			dir.z = -light.lightDirection1.z;
			Normalize(&dir);
			this->sunPosition.x = dir.x * 1000.0f + this->cameraPosition.x;
			this->sunPosition.y = dir.y * 530.0f + this->cameraPosition.y;
			this->sunPosition.z = dir.z * 1000.0f + this->cameraPosition.z;
			this->modelPosition.x = dir.x * 10.0f + this->cameraPosition.x;
			this->modelPosition.y = dir.y * 5.2999997f + this->cameraPosition.y;
			this->modelPosition.z = dir.z * 10.0f + this->cameraPosition.z;
		} else {
			dir.x = this->sunPosition.x - this->cameraPosition.x;
			dir.y = this->sunPosition.y - this->cameraPosition.y;
			dir.z = this->sunPosition.z - this->cameraPosition.z;
			Normalize(&dir);
		}
		D3DVECTOR view;
		PushMatrix();
		LoadMatrix(this->viewMatrix);
		TransformNormal(&view.x, &dir.x);
		PopMatrix();
		Normalize(&view);
		this->viewCos = (view.x + view.y) * 0.0f + view.z;
	}
}

// Address: 0x000464C0
// Status: matching
// Moves the state on by what the collision queries found; 0 when the sun is outside the visible cone.
int CLensFlare::UpdateVisibility() {
	if (!(this->viewCos >= this->cosFadeEnd)) {
		this->state = STATE_OFF;
		this->timer = 0;
		return STATE_OFF;
	}
	BOOL hidden = IsOccluded();
	switch (this->state) {
		case STATE_OFF:
			this->state = hidden ? STATE_HIDDEN : STATE_VISIBLE;
			break;
		case STATE_VISIBLE:
			if (hidden) {
				this->state = STATE_FADES_OUT;
				this->timer = 30;
				return STATE_FADES_OUT;
			}
			break;
		case STATE_HIDDEN:
			if (!hidden) {
				this->state = STATE_FADES_IN;
				this->timer = 6;
			}
			break;
		case STATE_FADES_IN:
			if (hidden) {
				this->state = STATE_FADES_OUT;
				this->timer = (6 - this->timer) * 5;
			}
			break;
		case STATE_FADES_OUT:
			if (!hidden) {
				this->timer = (30 - this->timer) / 5;
				this->state = STATE_FADES_IN;
			}
			break;
	}
	return this->state;
}

// Address: 0x000465B0
// Status: matching
void CLensFlare::Exec0Default() {
	if (this->filesPending && FileCheck(eFILETYPE_EFFECT, this->stageId)) {
		this->layer1Texture = FileGet(eFILETYPE_EFFECT, this->stageId, eEFFECTDATA_TEXTURE, 0);
		this->layer2Texture = FileGet(eFILETYPE_EFFECT, this->stageId, eEFFECTDATA_TEXTURE, 1);
		this->filesPending = FALSE;
	}
	if (!this->fixedView) {
		UpdateSunPosition();
		if (this->state != STATE_OFF) {
			QueueSunQueries();
		}
	}
}

// Address: 0x00046630
// Status: matching
void CLensFlare::Exec1Default() {
	if (!this->fixedView && UpdateVisibility()) {
		UpdateFade();
	}
}

// Address: 0x00044C40
// Status: matching
void CLensFlare::Normalize(D3DVECTOR * v) {
	float f = 1.0f / FSqrt(v->x * v->x + v->y * v->y + v->z * v->z);
	v->x = f * v->x;
	v->y = f * v->y;
	v->z = f * v->z;
}

// Address: 0x00044C90
// Status: matching
// Splits the line from the camera to the sun into at most 30 boxes of about 100 units and queues
// a collision query for each.
void CLensFlare::QueueSunQueries() {
	float dx = this->sunPosition.x - this->cameraPosition.x;
	float dy = this->sunPosition.y - this->cameraPosition.y;
	float dz = this->sunPosition.z - this->cameraPosition.z;
	this->queryCount = 1 - (int)(FSqrt(dx * dx + dy * dy + dz * dz) * -0.01f);
	if (this->queryCount > 30) {
		this->queryCount = 30;
	}
	D3DVECTOR step;
	step.x = (this->sunPosition.x - this->cameraPosition.x) / (float)this->queryCount;
	step.y = (this->sunPosition.y - this->cameraPosition.y) / (float)this->queryCount;
	step.z = (this->sunPosition.z - this->cameraPosition.z) / (float)this->queryCount;
	for (int i = 0; i < this->queryCount; i++) {
		D3DVECTOR a;
		D3DVECTOR b;
		a.x = step.x * (float)i + this->cameraPosition.x;
		a.y = step.y * (float)i + this->cameraPosition.y;
		a.z = step.z * (float)i + this->cameraPosition.z;
		b.x = step.x * (float)(i + 1) + this->cameraPosition.x;
		b.y = step.y * (float)(i + 1) + this->cameraPosition.y;
		b.z = step.z * (float)(i + 1) + this->cameraPosition.z;
		this->queries[i].mask = eSURFACEMASK_ALL;
		this->queries[i].bounds.min.x = a.x < b.x ? a.x : b.x;
		this->queries[i].bounds.min.y = a.y < b.y ? a.y : b.y;
		this->queries[i].bounds.min.z = a.z < b.z ? a.z : b.z;
		this->queries[i].bounds.max.x = a.x > b.x ? a.x : b.x;
		this->queries[i].bounds.max.y = a.y > b.y ? a.y : b.y;
		this->queries[i].bounds.max.z = a.z > b.z ? a.z : b.z;
		g_collisionManager.addQuery(&this->queries[i], -1);
	}
}

// Address: 0x00044E80
// Status: matching
// TRUE if something stands between the camera and the sun.
BOOL CLensFlare::IsOccluded() {
	SegmentHits out;
	for (int i = 0; i < this->queryCount; i++) {
		CollisionQuery * query = &this->queries[i];
		if (query->results.stageResultCnt > 0 || query->results.objectResultCnt > 0) {
			// a defect: from corner to corner of the box; that is the line only when its x, y and z
			// all go the same way
			if (g_collisionManager.TraceSegment(&query->results, &query->bounds.min, &query->bounds.max, &out, eSURFACEMASK_ALL, -1)) {
				return TRUE;
			}
		}
	}
	return FALSE;
}

// From x0 (s = 0) to x1 (s = 1).
static inline float Interpolate(float s, float x0, float x1) {
	return (1.0f - s) * x0 + s * x1;
}

// Address: 0x00044F00
// Status: matching
// The alpha of the two layers, from how near the sun is to the view direction and from the fade.
void CLensFlare::ComputeFlareColours(D3DCOLOR * out1, D3DCOLOR * out2) {
	float t = this->viewCos < this->cosFadeStart
		? (this->cosFadeStart - this->viewCos) / (this->cosFadeStart - this->cosFadeEnd)
		: 0.0f;
	float a;
	float b;
	float k;
	switch (this->state) {
		case STATE_FADES_IN:
			k = (float)this->timer * (1.0f / 6.0f);
			a = Interpolate(t, k, 1.0f);
			b = Interpolate(t, 1.0f - k, 1.0f);
			break;
		case STATE_FADES_OUT:
			k = (float)this->timer * (1.0f / 30.0f);
			a = Interpolate(t, 1.0f - k, 1.0f);
			b = Interpolate(t, k, 1.0f);
			break;
		default:
			b = t;
			a = t;
			break;
	}
	int alpha = (int)Interpolate(a, 255.0f, 0.0f);
	if (alpha < 0) {
		alpha = 0;
	}
	*out1 = (this->settings.colour & 0xFFFFFF) + (alpha << 24);
	alpha = (int)Interpolate(b, 255.0f, 0.0f);
	if (alpha < 0) {
		alpha = 0;
	}
	*out2 = (this->settings.colour & 0xFFFFFF) + (alpha << 24);
}

// Address: 0x00045040
// Status: matching
// Writes one point vertex and hands the vertices to the buffer.
void CLensFlare::DrawPoint(int index, D3DVECTOR * position, D3DCOLOR colour, float size, DWORD angle) {
	this->vertices[index].position.x = position->x;
	this->vertices[index].position.y = position->y;
	this->vertices[index].position.z = position->z;
	this->vertices[index].scaleY   = size;
	this->vertices[index].scaleX   = size;
	this->vertices[index].angle   = angle;
	this->vertices[index].colour     = colour;
	this->vertices[index].block   = 0;
	this->quadBuffer->FillQuads((const QuadDesc *)this->vertices, 1, sizeof(FlareVertex));
}

// Address: 0x000450E0
// Status: matching
// Writes the quad `index` of billboardQuads as two triangles: the corners are the position plus size
// times the four vectors in axes.
void CLensFlare::WriteQuad(int index, D3DVECTOR * position, D3DCOLOR colour, float size, float * axes) {
	FlareQuadVertex * v = &this->billboardQuads[index * 6];
	v->position.x = size * axes[6] + position->x;
	v->position.y = size * axes[7] + position->y;
	v->position.z = size * axes[8] + position->z;
	v->colour = colour;
	v->u      = 0.0f;
	v->v      = 1.0f;
	v++;
	v->position.x = size * axes[9] + position->x;
	v->position.y = size * axes[10] + position->y;
	v->position.z = size * axes[11] + position->z;
	v->colour = colour;
	v->u      = 1.0f;
	v->v      = 1.0f;
	v++;
	v->position.x = size * axes[0] + position->x;
	v->position.y = size * axes[1] + position->y;
	v->position.z = size * axes[2] + position->z;
	v->colour = colour;
	v->u      = 0.0f;
	v->v      = 0.0f;
	v++;
	*v = this->billboardQuads[index * 6 + 2];
	v++;
	*v = this->billboardQuads[index * 6 + 1];
	v++;
	v->position.x = size * axes[3] + position->x;
	v->position.y = size * axes[4] + position->y;
	v->position.z = size * axes[5] + position->z;
	v->colour = colour;
	v->u      = 1.0f;
	v->v      = 0.0f;
}

// Address: 0x00045220
// Status: matching
// Drawing style 0, the only one in use: the sun as one point sprite per layer; with fixedView one sprite at
// sunPosition from the camera.
void CLensFlare::DrawPointSprites() {
	D3DCOLOR  colour1;
	D3DCOLOR  colour2;
	D3DVECTOR position;
	if (!this->fixedView) {
		IdentityMatrix();
		ComputeFlareColours(&colour1, &colour2);
		g_pMGameGLInterface->UnprojectFromScreen(&position.x, this->projected, 10.0f);
		if ((this->layers & LAYER_SUN) && (this->state == STATE_FADES_OUT || this->state == STATE_FADES_IN || this->state == STATE_VISIBLE)) {
			DrawPoint(0, &position, colour1, 9.0f, 0);
			if (g_texIndexPerStage[0] != g_textureSlots.getTexIndex((UINT)this->layer1Texture)) {
				g_texIndexPerStage[0] = g_textureSlots.getTexIndex((UINT)this->layer1Texture);
				g_pMGameGLInterface->setTextureByIndex(0, g_textureSlots.getTexIndex((UINT)this->layer1Texture));
			}
			this->quadBuffer->DrawQuads(1);
		}
		if ((this->layers & LAYER_BEHIND) && (this->state == STATE_FADES_OUT || this->state == STATE_FADES_IN || this->state == STATE_HIDDEN)) {
			DrawPoint(0, &position, colour2, 9.0f, 0);
			if (g_texIndexPerStage[0] != g_textureSlots.getTexIndex((UINT)this->layer2Texture)) {
				g_texIndexPerStage[0] = g_textureSlots.getTexIndex((UINT)this->layer2Texture);
				g_pMGameGLInterface->setTextureByIndex(0, g_textureSlots.getTexIndex((UINT)this->layer2Texture));
			}
			this->quadBuffer->DrawQuads(1);
		}
	} else {
		PlayerCamera * camera = (PlayerCamera *)this->getParentAction();
		position = this->sunPosition;
		position.x += camera->finalEye.x;
		position.y += camera->finalEye.y;
		position.z += camera->finalEye.z;
		DrawPoint(0, &position, 0xFFFFFFFF, this->settings.size, 0);
		if (g_texIndexPerStage[0] != g_textureSlots.getTexIndex((UINT)this->layer1Texture)) {
			g_texIndexPerStage[0] = g_textureSlots.getTexIndex((UINT)this->layer1Texture);
			g_pMGameGLInterface->setTextureByIndex(0, g_textureSlots.getTexIndex((UINT)this->layer1Texture));
		}
		this->quadBuffer->DrawQuads(1);
	}
}

// Address: 0x00045450
// Status: matching
// Drawing style 1: the sun as a quad per layer that faces the camera.
void CLensFlare::DrawBillboardQuads() {
	void *    lock = NULL;
	float     m[16];
	D3DCOLOR  colour1;
	D3DCOLOR  colour2;
	D3DVECTOR screen;
	D3DVECTOR axes[4];
	D3DVECTOR center;
	IdentityMatrix();
	PushMatrix();
	LoadMatrix(this->viewMatrix);
	InverseMatrix();
	StoreMatrix(m);
	PopMatrix();
	axes[0].x = g_squareCorners[0].x * m[0] + g_squareCorners[0].y * m[4] + g_squareCorners[0].z * m[8];
	axes[0].y = g_squareCorners[0].x * m[1] + g_squareCorners[0].y * m[5] + g_squareCorners[0].z * m[9];
	axes[0].z = g_squareCorners[0].x * m[2] + g_squareCorners[0].y * m[6] + g_squareCorners[0].z * m[10];
	axes[1].x = g_squareCorners[1].x * m[0] + g_squareCorners[1].y * m[4] + g_squareCorners[1].z * m[8];
	axes[1].y = g_squareCorners[1].x * m[1] + g_squareCorners[1].y * m[5] + g_squareCorners[1].z * m[9];
	axes[1].z = g_squareCorners[1].x * m[2] + g_squareCorners[1].y * m[6] + g_squareCorners[1].z * m[10];
	axes[2].x = g_squareCorners[2].x * m[0] + g_squareCorners[2].y * m[4] + g_squareCorners[2].z * m[8];
	axes[2].y = g_squareCorners[2].x * m[1] + g_squareCorners[2].y * m[5] + g_squareCorners[2].z * m[9];
	axes[2].z = g_squareCorners[2].x * m[2] + g_squareCorners[2].y * m[6] + g_squareCorners[2].z * m[10];
	axes[3].x = g_squareCorners[3].x * m[0] + g_squareCorners[3].y * m[4] + g_squareCorners[3].z * m[8];
	axes[3].y = g_squareCorners[3].x * m[1] + g_squareCorners[3].y * m[5] + g_squareCorners[3].z * m[9];
	axes[3].z = g_squareCorners[3].x * m[2] + g_squareCorners[3].y * m[6] + g_squareCorners[3].z * m[10];
	screen = g_squareCorners[3];
	ComputeFlareColours(&colour1, &colour2);
	g_pMGameGLInterface->UnprojectFromScreen(&screen.x, this->projected, 10.0f);
	PushMatrix();
	LoadMatrix(m);
	TransformVertex(&center.x, &screen.x);
	PopMatrix();
	if (this->state == STATE_FADES_OUT || this->state == STATE_FADES_IN || this->state == STATE_VISIBLE) {
		WriteQuad(0, &center, colour1, this->settings.size, &axes[0].x);
		if (g_texIndexPerStage[0] != g_textureSlots.getTexIndex((UINT)this->layer1Texture)) {
			g_texIndexPerStage[0] = g_textureSlots.getTexIndex((UINT)this->layer1Texture);
			g_pMGameGLInterface->setTextureByIndex(0, g_textureSlots.getTexIndex((UINT)this->layer1Texture));
		}
		this->billboardVertices->LockVertices((BYTE * *)&lock, 0);
		*(FlareQuad *)lock = *(FlareQuad *)this->billboardQuads;
		this->billboardVertices->UnlockVertices();
		g_pMGameGLInterface->setWorldTransform(0, (D3DMATRIX *)-1);
		g_pMGameGLInterface->SetVertexShader(D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1, 0x18);
		g_pMGameGLInterface->setMaterial(7);
		this->billboardVertices->SelectVertexShader();
		this->billboardVertices->SetStreamSource(0);
		this->billboardVertices->DrawTriangleList(2);
	}
	if (this->state == STATE_FADES_OUT || this->state == STATE_FADES_IN || this->state == STATE_HIDDEN) {
		WriteQuad(0, &center, colour2, 15.0f, &axes[0].x);
		if (g_texIndexPerStage[0] != g_textureSlots.getTexIndex((UINT)this->layer2Texture)) {
			g_texIndexPerStage[0] = g_textureSlots.getTexIndex((UINT)this->layer2Texture);
			g_pMGameGLInterface->setTextureByIndex(0, g_textureSlots.getTexIndex((UINT)this->layer2Texture));
		}
		this->billboardVertices->LockVertices((BYTE * *)&lock, 0);
		*(FlareQuad *)lock = *(FlareQuad *)this->billboardQuads;
		this->billboardVertices->UnlockVertices();
		g_pMGameGLInterface->setWorldTransform(0, (D3DMATRIX *)-1);
		g_pMGameGLInterface->SetVertexShader(D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1, 0x18);
		g_pMGameGLInterface->setMaterial(7);
		this->billboardVertices->SelectVertexShader();
		this->billboardVertices->SetStreamSource(0);
		this->billboardVertices->DrawTriangleList(2);
	}
}

// Address: 0x00045910
// Status: matching
// Drawing style 2: the sun as the model sunModel, turned to face the camera.
void CLensFlare::DrawSunModel() {
	D3DCOLOR  colour2;
	D3DCOLOR  colour1;
	D3DVECTOR scale;
	D3DVECTOR screen;
	D3DVECTOR center;
	float     rotation[16];
	float     view[16];
	g_lpActMan->GetAction(eACTID_FILEMANAGER);
	scale.x = 9.0f;
	scale.y = 9.0f;
	scale.z = 9.0f;
	PushMatrix();
	LoadMatrix(this->viewMatrix);
	InverseMatrix();
	StoreMatrix(view);
	StoreMatrix(rotation);
	PopMatrix();
	rotation[12] = 0.0f;
	rotation[13] = 0.0f;
	rotation[14] = 0.0f;
	ComputeFlareColours(&colour1, &colour2);
	g_pMGameGLInterface->SetMaterialPart(this->sunModel->meshes->parts->texture, eMATERIALPART_AMBIENT, 0);
	g_pMGameGLInterface->SetMaterialPart(this->sunModel->meshes->parts->texture, eMATERIALPART_EMISSIVE, 0xFFFFFF);
	SET_MODEL_FLAG(this->sunModel, eMODELFLAG_CULLED, FALSE);
	g_pMGameGLInterface->SetMaterialPart(this->sunModel->meshes->parts->texture, eMATERIALPART_AMBIENT, 0);
	g_pMGameGLInterface->SetMaterialPart(this->sunModel->meshes->parts->texture, eMATERIALPART_EMISSIVE, 0xFFFFFF);
	SET_MODEL_FLAG(this->sunModel, eMODELFLAG_CULLED, FALSE);
	g_pMGameGLInterface->SetMaterialPart(this->sunModel->meshes->parts->texture, eMATERIALPART_DIFFUSE, colour1);
	g_pMGameGLInterface->SetMaterialPart(this->sunModel->meshes->parts->texture, eMATERIALPART_DIFFUSE, colour2);
	g_pMGameGLInterface->UnprojectFromScreen(&screen.x, this->projected, 10.0f);
	PushMatrix();
	LoadMatrix(view);
	TransformVertex(&center.x, &screen.x);
	PopMatrix();
	PushMatrix();
	float dx = this->sunPosition.x - this->cameraPosition.x;
	float dy = this->sunPosition.y - this->cameraPosition.y;
	float dz = this->sunPosition.z - this->cameraPosition.z;
	FSqrt(dx * dx + dy * dy + dz * dz);
	TranslateCoord(&this->modelPosition.x);
	MultiMatrix(rotation);
	ScaleCoord(&scale.x);
	if (this->state == STATE_FADES_OUT || this->state == STATE_FADES_IN || this->state == STATE_VISIBLE) {
		this->sunModel->Draw(0, 0);
	}
	if (this->state == STATE_FADES_OUT || this->state == STATE_FADES_IN || this->state == STATE_HIDDEN) {
		this->sunModel->Draw(0, 0);
	}
	PopMatrix();
}

// Address: 0x00045B70
// Status: matching
// Draws the three flare elements along the line from the sun through the middle of the screen, larger or
// smaller and with more or less alpha by how near the sun is to that middle.
void CLensFlare::DrawElements() {
	int i;
	for (i = 0; i < 2; i++) {
		this->elements[i] = g_flareElements[i];
	}
	this->elements[2] = g_flareElements[2];
	if (g_texIndexPerStage[0] != g_textureSlots.getTexIndex((UINT)this->layer2Texture)) {
		g_texIndexPerStage[0] = g_textureSlots.getTexIndex((UINT)this->layer2Texture);
		g_pMGameGLInterface->setTextureByIndex(0, g_textureSlots.getTexIndex((UINT)this->layer2Texture));
	}
	for (i = 0; i < 3; i++) {
		float     screen[2];
		D3DVECTOR position;
		screen[0] = this->elements[i].scale * this->screenOffsetX + 320.0f;
		screen[1] = this->elements[i].scale * this->screenOffsetY + 240.0f;
		g_pMGameGLInterface->UnprojectFromScreen(&position.x, screen, 10.0f);
		float t = (1.0f - this->viewCos) / (1.0f - this->cosFadeStart);
		if (t > 1.0f) {
			t = 1.0f;
		}
		D3DCOLOR colour = ((((((int)Interpolate(t, (float)((this->elements[i].colourCentre >> 24) & 0xFF), (float)((this->elements[i].colourEdge >> 24) & 0xFF)) << 8)
		                  | (int)Interpolate(t, (float)((this->elements[i].colourCentre >> 16) & 0xFF), (float)((this->elements[i].colourEdge >> 16) & 0xFF))) << 8)
		                  | (int)Interpolate(t, (float)((this->elements[i].colourCentre >> 8) & 0xFF), (float)((this->elements[i].colourEdge >> 8) & 0xFF))) << 8)
		                  | (int)Interpolate(t, (float)(int)(this->elements[i].colourCentre & 0xFF), (float)(int)(this->elements[i].colourEdge & 0xFF));
		DrawPoint(0, &position, colour, Interpolate(t, this->elements[i].sizeCentre, this->elements[i].sizeEdge), 0);
		this->quadBuffer->BeginQuads();
		this->quadBuffer->FillQuads((const QuadDesc *)this->vertices, 1, sizeof(FlareVertex));
		this->quadBuffer->EndQuads();
		this->quadBuffer->DrawQuads(1);
	}
}

// Address: 0x00045DB0
// Status: matching
void CLensFlare::Exec1Event() {
	if (this->stageId == 100) {
		this->Exec1Default();
	}
}

// Address: 0x00045DC0
// Status: matching
// Projects the sun with the parent's camera and draws the flare with additive blending.
void CLensFlare::DrawListDefault(unsigned drawPass) {
	PlayerCamera * camera = (PlayerCamera *)this->getParentAction();
	if (drawPass == eDRAWPHASE_DEPTH1 || drawPass == eDRAWPHASE_DEPTH2 || drawPass == eDRAWPHASE_DEPTH3) {
		this->m_fZ = 9.0f;
		return;
	}
	if (!this->fixedView) {
		PushIdentityMatrix();
		LookAt(&camera->finalEye.x, &camera->finalTarget.x, camera->finalRoll);
		StoreMatrix(this->viewMatrix);
		PopMatrix();
		if (this->state == STATE_OFF) {
			return;
		}
		PushMatrix();
		LoadMatrix(this->viewMatrix);
		TransformVertex(&this->sunViewPosition.x, &this->sunPosition.x);
		PopMatrix();
		g_pMGameGLInterface->ProjectToScreen(this->projected, &this->sunViewPosition);
		this->screenOffsetX = this->projected[0] - 320.0f;
		this->screenOffsetY = this->projected[1] - 240.0f;
	}
	if (g_alphaBlendEnabled != TRUE) {
		g_alphaBlendEnabled = TRUE;
		g_pMGameGLInterface->setAlphaBlendEnabled(TRUE);
	}
	if (g_lighting != FALSE) {
		g_lighting = FALSE;
		g_pMGameGLInterface->setLighting(FALSE);
	}
	if (g_texIndexPerStage[1] != -1) {
		g_texIndexPerStage[1] = -1;
		g_pMGameGLInterface->setTextureByIndex(1, -1);
	}
	g_pMGameGLInterface->SetDepthWriteEnable(FALSE);
	g_pMGameGLInterface->SetBlendFunc(D3DBLEND_SRCALPHA, D3DBLEND_ONE);
	PushMatrix();
	if (this->state != STATE_OFF || this->fixedView == TRUE) {
		switch (this->drawStyle) {
			case DRAW_POINTS:
				DrawPointSprites();
				break;
			case DRAW_QUADS:
				DrawBillboardQuads();
				break;
			case DRAW_MODEL:
				DrawSunModel();
				break;
		}
	}
	if (this->settings.drawElements && this->state != STATE_HIDDEN) {
		DrawElements();
	}
	PopMatrix();
	g_pMGameGLInterface->SetBlendFunc(D3DBLEND_SRCALPHA, D3DBLEND_INVSRCALPHA);
	g_pMGameGLInterface->SetDepthWriteEnable(TRUE);
}

// Address: 0x00045FB0
// Status: matching
// As DrawListDefault, with the camera of an event.
void CLensFlare::DrawListEvent(unsigned drawPass) {
	CEventCamera * camera = (CEventCamera *)this->getParentAction();
	if (drawPass == eDRAWPHASE_DEPTH1 || drawPass == eDRAWPHASE_DEPTH2 || drawPass == eDRAWPHASE_DEPTH3) {
		this->m_fZ = 9.0f;
		return;
	}
	if (!this->fixedView) {
		PushIdentityMatrix();
		LookAt(&camera->from.x, &camera->to.x, camera->roll);
		StoreMatrix(this->viewMatrix);
		PopMatrix();
		if (this->state == STATE_OFF) {
			return;
		}
		PushMatrix();
		LoadMatrix(this->viewMatrix);
		TransformVertex(&this->sunViewPosition.x, &this->sunPosition.x);
		PopMatrix();
		g_pMGameGLInterface->ProjectToScreen(this->projected, &this->sunViewPosition);
		this->screenOffsetX = this->projected[0] - 320.0f;
		this->screenOffsetY = this->projected[1] - 240.0f;
		if (g_alphaBlendEnabled != TRUE) {
			g_alphaBlendEnabled = TRUE;
			g_pMGameGLInterface->setAlphaBlendEnabled(TRUE);
		}
		if (g_lighting != FALSE) {
			g_lighting = FALSE;
			g_pMGameGLInterface->setLighting(FALSE);
		}
	}
	if (g_texIndexPerStage[1] != -1) {
		g_texIndexPerStage[1] = -1;
		g_pMGameGLInterface->setTextureByIndex(1, -1);
	}
	g_pMGameGLInterface->SetDepthWriteEnable(FALSE);
	g_pMGameGLInterface->SetBlendFunc(D3DBLEND_SRCALPHA, D3DBLEND_ONE);
	PushMatrix();
	if (this->state != STATE_OFF) {
		switch (this->drawStyle) {
			case DRAW_POINTS:
				DrawPointSprites();
				break;
			case DRAW_QUADS:
				DrawBillboardQuads();
				break;
			case DRAW_MODEL:
				DrawSunModel();
				break;
		}
	}
	if (this->settings.drawElements && this->state != STATE_HIDDEN) {
		DrawElements();
	}
	PopMatrix();
	g_pMGameGLInterface->SetBlendFunc(D3DBLEND_SRCALPHA, D3DBLEND_INVSRCALPHA);
	g_pMGameGLInterface->SetDepthWriteEnable(TRUE);
}

// Address: 0x000461A0
// Status: matching
// a defect: runs the frame where it should draw, so there is no flare in these two states
void CLensFlare::DrawListFreezeCam(unsigned drawPass) {
	this->Exec0Default();
}

// Address: 0x000461B0
// Status: matching
// Makes the sun flare for the stages that have one, when the mission flags allow it.
CSunFlareSpawner::CSunFlareSpawner(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, DWORD unused) :
	CActBase(lpParent, ActID, ActFlag) {
	DWORD stageIdMinor = 0;
	DWORD stageIdMajor = 0;
	CMission * mssn = (CMission *)g_lpActMan->GetAction(eACTID_MISSION);
	if (getMissionFlags5Inverted() & eMISSIONEFFECT_LENSFLARE) {
		if (mssn != NULL) {
			stageIdMajor = (mssn->stageId >> 16) & 0xFFFF;
			stageIdMinor = mssn->stageId & 0xFFFF;
		}
		switch (stageIdMajor) {
			case 0:
			case 1:
				new CLensFlare(this->getParentAction(), eACTID_NOTINDEXED, (eACTFLAG)(eACTFLAG_SORTED1 | eACTFLAG_SORTED2), stageIdMajor, 0, NULL, 3, FALSE);
				break;
			case 2:
				if (stageIdMinor == 1 || stageIdMinor == 3) {
					break;
				}
				new CLensFlare(this->getParentAction(), eACTID_NOTINDEXED, (eACTFLAG)(eACTFLAG_SORTED1 | eACTFLAG_SORTED2), 2, 0, NULL, 3, FALSE);
				break;
			case 3:
				break;
			case 4:
				if (stageIdMinor != 2) {
					break;
				}
				new CLensFlare(this->getParentAction(), eACTID_NOTINDEXED, (eACTFLAG)(eACTFLAG_SORTED1 | eACTFLAG_SORTED2), 4, 1, &g_sunPositions[4], 3, TRUE);
				break;
		}
	}
}

inline void CLensFlare::DrawListUncoveredPause(unsigned drawPass) {
	this->Exec0Default();
}

// Address: 0x00046310
// Status: matching
CSunFlareSpawner::~CSunFlareSpawner() {
}

// Address: 0x00046650
// Status: matching
// CSunFlareSpawner::`scalar_deleting_destructor', generated with the vtable.

