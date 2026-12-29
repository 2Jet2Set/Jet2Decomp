/* JSRF Decompilation: JSRF/Stage/CPlacedBarricade.cpp
CPlacedBarricade, a barricade of three parts, and the function that makes one per placement.
*/

#include "CPlacedBarricade.hpp"
#include "../Files/Files.hpp"
#include "../Core/KeyframeAnimation.hpp"
#include "../Mission/MissionObjectManager.hpp"

// Address: 0x000DB3E0
// Status: matching
CPlacedBarricade::CPlacedBarricade(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, PlacementRecord * placement)
	: CActBase(lpParent, ActID, Flags) {
	this->position = placement->position;
	this->angles = placement->angles;
	EnemyFile * file = (EnemyFile *)FileGet(eFILETYPE_ENEMY, eENEMY_BARRICADE, 0, 0);
	this->model1 = file->models[1];
	this->model2 = file->models[2];
	this->model3 = file->models[3];
	this->model1->stage1Key = 0x299D7657;
	this->animation = file->animations[1];
	this->frame = (float)floor(g_missionPlayer->random->get() * (int)this->animation->frames);
	PushMatrix();
	TranslateCoord(&this->position);
	RotateCoord(&this->angles.x, 0);
	this->objectCollision.collision = g_collisionManager.MakeObject(file->collisions[1], -1);
	PopMatrix();
	this->light = g_lightStack.LightValue(&this->position, -1);
}

// Address: 0x000DB520
// Status: matching
CPlacedBarricade::~CPlacedBarricade() {
	if (this->objectCollision.collision != NULL) {
		g_collisionManager.RemoveObject(this->objectCollision.collision);
	}
}

// Address: 0x000DB580
// Status: matching
void CPlacedBarricade::Exec0Default() {
	g_collisionManager.registerObjectCollisions(&this->objectCollision);
	AdvanceMotionFrame(this->animation, &this->frame, 0.5f, FALSE);
}

// Address: 0x000DB5B0
// Status: matching
void CPlacedBarricade::DrawListDefault(unsigned phase) {
	TranslateCoord(&this->position);
	switch (phase) {
	case eDRAWPHASE_SORTED1:
		RotateCoord(&this->angles.x, 0);
		this->model1->stage1VOffset = this->light;
		this->model1->Draw(0, 0);
		break;
	case eDRAWPHASE_DEPTH1: {
		D3DVECTOR4 vertex;
		TransformVertex((D3DVECTOR *)&vertex, NULL);
		this->m_fZ = vertex.z;
		break;
	}
	case eDRAWPHASE_SORTED3:
		RotateCoord(&this->angles.x, 0);
		this->model3->Draw(this->animation, this->frame);
		break;
	case eDRAWPHASE_SHADOWINCR2:
	case eDRAWPHASE_SHADOWDECR2:
		RotateCoord(&this->angles.x, 0);
		this->model2->Draw(0, 0);
		break;
	}
}

// Address: 0x000DB690
// Status: matching
void CPlacedBarricade::DrawListFreezeCam(unsigned phase) {
	TranslateCoord(&this->position);
	switch (phase) {
	case eDRAWPHASE_SORTED1:
		RotateCoord(&this->angles.x, 0);
		this->model1->stage1VOffset = this->light;
		this->model1->Draw(0, 0);
		break;
	case eDRAWPHASE_DEPTH1: {
		D3DVECTOR4 vertex;
		TransformVertex((D3DVECTOR *)&vertex, NULL);
		this->m_fZ = vertex.z;
		break;
	}
	case eDRAWPHASE_SORTED3:
		AdvanceMotionFrame(this->animation, &this->frame, 0.5f, FALSE);
		RotateCoord(&this->angles.x, 0);
		this->model3->Draw(this->animation, this->frame);
		break;
	case eDRAWPHASE_SHADOWINCR2:
	case eDRAWPHASE_SHADOWDECR2:
		RotateCoord(&this->angles.x, 0);
		this->model2->Draw(0, 0);
		break;
	}
}

// Address: 0x000DB780
// Status: matching
// Makes a barricade for each placement.
void __cdecl MakePlacedBarricade(CActBase * parent, PlacementList * param) {
	UINT i;
	PlacementRecord * placement = param->placements;
	for (i = 0; i < param->count; i++, placement++) {
		new CPlacedBarricade(parent, (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONOBJECT_MIN, eACTID_MISSIONOBJECT_MAX), (eACTFLAG)(eACTFLAG_SORTED1 | eACTFLAG_SORTED3 | eACTFLAG_SHADOW2), placement);
	}
}

// Address: 0x000DB820
// Status: matching
// CPlacedBarricade::`scalar_deleting_destructor', generated with the vtable.
