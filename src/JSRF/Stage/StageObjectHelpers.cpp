/* JSRF Decompilation: JSRF/Stage/StageObjectHelpers.cpp
What the stage objects share: the test of a hit, the visibility and fade of a model, walks over its meshes,
sounds and draw modes. SpawnStageObject makes the kinds that have an action each, MakeStageObjects those that
make a whole list in one.
*/

#include <string.h>
#include "StageObjectHelpers.hpp"
#include "CStageObjectManager.hpp" // MakeUnusedObject, AddSoundSource, QueueStageSound
#include "CMotionStageObject.hpp" // CMotionStageObject
#include "CStageHitObject.hpp" // CStageHitObject
#include "CAnimatedStageObject.hpp" // CAnimatedStageObject
#include "CStageChildObject.hpp" // CStageChildObject
#include "../Actor/CSwingDoors.hpp" // CSwingDoors
#include "CStageParentObject.hpp" // CStageParentObject
#include "CClothStageObject.hpp" // CClothStageObject
#include "../Sound/TrtSoundXbox.hpp"
#include "../Core/CTextureSlots.hpp"
#include "../../MUSASHI/MMath.hpp"

// Address: 0x000B99D0
// Status: matching
// Adds a turn to an angle; 0x10000 is a full turn.
int AddTurn(int angle, int delta) {
	return (angle + delta) & 0xFFFF;
}

// Address: 0x000B99E0
// Status: matching
// Makes a hit record of the first contact with a player or an enemy, if that comes from ahead and is stronger
// than 0.5. Returns whether there is one; without one the record is zero.
int CharacterHitFromContacts(ColliderResult * * results, CharacterHitInfo * out) {
	int hit = 0;
	memset(out, 0, sizeof(*out));
	ColliderResult * contact = *results;
	float forward[3] = {0.0f, 0.0f, -1.0f};
	D3DVECTOR left;
	D3DVECTOR right;
	while (contact != NULL) {
		if (contact->otherType == eCOLLIDERTYPE_PLAYER || contact->otherType == eCOLLIDERTYPE_ENEMY) {
			float strength = vNorm(&contact->otherVelocity);
			if (strength > 0.5f) {
				// the brackets here and at offCentre stay: without them it compiles differently
				int angle = ATan(-(contact->otherVelocity.x), -(contact->otherVelocity.z));
				PushMatrix();
				IdentityMatrix();
				RotateY(angle - 0x4000);
				TransformVertex(&left.x, forward);
				RotateY(0x8000);
				TransformVertex(&right.x, forward);
				PopMatrix();
				float side[2];
				side[0] = left.z * -contact->normal.x - left.x * -contact->normal.z;
				side[1] = right.x * -contact->normal.z - right.z * -contact->normal.x;
				if (side[0] > 0.0f && side[1] > 0.0f) {
					out->normal.x = contact->normal.x;
					out->normal.y = contact->normal.y;
					out->normal.z = contact->normal.z;
					out->direction.x = contact->otherVelocity.x;
					out->direction.y = contact->otherVelocity.y;
					out->direction.z = contact->otherVelocity.z;
					out->angle = angle;
					out->strength = strength;
					out->offCentre = (out->normal.x * out->direction.z) - (out->direction.x * out->normal.z);
					hit = 1;
				}
			}
			break;
		}
		contact = contact->next;
	}
	return hit;
}

// Address: 0x000B9B50
// Status: matching
// Whether a model is in sight, an eMODELVISIBILITY: full up to 400 units, fading up to 500. *out gets its depth.
int GetModelVisibility(CModel * model, float * out) {
	ModelMesh * mesh = model->wholeMesh;
	D3DVECTOR4 sphere;
	if (mesh != NULL || (mesh = model->meshes) != NULL) {
		sphere = mesh->sphere;
	}
	TransformVertex(&sphere.x, &sphere.x);
	*out = sphere.z;
	if (g_pMGameGLInterface->SphereVisibility(&sphere)) {
		if (*out <= 400.0f) {
			return eMODELVISIBILITY_FULL;
		}
		if (*out < 500.0f) {
			return eMODELVISIBILITY_FADES;
		}
		if (*out > 500.0f) {   // at exactly 500 units the model counts as hidden
			return eMODELVISIBILITY_FAR;
		}
		*out = FAbs(*out);
	}
	return eMODELVISIBILITY_HIDDEN;
}

// Address: 0x000B9C20
// Status: matching
// The mesh *index steps into the tree, children ahead of siblings; NULL when the tree has fewer.
ModelMesh * NthMesh(ModelMesh * mesh, int * index) {
	if (*index == 0) {
		return mesh;
	}
	(*index)--;
	ModelMesh * found;
	if (mesh->child != NULL) {
		found = NthMesh(mesh->child, index);
		if (found != NULL) {
			return found;
		}
	}
	if (mesh->sibling != NULL) {
		found = NthMesh(mesh->sibling, index);
		if (found != NULL) {
			return found;
		}
	}
	return NULL;
}

// Address: 0x000B9C70
// Status: matching
// The opacity of a model at a depth: 1 up to 400 units, 0 from 500.
float DepthFade(float value) {
	float fade = 1.0f - (value - 400.0f) * 0.01f;
	if (fade > 1.0f) {
		return 1.0f;
	}
	if (fade < 0.0f) {
		fade = 0.0f;
	}
	return fade;
}

// Address: 0x000B9CC0
// Status: matching
void SetMeshPartColour(ModelMesh * mesh, DWORD materialData) {
	do {
		UINT i = 0;
		ModelMeshPart * part = mesh->parts;
		for (; i < mesh->partCount; i++, part++) {
			g_pMGameGLInterface->SetMaterialPart(part->texture, eMATERIALPART_DIFFUSE, materialData);
		}
		if (mesh->child != NULL) {
			SetMeshPartColour(mesh->child, materialData);
		}
		mesh = mesh->sibling;
	} while (mesh != NULL);
}

// Address: 0x000B9D20
// Status: matching
// The nearest contact, in *out, NULL for none: the stage's, where a floor goes ahead,
// or an object's that is nearer still. Returns 1 for an object's.
int PickContact(SegmentHits * list, void * * out) {
	float flaggedDistance = -1.0f;
	int flagged = 0;
	int object = 0;
	float nearest = -1.0f;
	*out = NULL;
	if (list->stageCnt > 0) {
		UINT flags = list->stage[0].flags;
		if ((flags & eSURFACE_FLOOR) || (flags & eSURFACE_FLOOR2)) {
			flaggedDistance = list->stage[0].distance;
		}
		if (flags & (eSURFACE_FLOOR | eSURFACE_FLOOR2)) {
			flagged = 1;
		}
		nearest = list->stage[0].distance;
		*out = (void *)&list->stage[0];
		for (UINT i = 0; i < list->stageCnt; i++) {
			if (list->stage[i].distance < nearest) {
				if (flagged == 1) {
					if (!(list->stage[i].flags & eSURFACE_FLOOR) && !(list->stage[i].flags & eSURFACE_FLOOR2)) {
						continue;
					}
					flaggedDistance = list->stage[i].distance;
				}
				nearest = list->stage[i].distance;
				*out = (void *)&list->stage[i];
				if ((list->stage[i].flags & eSURFACE_FLOOR) || (list->stage[i].flags & eSURFACE_FLOOR2)) {
					flaggedDistance = list->stage[i].distance;
					flagged = 1;
				}
			} else if ((list->stage[i].flags & eSURFACE_FLOOR2) || (list->stage[i].flags & eSURFACE_FLOOR)) {
				if (flaggedDistance > list->stage[i].distance || flaggedDistance == -1.0f) {
					flaggedDistance = list->stage[i].distance;
					*out = (void *)&list->stage[i];
					flagged = 1;
				}
			}
		}
	}
	if (list->objectCnt > 0) {
		if (nearest < 0.0f) {
			object = 1;
			nearest = list->object[0].distance;
			*out = (void *)&list->object[0];
		}
		for (UINT i = 0; i < list->objectCnt; i++) {
			if (list->object[i].distance < nearest) {
				object = 1;
				nearest = list->object[i].distance;
				*out = (void *)&list->object[i];
			}
		}
	}
	return object;
}

// Address: 0x000B9E70
// Status: matching
// Makes the action, effect or sound of one spawn record, by its kind. The last two arguments are not used.
eACTID SpawnStageObject(CActBase * parent, StageObjectSpawn * spawn, int stageID, int reserved1, int reserved2) {
	eACTID id = (eACTID)g_lpActMan->GetFreeActionID(eACTID_STAGEOBJECT_MIN, eACTID_STAGEOBJECT_MAX);
	// in this order: sorted by number, the cases compile differently
	switch (spawn->kind) {
	case eSTAGEOBJECT_MOTION:
		new CMotionStageObject(parent, id, (eACTFLAG)(eACTFLAG_SORTED1 | eACTFLAG_NOPORTALCOPY), &spawn->placement);
		break;
	case eSTAGEOBJECT_HIT:
		new CStageHitObject(parent, id, (eACTFLAG)(eACTFLAG_SORTED1 | eACTFLAG_NOPORTALCOPY), &spawn->placement);
		break;
	case eSTAGEOBJECT_HITEFFECT:
		new CStageHitEffect(parent, id, (eACTFLAG)(eACTFLAG_SORTED2 | eACTFLAG_NOPORTALCOPY), &spawn->placement);
		break;
	case eSTAGEOBJECT_KNOCKABLE:
		new CKnockableObject(parent, id, (eACTFLAG)(eACTFLAG_SORTED2 | eACTFLAG_NOPORTALCOPY), &spawn->placement);
		break;
	case eSTAGEOBJECT_ANIMATED:
		new CAnimatedStageObject(parent, id, (eACTFLAG)(eACTFLAG_SORTED2 | eACTFLAG_NOPORTALCOPY), &spawn->placement);
		break;
	case eSTAGEOBJECT_CHILD:
		new CStageChildObject(parent, id, (eACTFLAG)(eACTFLAG_SORTED1 | eACTFLAG_NOPORTALCOPY), &spawn->placement);
		break;
	case eSTAGEOBJECT_CAR:
		new CStageCarObject(parent, id, (eACTFLAG)(eACTFLAG_SORTED1 | eACTFLAG_NOPORTALCOPY), &spawn->placement, stageID, -1, -1);
		break;
	case eSTAGEOBJECT_SWINGDOORS:
		new CSwingDoors(parent, id, (eACTFLAG)(eACTFLAG_SORTED1 | eACTFLAG_NOPORTALCOPY), &spawn->placement);
		break;
	case eSTAGEOBJECT_PARENT:
		new CStageParentObject(parent, id, (eACTFLAG)(eACTFLAG_SORTED2 | eACTFLAG_NOPORTALCOPY), &spawn->placement);
		break;
	case eSTAGEOBJECT_EFFECT:
		MakeEffectOn(id, spawn->placement.id, (D3DVECTOR *)&spawn->placement, spawn->placement.angles);
		break;
	case eSTAGEOBJECT_UNUSED16:
		MakeUnusedObject(spawn->placement.id, (D3DVECTOR *)&spawn->placement);
		break;
	case eSTAGEOBJECT_CLOTH:
		new CClothStageObject(parent, id, (eACTFLAG)(eACTFLAG_SORTED1 | eACTFLAG_NOPORTALCOPY), &spawn->placement);
		break;
	case eSTAGEOBJECT_WATER:
		new CWaterStageObject(parent, id, (eACTFLAG)(eACTFLAG_SORTED2 | eACTFLAG_NOPORTALCOPY), &spawn->placement);
		break;
	case eSTAGEOBJECT_SOUNDSOURCE:
		AddSoundSource(spawn->placement.id, (D3DVECTOR *)&spawn->placement, spawn->placement.scale[0], spawn->placement.scale[1]);
		break;
	case eSTAGEOBJECT_SOUND:
		QueueStageSound(spawn->placement.id, (D3DVECTOR *)&spawn->placement);
		break;
	}
	return id;
}

// Address: 0x000BA290
// Status: matching
eACTID MakeStageObjects(CActBase * lpParent, UINT kind, void * placements, UINT count) {
	eACTID id = (eACTID)g_lpActMan->GetFreeActionID(eACTID_STAGEOBJECT_MIN, eACTID_STAGEOBJECT_MAX);
	switch (kind) {
	case eSTAGEOBJECT_FALLING:
		new CFallingStageObjects(lpParent, id, (eACTFLAG)(eACTFLAG_BLENDED1 | eACTFLAG_NOPORTALCOPY), (StageObjectPlacement *)placements, count);
		break;
	case eSTAGEOBJECT_SHATTERING:
		new CShatteringStageObjects(lpParent, id, (eACTFLAG)(eACTFLAG_BLENDED1 | eACTFLAG_NOPORTALCOPY), (StageObjectPlacement *)placements, count);
		break;
	case eSTAGEOBJECT_TUMBLING:
		new CTumblingStageObjects(lpParent, id, (eACTFLAG)(eACTFLAG_BLENDED1 | eACTFLAG_NOPORTALCOPY), (StageObjectPlacement *)placements, count);
		break;
	case eSTAGEOBJECT_MOTIONS:
		new CMotionStageObjects(lpParent, id, (eACTFLAG)(eACTFLAG_BLENDED1 | eACTFLAG_NOPORTALCOPY), (StageObjectPlacement *)placements, count);
		break;
	case eSTAGEOBJECT_SET:
		new CStageObjectSet(lpParent, id, (eACTFLAG)(eACTFLAG_BLENDED1 | eACTFLAG_NOPORTALCOPY), (StageObjectPlacement *)placements, count);
		break;
	case eSTAGEOBJECT_BOUNCING:
		new CBouncingStageObjects(lpParent, id, (eACTFLAG)(eACTFLAG_BLENDED1 | eACTFLAG_NOPORTALCOPY), (StageObjectPlacement *)placements, count);
		break;
	}
	return id;
}

// Address: 0x000BA4C0
// Status: matching
ModelMesh * FindNthMesh(ModelMesh * meshes, int index) {
	if (index == 0) {
		return meshes;
	}
	index--;
	ModelMesh * found;
	if (meshes->child != NULL) {
		found = NthMesh(meshes->child, &index);
		if (found != NULL) {
			return found;
		}
	}
	if (meshes->sibling != NULL) {
		found = NthMesh(meshes->sibling, &index);
		if (found != NULL) {
			return found;
		}
	}
	return NULL;
}

// Address: 0x000BA510
// Status: matching
static UINT ModelBitsFile1(UINT value) {
	switch (value) {
	case 0x1E:
		return 0;
	case 0x1F:
	case 0x21:
	case 0x58:
	case 0x59:
	case 0x5A:
	case 0xAE:
	case 0xAF:
	case 0xC1:
	case 0xC2:
	case 0xC3:
		return eSTAGEOBJMODEL_STAGELIGHT | eSTAGEOBJMODEL_TOON | eSTAGEOBJMODEL_SKINNED;
	case 0x3F:
	case 0x5B:
		return eSTAGEOBJMODEL_STAGELIGHT | eSTAGEOBJMODEL_BYMATERIAL | eSTAGEOBJMODEL_SKINNED;
	case 0x93:
	case 0x94:
	case 0xB1:
	case 0xB2:
		return eSTAGEOBJMODEL_BYMATERIAL | eSTAGEOBJMODEL_SKINNED;
	case 0x42:
	case 0x44:
		return eSTAGEOBJMODEL_TEXTURE4 | eSTAGEOBJMODEL_BYMATERIAL;
	case 0x4F:
	case 0x50:
	case 0xAD:
		return eSTAGEOBJMODEL_STAGELIGHT | eSTAGEOBJMODEL_BYMATERIAL;
	case 0xBC:
	case 0xBD:
	case 0xBE:
		return eSTAGEOBJMODEL_NOSHADERS;
	}
	return eSTAGEOBJMODEL_STAGELIGHT | eSTAGEOBJMODEL_TOON;
}

// Address: 0x000BA620
// Status: matching
static UINT ModelBitsFile2(UINT value) {
	switch (value) {
	case 0x36:
		return 0;
	case 0x39:
	case 0x4B:
	case 0x4C:
	case 0x4D:
	case 0x4E:
	case 0x4F:
	case 0x50:
	case 0x56:
	case 0x57:
	case 0x58:
	case 0x59:
	case 0x5A:
	case 0x5B:
	case 0x5C:
	case 0x5D:
	case 0x5E:
	case 0x5F:
	case 0x60:
	case 0x61:
	case 0x62:
	case 0x63:
	case 0x64:
	case 0x65:
	case 0x66:
		return eSTAGEOBJMODEL_NOSHADERS;
	case 0x40:
	case 0x42:
	case 0x43:
	case 0x6B:
		return eSTAGEOBJMODEL_STAGELIGHT | eSTAGEOBJMODEL_BYMATERIAL;
	case 0x6:
	case 0x12:
	case 0x13:
	case 0x37:
	case 0x52:
	case 0x6A:
	case 0x78:
		return eSTAGEOBJMODEL_STAGELIGHT | eSTAGEOBJMODEL_TOON | eSTAGEOBJMODEL_SKINNED;
	case 0x6E:
		return eSTAGEOBJMODEL_STAGELIGHT | eSTAGEOBJMODEL_OUTLINED | eSTAGEOBJMODEL_OWNTRANSFORM | eSTAGEOBJMODEL_SKINNED;
	case 0x14:
	case 0x15:
	case 0x54:
	case 0x6C:
		return eSTAGEOBJMODEL_STAGELIGHT | eSTAGEOBJMODEL_BYMATERIAL | eSTAGEOBJMODEL_SKINNED;
	case 0x7D:
	case 0x7E:
		return eSTAGEOBJMODEL_BYMATERIAL | eSTAGEOBJMODEL_SKINNED;
	}
	return eSTAGEOBJMODEL_STAGELIGHT | eSTAGEOBJMODEL_TOON;
}

// Address: 0x000BA700
// Status: matching
static UINT ModelBitsFile3(UINT value) {
	switch (value) {
	case 0x37:
	case 0x38:
	case 0x3B:
	case 0x3C:
	case 0x3D:
		return 0;
	case 0x5:
	case 0x43:
	case 0x44:
	case 0x6F:
		return eSTAGEOBJMODEL_STAGELIGHT | eSTAGEOBJMODEL_TOON | eSTAGEOBJMODEL_SKINNED;
	case 0x0:
	case 0x2:
	case 0x4:
		return eSTAGEOBJMODEL_STAGELIGHT | eSTAGEOBJMODEL_BYMATERIAL | eSTAGEOBJMODEL_SKINNED;
	case 0x3:
	case 0xB:
	case 0x10:
		return eSTAGEOBJMODEL_BYMATERIAL;
	case 0x1:
	case 0x8:
	case 0xA:
	case 0xC:
	case 0x11:
	case 0x12:
	case 0x14:
	case 0x15:
	case 0x16:
	case 0x17:
	case 0x18:
	case 0x1A:
	case 0x1B:
	case 0x1D:
	case 0x1E:
	case 0x1F:
	case 0x20:
	case 0x21:
	case 0x22:
	case 0x23:
	case 0x35:
	case 0x36:
	case 0x39:
	case 0x3A:
	case 0x3E:
	case 0x3F:
	case 0x41:
	case 0x45:
	case 0x72:
	case 0x73:
	case 0x74:
	case 0x75:
	case 0x76:
	case 0x77:
	case 0x78:
	case 0x79:
	case 0x7A:
	case 0x8A:
	case 0x8B:
		return eSTAGEOBJMODEL_STAGELIGHT | eSTAGEOBJMODEL_BYMATERIAL;
	case 0x13:
	case 0x1C:
		return eSTAGEOBJMODEL_STAGELIGHT | eSTAGEOBJMODEL_NOSHADERS | eSTAGEOBJMODEL_BYMATERIAL;
	case 0x5B:
		return eSTAGEOBJMODEL_TEXTURE4 | eSTAGEOBJMODEL_BYMATERIAL;
	case 0x86:
	case 0x87:
	case 0x88:
	case 0x89:
		return eSTAGEOBJMODEL_NOSHADERS;
	}
	return eSTAGEOBJMODEL_STAGELIGHT | eSTAGEOBJMODEL_TOON;
}

// Address: 0x000BA800
// Status: matching
// Plays a sound of a stage object, numbered from its file and set, or moves the previous one while that still
// plays. There are only the files 0 to 3 and the sets 0 and 1; with others, group and base would be unset.
int PlayObjectSound(UINT fileIndex, int soundSet, int offset, D3DVECTOR * position, int previous) {
	UINT group;
	UINT base;
	switch (fileIndex) {
	case 0:
	case 2:
	case 4:
		group = 0x34;
		base = 0;
		break;
	case 1:
	case 3:
		group = 0x34;
		switch (soundSet) {
		case 0:
			base = 0;
			break;
		case 1:
			base = 0x1A;
			break;
		}
		break;
	}
	if (IsSoundPlaying(previous) == 0) {
		return playSound(group, base + offset, position);
	}
	SetSoundPosition3D(previous, position);
	return previous;
}

// Address: 0x000BA890
// Status: matching
int IsSortedModel(UINT modelKey) {
	switch (modelKey) {
	case 4:
	case 0x41E:
	case 0x42A:
	case 0x42B:
	case 0x43B:
	case 0x444:
	case 0x45C:
	case 0x45D:
	case 0x45E:
	case 0x45F:
	case 0x473:
	case 0x482:
	case 0x493:
	case 0x494:
	case 0x4B1:
	case 0x4B2:
	case 0x4B3:
	case 0x4BC:
	case 0x4BD:
	case 0x4BE:
	case 0x839:
	case 0x83A:
	case 0x83B:
	case 0x841:
	case 0x847:
	case 0x848:
	case 0x84B:
	case 0x84C:
	case 0x84D:
	case 0x84E:
	case 0x84F:
	case 0x850:
	case 0x856:
	case 0x857:
	case 0x858:
	case 0x859:
	case 0x85A:
	case 0x85B:
	case 0x85C:
	case 0x85D:
	case 0x85E:
	case 0x85F:
	case 0x860:
	case 0x861:
	case 0x862:
	case 0x863:
	case 0x864:
	case 0x865:
	case 0x866:
	case 0x87D:
	case 0x87E:
	case 0x886:
	case 0x887:
	case 0x888:
	case 0xC1D:
	case 0xC1E:
	case 0xC1F:
	case 0xC20:
	case 0xC21:
	case 0xC23:
	case 0xC45:
	case 0xC46:
	case 0xC5B:
	case 0xC85:
	case 0xC86:
	case 0xC87:
	case 0xC88:
	case 0xC89:
	case 0xC8B:
		return 1;
	default:
		return 0;
	}
}

// Address: 0x000BAA30
// Status: matching
// Sets up the model index of a stage object file by its bits, eSTAGEOBJMODEL.
void SetupStageObjectModel(StageObjFile * file, UINT index, ModelNode * nodes) {
	UINT bits;
	switch (file->fileNumber) {
	case 1:
		bits = ModelBitsFile1(index);
		break;
	case 2:
		bits = ModelBitsFile2(index);
		break;
	case 3:
		bits = ModelBitsFile3(index);
		break;
	case 4:
		bits = eSTAGEOBJMODEL_TOON | eSTAGEOBJMODEL_STAGELIGHT;
		break;
	default:
		if (index > 2 && index == 3) {
			bits = eSTAGEOBJMODEL_SKINNED | eSTAGEOBJMODEL_TOON | eSTAGEOBJMODEL_OUTLINED | eSTAGEOBJMODEL_STAGELIGHT;
		} else if (index <= 2) {
			bits = eSTAGEOBJMODEL_SKINNED | eSTAGEOBJMODEL_TOON | eSTAGEOBJMODEL_STAGELIGHT;
		} else {
			bits = eSTAGEOBJMODEL_TOON | eSTAGEOBJMODEL_STAGELIGHT;
		}
		break;
	}
	CModel * entry = file->models[index];
	if (bits & eSTAGEOBJMODEL_SKINNED) {
		SET_MODEL_FLAG(entry, eMODELFLAG_SKINNED, TRUE);
		if ((bits & eSTAGEOBJMODEL_OUTLINED) == 0) {
			entry->CreateShared(g_pMGameGLInterface, file->device, nodes);
		} else {
			entry->CreateSharedWithOutline(g_pMGameGLInterface, file->device, nodes);
		}
		if (bits & eSTAGEOBJMODEL_TOON) {
			entry->drawMode = eMODELDRAW_WHOLETOON;
			if ((bits & eSTAGEOBJMODEL_OWNTRANSFORM) == 0) {
				entry->stage1Transform.x = 0.25f;
				entry->stage1Transform.y = 0.25f;
				entry->stage1Transform.z = 0.0f;
				entry->stage1Transform.w = 0.0f;
			}
		} else {
			entry->drawMode = (bits & eSTAGEOBJMODEL_BYMATERIAL) ? eMODELDRAW_WHOLEBYMATERIAL : eMODELDRAW_WHOLE;
		}
	} else {
		UINT held = bits & eSTAGEOBJMODEL_BYMATERIAL;
		if (held == 0 && (bits & eSTAGEOBJMODEL_NOSHADERS) == 0) {
			SET_MODEL_FLAG(entry, eMODELFLAG_PLAINSHADERS, TRUE);
		}
		if ((bits & eSTAGEOBJMODEL_OUTLINED) == 0) {
			entry->CreateShared(g_pMGameGLInterface, file->device, nodes);
		} else {
			entry->CreateSharedWithOutline(g_pMGameGLInterface, file->device, nodes);
		}
		if (bits & eSTAGEOBJMODEL_TOON) {
			entry->drawMode = eMODELDRAW_TOON;
			if ((bits & eSTAGEOBJMODEL_OWNTRANSFORM) == 0) {
				entry->stage1Transform.x = 0.25f;
				entry->stage1Transform.y = 0.25f;
				entry->stage1Transform.z = 0.0f;
				entry->stage1Transform.w = 0.0f;
			}
		} else {
			entry->drawMode = held ? eMODELDRAW_BYMATERIAL : eMODELDRAW_PLAIN;
		}
	}
	if (bits & eSTAGEOBJMODEL_STAGELIGHT) {
		entry->stage1Key = TextureKeyForKind(eTEXTUREKIND_STAGE);
	} else if (bits & 0x400) {
		entry->stage1Key = TextureKeyForKind(eTEXTUREKIND_STAGE);
	} else if (bits & 0x200) {
		entry->stage1Key = TextureKeyForKind(eTEXTUREKIND_STAGE);
	} else if (bits & 0x100) {
		entry->stage1Key = TextureKeyForKind(eTEXTUREKIND_STAGE);
	} else if (bits & eSTAGEOBJMODEL_TEXTURE4) {
		entry->stage1Key = file->textures1[4];
	} else if (bits & eSTAGEOBJMODEL_TEXTURE5) {
		entry->stage1Key = file->textures1[5];
	} else if (bits & eSTAGEOBJMODEL_TEXTURE6) {
		entry->stage1Key = file->textures1[6];
	} else if (bits & eSTAGEOBJMODEL_TEXTURE7) {
		entry->stage1Key = file->textures1[7];
	} else if (!(bits & 0x8000) && (bits & eSTAGEOBJMODEL_OWNTRANSFORM)) {
		entry->stage1Key = TextureKeyForKind(eTEXTUREKIND_CHARACTER);
	}
}
