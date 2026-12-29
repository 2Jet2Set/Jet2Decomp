/* JSRF Decompilation: JSRF/Files/StageBin.cpp
StageBin, the loaded .bin of a stage, and CStageRegions, its regions.
*/

#include <string.h>
#include "../Mission/RacePathManager.hpp"
#include "../Hud/Timer.hpp"
#include "MotionFile.hpp"
#include "../../MUSASHI/MMatrix.hpp"
#include "../Stage/CStageRegions.hpp"
#include "../Core/CTextureSlots.hpp"
#include "../Core/KeyframeAnimation.hpp"

inline BOOL IsRegionVisible(CStageRegions * regions, int id) {
	if (id >= 0 && (regions->visible[id >> 5] & (1 << (id & 0x1F)))) {
		return TRUE;
	}
	return FALSE;
}

// Address: 0x0006A1B0
// Status: matching
// Whether every model set of the group is loaded.
BOOL StageBin::IsGroupLoaded(int group) {
	for (UINT i = this->fileBuf->modelSetStarts[group]; i < this->fileBuf->modelSetStarts[group + 1]; i++) {
		if (this->modelSets[i].list == NULL) {
			return FALSE;
		}
	}
	return TRUE;
}

// Address: 0x0006A1F0
// Status: matching
// Releases the model sets of a group; a model is freed with its last set.
void StageBin::ReleaseGroup(int group) {
	for (UINT i = this->fileBuf->modelSetStarts[group]; i < this->fileBuf->modelSetStarts[group + 1]; i++) {
		if (this->modelSets[i].list != NULL) {
			for (UINT j = 0; j < this->modelSets[i].list->count; j++) {
				UINT model = this->modelSets[i].list->models[j];
				this->models[model].refs--;
				if (this->models[model].refs <= 0) {
					if (this->models[model].partTextures != NULL) {
						delete[] this->models[model].partTextures;
					}
					this->models[model].partTextures = NULL;
					if (this->models[model].model != NULL) {
						delete this->models[model].model;
					}
					this->models[model].model = NULL;
				}
			}
			operator delete(this->modelSets[i].list);
			this->modelSets[i].list = NULL;
		}
		if (this->modelSets[i].handle != 0) {
			g_textureSlots.ReleaseTextureList(this->modelSets[i].handle);
			this->modelSets[i].handle = 0;
		}
	}
}

// Address: 0x0006A300
// Status: matching
// Keeps the motions of the backdrop (five per group).
void StageBin::KeepBackdropMotions(FileSection * file) {
	this->stageTBinBuf = file;
	FileSectionEntry * entry = &file->first;
	for (UINT i = 0; i < file->count; i++) {
		if (entry->size != 0) {
			FileSection * chunk = SECTION_DATA(FileSection, file, entry);
			FileSectionEntry * sub = &chunk->first;
			for (UINT k = 0; k < chunk->count; k++) {
				if (k >= 5) {
					break;
				}
				if (sub->size != 0) {
					Motion * data = SECTION_DATA(Motion, chunk, sub);
					RelocateMotion(data);
					this->backdropMotions[i][k] = data;
				}
				sub = NEXT_ENTRY(chunk, sub);
			}
		}
		entry = NEXT_ENTRY(file, entry);
	}
}

// Address: 0x0006A3C0
// Status: matching
// Loads the stage's extra models: the sections 0 to 19 in pairs (the part textures, then the models drawn
// with them), the sections 20 to 22 textures for g_textureSlots.
void StageBin::LoadExtraModels(FileSection * file) {
	FileSectionEntry * entry = &file->first;
	UINT k;
	for (UINT i = 0; i < file->count; i++) {
		if (i < 20) {
			UINT n = i >> 1;
			if (i & 1) {
				if (entry->size != 0) {
					FileSection * chunk = SECTION_DATA(FileSection, file, entry);
					FileSectionEntry * sub = &chunk->first;
					for (k = 0; k < chunk->count; k++) {
						if (k >= 5) {
							break;
						}
						if (sub->size != 0) {
							FileSection * data = SECTION_DATA(FileSection, chunk, sub);
							RelocateModel(data, (ModelNode *)&data->first);
							this->backdropModels[n][k] = new CModel;
							SET_MODEL_FLAG(this->backdropModels[n][k], eMODELFLAG_SKINNED, FALSE);
							SET_MODEL_FLAG(this->backdropModels[n][k], eMODELFLAG_CULLED, TRUE);
							this->backdropModels[n][k]->Create(g_pMGameGLInterface, g_drawFactory, (ModelNode *)&data->first);
							this->backdropModels[n][k]->partTextures = this->backdropPartTextures[n][k];
							this->backdropModels[n][k]->drawMode = eMODELDRAW_PLAIN;
						}
						sub = NEXT_ENTRY(chunk, sub);
					}
				}
			} else if (entry->size != 0) {
				FileSection * chunk = SECTION_DATA(FileSection, file, entry);
				FileSectionEntry * sub = &chunk->first;
				for (k = 0; k < chunk->count; k++) {
					if (k >= 5) {
						break;
					}
					if (sub->size != 0) {
						UINT * texture = (UINT *)operator new(sub->size);
						this->backdropPartTextures[n][k] = texture;
						memcpy(texture, SECTION_DATA(void, chunk, sub), sub->size);
					}
					sub = NEXT_ENTRY(chunk, sub);
				}
			}
		} else {
			switch (i) {
			case 22:
				if (entry->size != 0) {
					FileSection * chunk = SECTION_DATA(FileSection, file, entry);
					FileSectionEntry * sub = &chunk->first;
					for (k = 0; k < chunk->count; k++) {
						if (k >= 10) {
							break;
						}
						if (sub->size != 0) {
							this->stageLightHandles[k] = g_textureSlots.ParseTexture(SECTION_DATA(void, chunk, sub));
						}
						sub = NEXT_ENTRY(chunk, sub);
					}
				}
				break;
			case 21:
				if (entry->size != 0) {
					FileSection * chunk = SECTION_DATA(FileSection, file, entry);
					FileSectionEntry * sub = &chunk->first;
					for (k = 0; k < chunk->count; k++) {
						if (k >= 10) {
							break;
						}
						if (sub->size != 0) {
							BYTE * data = SECTION_DATA(BYTE, chunk, sub);
							this->characterLightHandles[k] = g_textureSlots.ParseTexture(data);
						}
						sub = NEXT_ENTRY(chunk, sub);
					}
				}
				break;
			case 20:
				if (entry->size != 0) {
					FileSection * chunk = SECTION_DATA(FileSection, file, entry);
					FileSectionEntry * sub = &chunk->first;
					for (k = 0; k < chunk->count; k++) {
						if (k >= 5) {
							break;
						}
						if (sub->size != 0) {
							BYTE * data = SECTION_DATA(BYTE, chunk, sub);
							this->extraTextures[this->extraTextureCount] = g_textureSlots.ParseTexture(data);
							this->extraTextureCount++;
						}
						sub = NEXT_ENTRY(chunk, sub);
					}
				}
				break;
			}
		}
		entry = NEXT_ENTRY(file, entry);
	}
}

// Address: 0x0006A710
// Status: matching
void StageBin::SetAnimGroup(int group) {
	this->animGroup = group;
}

// Address: 0x0006A720
// Status: matching
StageVisuals * StageBin::GetVisuals() {
	return this->fileVisuals;
}

// Address: 0x0006A730
// Status: matching
void StageBin::SetLightHandles() {
	for (UINT i = 0; i < 10; i++) {
		g_textureSlots.SetCharacterLightHandle(i, this->characterLightHandles[i]);
		g_textureSlots.SetStageLightHandle(i, this->stageLightHandles[i]);
	}
}

// Address: 0x0006A770
// Status: matching
void StageBin::AdvanceBackdropMotions() {
	for (UINT k = 0; k < 5; k++) {
		if (this->backdropMotions[this->animGroup][k] != NULL) {
			AdvanceMotionFrame(this->backdropMotions[this->animGroup][k], &this->backdropFrames[this->animGroup][k], g_backdropMotionIncrements[k], FALSE);
		}
	}
}

// Address: 0x0006A7C0
// Status: matching
// Draws the sorted objects (type 1) in order.
void StageBin::DrawSorted() {
	StageDraw * draw = this->drawList;
	if (g_lighting != FALSE) {
		g_lighting = FALSE;
		g_pMGameGLInterface->setLighting(FALSE);
	}
	if (g_specularEnable != TRUE) {
		g_specularEnable = TRUE;
		g_pMGameGLInterface->setSpecularEnable(TRUE);
	}
	for (; draw != NULL; draw = draw->next) {
		PushMatrix();
		MultiMatrix(&draw->object->matrix);
		if (this->models[draw->object->model].model != NULL) {
			if (g_lighting != this->models[draw->object->model].lighting) {
				g_lighting = this->models[draw->object->model].lighting;
				g_pMGameGLInterface->setLighting(this->models[draw->object->model].lighting);
			}
			this->models[draw->object->model].model->stage1VOffset = draw->object->stage1VOffset;
			this->models[draw->object->model].model->Draw(0, 0);
		}
		PopMatrix();
	}
	if (g_specularEnable != FALSE) {
		g_specularEnable = FALSE;
		g_pMGameGLInterface->setSpecularEnable(FALSE);
	}
}

// Address: 0x0006A8D0
// Status: matching
// One pass of a radix sort of the draw list on a byte of the key.
void StageBin::RadixPass(UINT shift) {
	int i;
	for (i = 0; i < 256; i++) {
		this->buckets[i] = NULL;
		this->bucketTails[i] = &this->buckets[i];
	}
	StageDraw * draw = this->drawList;
	while (draw != NULL) {
		UINT b = (draw->key >> shift) & 0xFF;
		*this->bucketTails[b] = draw;
		StageDraw * next = draw->next;
		draw->next = NULL;
		this->bucketTails[b] = &draw->next;
		draw = next;
	}
	this->drawList = NULL;
	this->drawTail = &this->drawList;
	for (i = 255; i >= 0; i--) {
		if (this->buckets[i] != NULL) {
			*this->drawTail = this->buckets[i];
			this->drawTail = this->bucketTails[i];
		}
	}
}

// Address: 0x0006A960
// Status: matching
void CStageRegions::SetVisuals(StageVisuals * visuals) {
	this->visuals = visuals;
}

// Address: 0x0006A970
// Status: matching
// Finds the region of position and marks the regions visible from it.
void CStageRegions::UpdateVisibleRegions(D3DVECTOR * position) {
	for (int b = 0; b < 8; b++) {
		this->visible[b] = 0;
	}
	if (this->visuals == NULL) {
		return;
	}
	for (UINT i = 0; i < this->visuals->count; i++) {
		if (IsInVolume(position, &this->visuals->regions[i].volume)) {
			UINT j;
			for (j = 0; j < this->visuals->regions[i].subCount; j++) {
				if (IsInVolume(position, &this->visuals->regions[i].subs[j])) {
					break;
				}
			}
			if (j < this->visuals->regions[i].subCount) {
				for (UINT k = 0; k < this->visuals->regions[i].visibleCount; k++) {
					UINT id = this->visuals->regions[i].visible[k];
					this->visible[id >> 5] |= 1 << (id & 0x1F);
				}
				return;
			}
		}
	}
}

// Turns an offset from base into a pointer
#define RELOCATE(type, field, base) ((field) = (type *)((BYTE *)(field) + (UINT)(base)))

// Address: 0x0006AAA0
// Status: matching
// The region containing position, trying hint first; -1 if none.
int CStageRegions::FindRegion(D3DVECTOR * position, int hint) {
	if (this->visuals != NULL) {
		UINT j;
		if (hint >= 0 && hint < (int)this->visuals->count &&
		    IsInVolume(position, &this->visuals->regions[hint].volume)) {
			for (j = 0; j < this->visuals->regions[hint].subCount; j++) {
				if (IsInVolume(position, &this->visuals->regions[hint].subs[j])) {
					break;
				}
			}
			if (j < this->visuals->regions[hint].subCount) {
				return hint;
			}
		}
		for (UINT i = 0; i < this->visuals->count; i++) {
			if (IsInVolume(position, &this->visuals->regions[i].volume)) {
				for (j = 0; j < this->visuals->regions[i].subCount; j++) {
					if (IsInVolume(position, &this->visuals->regions[i].subs[j])) {
						break;
					}
				}
				if (j < this->visuals->regions[i].subCount) {
					return i;
				}
			}
		}
	}
	return -1;
}

// Address: 0x0006AC10
// Status: matching
int CStageRegions::IsVisible(int region) {
	return IsRegionVisible(this, region);
}

// Address: 0x0006AC40
// Status: matching
// The light value of the region at position, from its light zones.
float CStageRegions::GetLightValue(D3DVECTOR * position, int hint) {
	int region = FindRegion(position, hint);
	if (region < 0) {
		return 0.0f;
	}
	float value = this->visuals->regions[region].value;
	for (UINT i = 0; i < this->visuals->regions[region].lightZoneCount; i++) {
		LightZone * zone = &this->visuals->regions[region].lightZones[i];
		float d = vDist(position, &zone->position);
		if (d < zone->inner) {
			value = zone->value;
			break;
		}
		if (d < zone->outer) {
			value = (zone->value2 - zone->value) * ((d - zone->inner) * zone->scale) + zone->value;
			break;
		}
	}
	return value;
}

// Address: 0x0006AD20
// Status: matching
// A colour from four floats (clamped to 0..1), the first in the top byte.
D3DCOLOR CStageRegions::PackColour(float * colour) {
	float c0 = colour[0];
	c0 = fmin(c0, 1.0f);
	c0 = fmax(c0, 0.0f);
	float c1 = colour[1];
	c1 = fmin(c1, 1.0f);
	c1 = fmax(c1, 0.0f);
	float c2 = colour[2];
	c2 = fmin(c2, 1.0f);
	c2 = fmax(c2, 0.0f);
	float c3 = colour[3];
	c3 = fmin(c3, 1.0f);
	c3 = fmax(c3, 0.0f);
	return ((((rint(c0 * 255.0f) << 8) | rint(c1 * 255.0f)) << 8 | rint(c2 * 255.0f)) << 8) | rint(c3 * 255.0f);
}

// Address: 0x0018AF10
// Status: matching
// Symbol: _$E1
// Address: 0x0018CAC0
// Status: matching
// Symbol: _$E2
CStageRegions g_stageRegions;

// Address: 0x0006BB80
// Status: matching
// CStageRegions::`scalar_deleting_destructor', with the empty destructor expanded in it. So the destructor is inline,
// and it stands outside the class: in it, this function would be the first of the object. It waited for a destructor
// that comes behind g_stageRegions, whose initializer has the first constructor; any place behind the global fits.
inline CStageRegions::~CStageRegions() {
}

// Address: 0x0006BBA0
// Status: matching
// The light settings at position: from its region, blended by the region's
// zones, or g_defaultLightSettings outside every region.
void CStageRegions::GetLightSettings(D3DVECTOR * position, LightSettings * out) {
	int region = FindRegion(position, -1);
	if (region < 0) {
		*out = g_defaultLightSettings;
		return;
	}
	UINT i;
	float colour[4];
	out->shadowSpecular1 = this->visuals->regions[region].shadowSpecular1;
	out->shadowSpecular2 = this->visuals->regions[region].shadowSpecular2;
	colour[0] = ((this->visuals->regions[region].colour >> 24) & 0xFF) * (1.0f / 255.0f);
	colour[1] = ((this->visuals->regions[region].colour >> 16) & 0xFF) * (1.0f / 255.0f);
	colour[2] = ((this->visuals->regions[region].colour >> 8) & 0xFF) * (1.0f / 255.0f);
	colour[3] = (this->visuals->regions[region].colour & 0xFF) * (1.0f / 255.0f);
	for (i = 0; i < this->visuals->regions[region].colourZoneCount; i++) {
		ColourZone * zone = &this->visuals->regions[region].colourZones[i];
		float d = vDist(position, &zone->position);
		if (d < zone->inner) {
			colour[0] = zone->inside[0];
			colour[1] = zone->inside[1];
			colour[2] = zone->inside[2];
			colour[3] = zone->inside[3];
			break;
		}
		if (d < zone->outer) {
			float t = (d - zone->inner) / (zone->outer - zone->inner);
			colour[0] = (zone->outside[0] - zone->inside[0]) * t + zone->inside[0];
			colour[1] = (zone->outside[1] - zone->inside[1]) * t + zone->inside[1];
			colour[2] = (zone->outside[2] - zone->inside[2]) * t + zone->inside[2];
			colour[3] = (zone->outside[3] - zone->inside[3]) * t + zone->inside[3];
			break;
		}
	}
	out->shadowColour1 = PackColour(colour);
	colour[0] = ((this->visuals->regions[region].colour2 >> 24) & 0xFF) * (1.0f / 255.0f);
	colour[1] = ((this->visuals->regions[region].colour2 >> 16) & 0xFF) * (1.0f / 255.0f);
	colour[2] = ((this->visuals->regions[region].colour2 >> 8) & 0xFF) * (1.0f / 255.0f);
	colour[3] = (this->visuals->regions[region].colour2 & 0xFF) * (1.0f / 255.0f);
	for (i = 0; i < this->visuals->regions[region].colourZoneCount2; i++) {
		ColourZone * zone = &this->visuals->regions[region].colourZones2[i];
		float d = vDist(position, &zone->position);
		if (d < zone->inner) {
			colour[0] = zone->inside[0];
			colour[1] = zone->inside[1];
			colour[2] = zone->inside[2];
			colour[3] = zone->inside[3];
			break;
		}
		if (d < zone->outer) {
			float t = (d - zone->inner) / (zone->outer - zone->inner);
			colour[0] = (zone->outside[0] - zone->inside[0]) * t + zone->inside[0];
			colour[1] = (zone->outside[1] - zone->inside[1]) * t + zone->inside[1];
			colour[2] = (zone->outside[2] - zone->inside[2]) * t + zone->inside[2];
			colour[3] = (zone->outside[3] - zone->inside[3]) * t + zone->inside[3];
			break;
		}
	}
	out->shadowColour2 = PackColour(colour);
	out->lightDirection2.x = this->visuals->regions[region].direction.x;
	out->lightDirection2.y = this->visuals->regions[region].direction.y;
	out->lightDirection2.z = this->visuals->regions[region].direction.z;
	for (i = 0; i < this->visuals->regions[region].directionZoneCount; i++) {
		DirectionZone * zone = &this->visuals->regions[region].directionZones[i];
		float d = vDist(position, &zone->position);
		if (d < zone->inner) {
			out->lightDirection2.x = zone->inside.x;
			out->lightDirection2.y = zone->inside.y;
			out->lightDirection2.z = zone->inside.z;
			break;
		}
		if (d < zone->outer) {
			float t = (d - zone->inner) / (zone->outer - zone->inner);
			out->lightDirection2.x = (zone->outside.x - zone->inside.x) * t + zone->inside.x;
			out->lightDirection2.y = (zone->outside.y - zone->inside.y) * t + zone->inside.y;
			out->lightDirection2.z = (zone->outside.z - zone->inside.z) * t + zone->inside.z;
			break;
		}
	}
	TransformNormal((D3DVECTOR *)&out->lightDirection2, (D3DVECTOR *)&out->lightDirection2);
	out->lightDirection1.x = this->visuals->regions[region].direction2.x;
	out->lightDirection1.y = this->visuals->regions[region].direction2.y;
	out->lightDirection1.z = this->visuals->regions[region].direction2.z;
	out->lightValue = this->visuals->regions[region].value;
	float light[3];
	float ambient[3];
	light[0] = ((this->visuals->regions[region].lightColour >> 16) & 0xFF) * (1.0f / 255.0f);
	light[1] = ((this->visuals->regions[region].lightColour >> 8) & 0xFF) * (1.0f / 255.0f);
	light[2] = (this->visuals->regions[region].lightColour & 0xFF) * (1.0f / 255.0f);
	ambient[0] = ((this->visuals->regions[region].ambient >> 16) & 0xFF) * (1.0f / 255.0f);
	ambient[1] = ((this->visuals->regions[region].ambient >> 8) & 0xFF) * (1.0f / 255.0f);
	ambient[2] = (this->visuals->regions[region].ambient & 0xFF) * (1.0f / 255.0f);
	for (i = 0; i < this->visuals->regions[region].lightZoneCount; i++) {
		LightZone * zone = &this->visuals->regions[region].lightZones[i];
		float d = vDist(position, &zone->position);
		if (d < zone->inner) {
			out->lightDirection1.x = zone->direction.x;
			out->lightDirection1.y = zone->direction.y;
			out->lightDirection1.z = zone->direction.z;
			out->lightValue = zone->value;
			light[0] = zone->colour[0];
			light[1] = zone->colour[1];
			light[2] = zone->colour[2];
			ambient[0] = zone->ambient[0];
			ambient[1] = zone->ambient[1];
			ambient[2] = zone->ambient[2];
			break;
		}
		if (d < zone->outer) {
			float t = (d - zone->inner) / (zone->outer - zone->inner);
			out->lightDirection1.x = (zone->direction2.x - zone->direction.x) * t + zone->direction.x;
			out->lightDirection1.y = (zone->direction2.y - zone->direction.y) * t + zone->direction.y;
			out->lightDirection1.z = (zone->direction2.z - zone->direction.z) * t + zone->direction.z;
			vNormalized((D3DVECTOR *)&out->lightDirection1, (D3DVECTOR *)&out->lightDirection1);
			out->lightValue = (zone->value2 - zone->value) * t + zone->value;
			light[0] = (zone->colour2[0] - zone->colour[0]) * t + zone->colour[0];
			light[1] = (zone->colour2[1] - zone->colour[1]) * t + zone->colour[1];
			light[2] = (zone->colour2[2] - zone->colour[2]) * t + zone->colour[2];
			ambient[0] = (zone->ambient2[0] - zone->ambient[0]) * t + zone->ambient[0];
			ambient[1] = (zone->ambient2[1] - zone->ambient[1]) * t + zone->ambient[1];
			ambient[2] = (zone->ambient2[2] - zone->ambient[2]) * t + zone->ambient[2];
			break;
		}
	}
	out->rotationDirection = out->lightDirection1;
	TransformNormal((D3DVECTOR *)&out->lightDirection1, (D3DVECTOR *)&out->lightDirection1);
	out->lightColour = PackRgb(light);
	out->ambient = PackRgb(ambient);
	out->fogEnable = this->visuals->regions[region].fogEnable;
	out->fog[0] = this->visuals->regions[region].fog[0];
	out->fog[1] = this->visuals->regions[region].fog[1];
	out->fog[2] = this->visuals->regions[region].fog[2];
	out->fogDensity = this->visuals->regions[region].fogDensity;
	g_pMGameGLInterface->SetFogColour(out->fog[0]);
	g_pMGameGLInterface->SetFogTable(out->fog[1], out->fog[2], out->fogDensity);
	out->characterLightIndex = this->visuals->regions[region].characterLightIndex;
	out->stageLightIndex = this->visuals->regions[region].stageLightIndex;
	out->animGroup = this->visuals->regions[region].animGroup;
}

// Address: 0x0006AE30
// Status: matching
// A colour from three floats (clamped to 0..1).
D3DCOLOR CStageRegions::PackRgb(float * colour) {
	float c0 = colour[0];
	c0 = fmin(c0, 1.0f);
	c0 = fmax(c0, 0.0f);
	float c1 = colour[1];
	c1 = fmin(c1, 1.0f);
	c1 = fmax(c1, 0.0f);
	float c2 = colour[2];
	c2 = fmin(c2, 1.0f);
	c2 = fmax(c2, 0.0f);
	return (((rint(c0 * 255.0f) << 8) | rint(c1 * 255.0f)) << 8) | rint(c2 * 255.0f);
}

// Address: 0x0006AF00
// Status: matching
// Turns the offsets of the stage file into pointers and allocates the model tables.
StageBin::StageBin(void * stgBinBuf) {
	UINT i;
	this->collisions = NULL;
	this->fileRails = NULL;
	this->fileVisuals = NULL;
	this->draws = NULL;
	this->fileBuf = (StageBinFile *)stgBinBuf;
	this->collisions = (Collisions *)((BYTE *)stgBinBuf + this->fileBuf->collisions);
	if (this->collisions->groups != NULL) {
		RELOCATE(CollisionModelGroup, this->collisions->groups, this->collisions);
		for (i = 0; i < this->collisions->groupCnt; i++) {
			UINT offset = (UINT)this->collisions->groups[i].models;
			if (offset != 0) {
				this->collisions->groups[i].models = (CollisionModel *)((BYTE *)this->collisions + offset);
				for (UINT j = 0; j < this->collisions->groups[i].modelCnt; j++) {
					UINT offset = (UINT)this->collisions->groups[i].models[j].vertices;
					if (offset != 0) {
						CollisionModel * models = this->collisions->groups[i].models;
						models[j].vertices = (D3DVECTOR4 *)((BYTE *)this->collisions + offset);
					}
					offset = (UINT)this->collisions->groups[i].models[j].triangles;
					if (offset != 0) {
						this->collisions->groups[i].models[j].triangles = (CollisionTriangle *)((BYTE *)this->collisions + offset);
					}
				}
			}
		}
	}
	this->fileRails = (GrindPathGroup **)((BYTE *)stgBinBuf + this->fileBuf->rails);
	RELOCATE(GrindPathGroup, *this->fileRails, this->fileRails);
	for (i = 0; i < 0x400; i++) {
		if ((*this->fileRails)[i].grindPaths != NULL) {
			RELOCATE(GrindPath *, (*this->fileRails)[i].grindPaths, this->fileRails);
			GrindPath ** paths = (*this->fileRails)[i].grindPaths;
			for (UINT j = 0; j < (*this->fileRails)[i].cnt; j++) {
				RELOCATE(GrindPath, paths[j], this->fileRails);
				GrindPath * path = paths[j];
				if ((UINT)path->nodes < this->fileBuf->railOffsetLimit) {
					RELOCATE(GrindPathNode, path->nodes, this->fileRails);
				}
			}
		}
	}
	this->fileVisuals = (StageVisuals *)((BYTE *)stgBinBuf + this->fileBuf->visuals);
	RELOCATE(StageObjectGroup, this->fileVisuals->groups, this->fileVisuals);
	RELOCATE(StageVisual, this->fileVisuals->regions, this->fileVisuals);
	for (i = 0; i < this->fileVisuals->count; i++) {
		RELOCATE(StageObject, this->fileVisuals->groups[i].objects, this->fileVisuals);
		RELOCATE(Volume, this->fileVisuals->regions[i].subs, this->fileVisuals);
		RELOCATE(UINT, this->fileVisuals->regions[i].visible, this->fileVisuals);
		RELOCATE(DirectionZone, this->fileVisuals->regions[i].directionZones, this->fileVisuals);
		RELOCATE(ColourZone, this->fileVisuals->regions[i].colourZones, this->fileVisuals);
		RELOCATE(ColourZone, this->fileVisuals->regions[i].colourZones2, this->fileVisuals);
		RELOCATE(LightZone, this->fileVisuals->regions[i].lightZones, this->fileVisuals);
	}
	this->modelCnt = this->fileBuf->modelCount;
	this->models = new StageModel[this->modelCnt];
	for (i = 0; i < this->modelCnt; i++) {
		this->models[i].model = NULL;
		this->models[i].lighting = FALSE;
		this->models[i].refs = 0;
	}
	this->modelSets = new StageModelSet[this->fileBuf->modelSetStarts[2]];
	for (i = 0; i < this->fileBuf->modelSetStarts[2]; i++) {
		this->modelSets[i].list = NULL;
		this->modelSets[i].handle = 0;
	}
	UINT objects = 0;
	for (i = 0; i < this->fileVisuals->count; i++) {
		objects += this->fileVisuals->groups[i].count;
	}
	this->draws = (StageDraw *)VirtualAlloc(NULL, objects * sizeof(StageDraw), MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
	this->stageTBinBuf = NULL;
	for (i = 0; i < 10; i++) {
		for (UINT k = 0; k < 5; k++) {
			this->backdropModels[i][k] = NULL;
			this->backdropPartTextures[i][k] = NULL;
			this->backdropMotions[i][k] = NULL;
			this->backdropFrames[i][k] = 0.0f;
		}
	}
	for (i = 0; i < 10; i++) {
		this->characterLightHandles[i] = 0;
		this->stageLightHandles[i] = 0;
	}
	this->extraTextureCount = 0;
	this->animGroup = 0;
}

// Address: 0x0006C340
// Status: matching
// StageBin::`scalar_deleting_destructor', generated here.

// Address: 0x0020C638
float g_backdropMotionIncrements[5] = { 0.005f, 0.05f, 0.1f, 0.25f, 0.5f };

// Address: 0x0020C650
LightSettings g_defaultLightSettings = { 0, 0xffffff, 0, 0, { 0.0f, -1.0f, 0.0f, 0.0f }, { 0.0f, -1.0f, 0.0f, 0.0f }, { 0.0f, -1.0f, 0.0f, 0.0f }, 0x80000000, 0, 0x80000000, 0, 0, { 0, 0, 0 }, 0.0f, 0, 0, 0 };

// Address: 0x0006B270
// Status: matching
StageBin::~StageBin() {
	UINT i;
	if (this->draws != NULL) {
		VirtualFree(this->draws, 0, MEM_RELEASE);
	}
	for (i = 0; i < 10; i++) {
		for (UINT k = 0; k < 5; k++) {
			if (this->backdropPartTextures[i][k] != NULL) {
				operator delete(this->backdropPartTextures[i][k]);
			}
			if (this->backdropModels[i][k] != NULL) {
				delete this->backdropModels[i][k];
			}
		}
	}
	if (this->stageTBinBuf != NULL) {
		VirtualFree(this->stageTBinBuf, 0, MEM_RELEASE);
	}
	for (i = 0; i < this->extraTextureCount; i++) {
		g_textureSlots.ReleaseTexture(this->extraTextures[i]);
	}
	for (i = 0; i < 10; i++) {
		if (this->characterLightHandles[i] != 0) {
			g_textureSlots.ReleaseTexture(this->characterLightHandles[i]);
		}
		if (this->stageLightHandles[i] != 0) {
			g_textureSlots.ReleaseTexture(this->stageLightHandles[i]);
		}
	}
	for (i = 0; i < 31; i++) {
		ReleaseGroup(i);
	}
	if (this->models != NULL) {
		delete[] this->models;
	}
	if (this->modelSets != NULL) {
		delete[] this->modelSets;
	}
}

// Address: 0x0006B390
// Status: matching
// Loads a model set from its records: each creates a model or adds a user to it, and the set keeps the list
// of its models.
void StageBin::LoadModelSet(UINT modelSet, UINT * filePos) {
	UINT * ids = new UINT[this->modelCnt];
	UINT count = 0;
	UINT kind = *filePos;
	while (kind != 0) {
		StageModelRecord * record = (StageModelRecord *)filePos;
		UINT model = record->model;
		UINT modelSize = record->modelSize;
		UINT textureCount = record->textureCount;
		UINT mode = record->mode;
		if (this->models[model].model != NULL) {
			this->models[model].refs++;
		} else {
			this->models[model].kind = kind;
			this->models[model].partTextures = new UINT[textureCount + 1];
			memcpy(this->models[model].partTextures, &record->textureCount, record->textureCount * 4 + 4);
			FileSection * section = (FileSection *)&record->textures[textureCount];
			ModelNode * node = (ModelNode *)&((FileSection *)&record->textures[textureCount])->first;
			RelocateModel(section, node);
			if (node->textures != NULL) {
				node->textures->ambient = 0xFFFFFF;
				node->textures->emissive = 0;
			}
			switch (kind) {
			case StageModelRecord::KIND_PLAIN:
			case StageModelRecord::KIND_BY_MATERIAL:
			case StageModelRecord::KIND_QUADS:
			case StageModelRecord::KIND_QUADS_BY_MATERIAL:
				this->models[model].model = new CModel;
				if (kind == StageModelRecord::KIND_QUADS || kind == StageModelRecord::KIND_QUADS_BY_MATERIAL) {
					SET_MODEL_FLAG(this->models[model].model, eMODELFLAG_QUADS, TRUE);
				}   // both arms are the same
				if (mode != StageModelRecord::LIGHT_LIT) {
					this->models[model].model->Create(g_pMGameGLInterface, g_drawFactory, node);
				} else {
					this->models[model].model->Create(g_pMGameGLInterface, g_drawFactory, node);
				}
				this->models[model].model->partTextures = this->models[model].partTextures;
				if (kind == StageModelRecord::KIND_BY_MATERIAL || kind == StageModelRecord::KIND_QUADS_BY_MATERIAL) {
					this->models[model].model->drawMode = eMODELDRAW_BYMATERIAL;
					this->models[model].model->stage1Key = eTEXTUREKEY_STAGELIGHT;
				} else {
					if (node->textures != NULL && node->textures->specular != 0 &&
					    node->textures->specular != 0xFFFFFF && node->textures->specular != 0xFF0000) {
						this->models[model].model->drawMode = eMODELDRAW_BYMATERIAL;
					} else {
						this->models[model].model->drawMode = eMODELDRAW_VISIBLEPARTS;
					}
					switch (mode) {
					case StageModelRecord::LIGHT_NONE:
						this->models[model].model->stage1Key = 0xFFFFFFFF;
						break;
					case StageModelRecord::LIGHT_LIT:
						this->models[model].model->drawMode = eMODELDRAW_BYMATERIAL;
						this->models[model].lighting = TRUE;
						this->models[model].model->stage1Key = eTEXTUREKEY_STAGELIGHT;
						SET_MODEL_FLAG(this->models[model].model, eMODELFLAG_LIT, TRUE);
						break;
					case StageModelRecord::LIGHT_TEXTURE:
						this->models[model].model->stage1Key = eTEXTUREKEY_STAGELIGHT;
						break;
					}
				}
				this->models[model].refs = 1;
				break;
			}
		}
		filePos = (UINT *)((BYTE *)&record->textures[textureCount] + modelSize);
		ids[count] = model;
		count++;
		kind = *filePos;
	}
	filePos++;
	this->modelSets[modelSet].list = (StageModelList *)operator new(count * 4 + 4);
	this->modelSets[modelSet].list->count = count;
	memcpy(this->modelSets[modelSet].list->models, ids, count * 4);
	if (ids != NULL) {
		delete[] ids;
	}
	this->modelSets[modelSet].handle = g_textureSlots.ParseTextureList(filePos);
}

// Address: 0x0006B6A0
// Status: matching
// Draws the backdrop of the current set, which stays round the camera, then the static objects
// (type 0) of the visible regions.
void StageBin::DrawStatic() {
	BOOL fog = g_fogEnable;
	if (g_alphaBlendEnabled != TRUE) {
		g_alphaBlendEnabled = TRUE;
		g_pMGameGLInterface->setAlphaBlendEnabled(TRUE);
	}
	if (g_fogEnable != FALSE) {
		g_fogEnable = FALSE;
		g_pMGameGLInterface->setFogEnable(FALSE);
	}
	PushMatrix();
	D3DMATRIX matrix;
	StoreMatrix(&matrix);
	matrix._41 = 0.0f;
	matrix._42 = 0.0f;
	matrix._43 = 0.0f;
	LoadMatrix(&matrix);
	UINT k;
	for (k = 0; k < 5; k++) {
		if (this->backdropModels[this->animGroup][k] != NULL) {
			this->backdropModels[this->animGroup][k]->Draw(this->backdropMotions[this->animGroup][k], this->backdropFrames[this->animGroup][k]);
		}
	}
	PopMatrix();
	if (g_fogEnable != fog) {
		g_fogEnable = fog;
		g_pMGameGLInterface->setFogEnable(fog);
	}
	if (g_alphaBlendEnabled != FALSE) {
		g_alphaBlendEnabled = FALSE;
		g_pMGameGLInterface->setAlphaBlendEnabled(FALSE);
	}
	if (g_lighting != FALSE) {
		g_lighting = FALSE;
		g_pMGameGLInterface->setLighting(FALSE);
	}
	if (g_specularEnable != TRUE) {
		g_specularEnable = TRUE;
		g_pMGameGLInterface->setSpecularEnable(TRUE);
	}
	for (UINT i = 0; i < this->fileVisuals->count; i++) {
		if (IsRegionVisible(&g_stageRegions, i)) {
			for (k = 0; k < this->fileVisuals->groups[i].count; k++) {
				StageObject * object = &this->fileVisuals->groups[i].objects[k];
				if (object->type == StageObject::TYPE_PLAIN) {
					PushMatrix();
					if (this->models[object->model].model != NULL) {
						if (g_lighting != this->models[object->model].lighting) {
							g_lighting = this->models[object->model].lighting;
							g_pMGameGLInterface->setLighting(this->models[object->model].lighting);
						}
						this->models[object->model].model->Draw(0, 0);
					}
					PopMatrix();
				}
			}
		}
	}
	if (g_specularEnable != FALSE) {
		g_specularEnable = FALSE;
		g_pMGameGLInterface->setSpecularEnable(FALSE);
	}
}

// Address: 0x0006B8F0
// Status: matching
// Draws the transparent objects of the visible regions.
void StageBin::DrawTransparent() {
	if (g_lighting != FALSE) {
		g_lighting = FALSE;
		g_pMGameGLInterface->setLighting(FALSE);
	}
	if (g_alphaBlendEnabled != TRUE) {
		g_alphaBlendEnabled = TRUE;
		g_pMGameGLInterface->setAlphaBlendEnabled(TRUE);
	}
	if (g_specularEnable != TRUE) {
		g_specularEnable = TRUE;
		g_pMGameGLInterface->setSpecularEnable(TRUE);
	}
	for (UINT i = 0; i < this->fileVisuals->count; i++) {
		if (IsRegionVisible(&g_stageRegions, i)) {
			for (UINT k = 0; k < this->fileVisuals->groups[i].count; k++) {
				StageObject * object = &this->fileVisuals->groups[i].objects[k];
				if (object->type == StageObject::TYPE_TRANSPARENT) {
					PushMatrix();
					if (this->models[object->model].model != NULL) {
						if (g_lighting != this->models[object->model].lighting) {
							g_lighting = this->models[object->model].lighting;
							g_pMGameGLInterface->setLighting(this->models[object->model].lighting);
						}
						this->models[object->model].model->Draw(0, 0);
					}
					PopMatrix();
				}
			}
		}
	}
	if (g_specularEnable != FALSE) {
		g_specularEnable = FALSE;
		g_pMGameGLInterface->setSpecularEnable(FALSE);
	}
}

// Address: 0x0006BA80
// Status: matching
// Draws the objects with their own matrix of the visible regions.
void StageBin::DrawOwnMatrix() {
	if (g_texIndexPerStage[0] != -1) {
		g_texIndexPerStage[0] = -1;
		g_pMGameGLInterface->setTextureByIndex(0, -1);
	}
	if (g_lighting != FALSE) {
		g_lighting = FALSE;
		g_pMGameGLInterface->setLighting(FALSE);
	}
	for (UINT i = 0; i < this->fileVisuals->count; i++) {
		if (IsRegionVisible(&g_stageRegions, i)) {
			for (UINT k = 0; k < this->fileVisuals->groups[i].count; k++) {
				StageObject * object = &this->fileVisuals->groups[i].objects[k];
				if (object->type == StageObject::TYPE_OWN_MATRIX) {
					PushMatrix();
					MultiMatrix(&object->matrix);
					if (this->models[object->model].model != NULL) {
						this->models[object->model].model->Draw(0, 0);
					}
					PopMatrix();
				}
			}
		}
	}
}
