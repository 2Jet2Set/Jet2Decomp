/* JSRF Decompilation: JSRF/Mission/CMissionGeometry.cpp
CMissionGeometry, the geometry and tag helpers of the mission objects.
*/

#include "CMissionGeometry.hpp"
#include "../Actor/CPeople.hpp"
#include "CModel.hpp"
#include "../../MUSASHI/MMath.hpp"
#include "MissionObjectManager.hpp"

// Address: 0x000C12F0
// Status: matching
CMissionGeometry::CMissionGeometry() {
}

inline CMissionGeometry::~CMissionGeometry() {
}

// Address: 0x000C1300
// Status: matching
// Turns the direction (0, 0, 1) by the angles (x is negated) into out.
void CMissionGeometry::DirectionFromAngles(int * angles, D3DVECTOR * out) {
	PushIdentityMatrix();
	RotateY(angles[1]);
	RotateX(-angles[0]);
	RotateZ(angles[2]);
	TransformNormal(out, (D3DVECTOR *)&g_unitZ);
	PopMatrix();
}

// Address: 0x000C1340
// Status: matching
// How visible the object is: 1 up to nearLimit, 2 up to fadeStart, 3 up to farLimit (the object's alpha falls
// from 1 to 0 there), 0 beyond that or outside the view.
int CMissionGeometry::GetVisibility(CModel * object, Sphere * sphere, float nearLimit, float fadeStart, float farLimit) {
	int result;
	float depth = sphere->centre.z;
	if (!(depth > farLimit) && g_pMGameGLInterface->SphereVisibility(sphere)) {
		if (depth <= nearLimit) {
			result = eVISIBILITY_NEAR;
			object->alphaOverride = 1.0f;
		} else if (depth < fadeStart) {
			result = eVISIBILITY_MIDDLE;
			object->alphaOverride = 1.0f;
		} else {
			result = eVISIBILITY_FADES;
			object->alphaOverride = (farLimit - depth) / (farLimit - fadeStart);
		}
	} else {
		result = eVISIBILITY_HIDDEN;
	}
	return result;
}

// Address: 0x000C13E0
// Status: matching
// The angle between two vectors; 0 when one is null.
int CMissionGeometry::AngleBetween(D3DVECTOR * a, D3DVECTOR * b) {
	float dot = vDot(a, b);
	float lengthA = vNorm(a);
	float product = vNorm(b) * lengthA;
	if (product == 0.0f) {
		return 0;
	}
	return ACos(dot / product);
}

// Address: 0x000C1440
// Status: matching
// The signed difference of two 16-bit angles.
int CMissionGeometry::AngleDifference(int from, int to) {
	return (short)(to - from);
}

// Address: 0x000C1450
// Status: matching
// Moves an angle towards the target by at most step.
int CMissionGeometry::MoveAngleTowards(int angle, int target, int step) {
	int difference = (short)(target - angle);
	if (difference > step) {
		return angle + step;
	}
	if (difference < -step) {
		return angle - step;
	}
	return target;
}

// Address: 0x000C1490
// Status: matching
// Reflects the two velocities of a contact (scaled by a and b) in its normal.
void CMissionGeometry::ReflectContact(D3DVECTOR * out, ColliderResult * contact, float a, float b) {
	D3DVECTOR u;
	D3DVECTOR v;
	D3DVECTOR w;
	vProd(&u, &contact->selfVelocity, a);
	vProd(&v, &contact->otherVelocity, b);
	D3DVECTOR * normal = &contact->normal;
	float dotU = vDot(&u, normal);
	float dotV = vDot(&v, normal);
	vProd(&w, normal, dotV + dotU);
	vProd(&v, &v, dotU + dotU);
	vSub(&u, &v);
	vSum(out, &u, &w);
}

// Address: 0x000C1530
// Status: matching
// Sets the heading in angles[1] at right angles to the direction: a quarter turn past it, seen from the old
// heading, or with halfTurn a quarter turn short of it. When one of the two has no heading, the old one is
// turned by a quarter.
void CMissionGeometry::TurnToSide(D3DVECTOR * direction, int * angles, int halfTurn) {
	BOOL straight = FALSE;
	int offset = halfTurn != 0 ? DEG(90) : -DEG(90);
	D3DVECTOR forward;
	PushIdentityMatrix();
	RotateY(angles[1]);
	RotateX(-angles[0]);
	RotateZ(angles[2]);
	TransformNormal(&forward, (D3DVECTOR *)&g_unitZ);
	PopMatrix();
	int heading;
	if (forward.z == 0.0f && forward.x == 0.0f) {
		straight = TRUE;
	} else {
		heading = ATan(forward.x, forward.z);
	}
	int target;
	if (direction->z == 0.0f && direction->x == 0.0f) {
		straight = TRUE;
	} else {
		target = ATan(direction->x, direction->z);
	}
	if (straight) {
		angles[1] += offset;
		return;
	}
	if ((short)(heading - target) < 0) {
		angles[1] = target - offset;
	} else {
		angles[1] = target + offset;
	}
}

// Address: 0x000C1630
// Status: matching
// Not while the player boosts; otherwise when the movement state of the frame before was
// undefined, skate or air (prevMovement of the player state).
BOOL CMissionGeometry::IsPlayerReachable() {
	CPlayer * player = (CPlayer *)g_lpActMan->GetAction(eACTID_PLAYER_MIN);
	if (player != NULL && player->boostTimer > 0) {
		return FALSE;
	}
	return 2 >= g_missionPlayer->prevMovement;
}

BOOL CMissionGeometry::IsSphereInView(Sphere * sphere, float distance) {
	return FALSE;
}

// Address: 0x000C1670
// Status: matching
BOOL CMissionGeometry::IsWallFlags(UINT flags) {
	if ((flags & (eSURFACE_WALL | eSURFACE_WALLRIDE)) == 0 && (flags & eSURFACE_ENEMYWALL) == 0) {
		return FALSE;
	}
	return TRUE;
}

// Address: 0x000C1690
// Status: matching
void CMissionGeometry::UpdatePointSprite(int point) {
	if (point != -1) {
		eACTID drawing = g_lpActMan->m_CurrentDrawActID;
		RegisteredPoint * p = g_pointRegistry.FindPoint(point);
		UINT i = 0;
		if (p->hitCount > 0) {
			DWORD * cursor = &p->hitValues[0];
			do {
				if (drawing == *cursor) {
					UpdatePlayerWindowSprite(drawing, point, eWINDOWSPRITE_ADD);
					UpdatePlayerWindowSprite(drawing, point, eWINDOWSPRITE_FAST);
					return;
				}
				i++;
				cursor++;
			} while (i < p->hitCount);
		}
		i = 0;
		if (p->pickCount > 0) {
			DWORD * cursor = &p->pickValues[0];
			do {
				if (drawing == *cursor) {
					UpdatePlayerWindowSprite(drawing, point, eWINDOWSPRITE_SLOW);
					UpdatePlayerWindowSprite(drawing, point, eWINDOWSPRITE_ADD);
					return;
				}
				i++;
				cursor++;
			} while (i < p->pickCount);
		}
		UpdatePlayerWindowSprite(drawing, point, eWINDOWSPRITE_REMOVE);
	}
}

// Address: 0x000C1730
// Status: matching
void CMissionGeometry::ReleasePoint(int * point) {
	if (*point != -1) {
		UpdatePlayerWindowSprite(g_lpActMan->m_CurrentDrawActID, *point, eWINDOWSPRITE_REMOVE);
		g_pointRegistry.RemovePoint(*point);
		*point = -1;
	}
}

// Address: 0x000C1770
// Status: matching
void CMissionGeometry::DrawTagMarker(UINT tag) {
	if (g_missionPlayer != NULL && tag != -1) {
		CSysTagManagerChild * child = g_lpTagManager.FindTag(tag);
		if (child != NULL && child->stamina > 0.0f) {
			D3DVECTOR position;
			D3DMATRIX matrix;
			PushMatrix();
			TranslateCoord(&child->data->position);
			TransformVertex(&position, NULL);
			IdentityMatrix();
			StoreMatrix(&matrix);
			TranslateCoord(&position);
			((CModel *)g_missionPlayer->tagModel)->Draw(g_missionPlayer->tagMotion, g_missionPlayer->tagFrame);
			PopMatrix();
		}
	}
}

// Address: 0x000C1810
// Status: matching
// The sound group of a mission object kind.
int CMissionGeometry::GetSoundGroup(int index) {
	return g_soundGroupOfKind[index];
}

// Address: 0x000C1820
// Status: matching
// Walks distance along a polyline from the walker's position (backwards when it is set to) and gives the
// direction of the segment it ends on. Returns TRUE when it left either end; it then goes on in the direction
// of the last segment.
BOOL CMissionGeometry::WalkPath(PathWalker * walker, float distance, D3DVECTOR * direction) {
	GrindPathNode * points = walker->path->points;
	int count = walker->path->count;
	float fraction = walker->fraction;
	int index = walker->segment;
	BOOL extended = FALSE;
	D3DVECTOR position = walker->position;
	D3DVECTOR dir;
	float length = vDist(&points[index - 1].pos, &points[index].pos);
	int step;
	float travelled;
	if (walker->backwards != 0) {
		step = -1;
		travelled = (1.0f - fraction) * length;
	} else {
		step = 1;
		travelled = length * fraction;
	}
	float along = travelled + distance;
	do {
		if (along > length) {
			index += step;
			if (index <= 0) {
				position = points[0].pos;
				vDiff(&dir, &points[1].pos, &points[0].pos);
				vNormalized(&dir, &dir);
				vAddProd(&position, &dir, along - length);
				extended = TRUE;
				break;
			}
			if (index < count) {
				along -= length;
				length = vDist(&points[index - 1].pos, &points[index].pos);
			} else {
				GrindPathNode * last = points + count - 1;
				position = last->pos;
				vDiff(&dir, &last->pos, &points[count - 2].pos);
				vNormalized(&dir, &dir);
				vAddProd(&position, &dir, along - length);
				extended = TRUE;
				break;
			}
			fraction = along / length;
		} else if (along < 0.0f) {
			index -= step;
			if (index <= 0) {
				position = points[0].pos;
				vDiff(&dir, &points[1].pos, &points[0].pos);
				vNormalized(&dir, &dir);
				vAddProd(&position, &dir, -along);
				extended = TRUE;
				break;
			}
			if (index < count) {
				length = vDist(&points[index - 1].pos, &points[index].pos);
				along += length;
			} else {
				GrindPathNode * last = points + count - 1;
				position = last->pos;
				vDiff(&dir, &last->pos, &points[count - 2].pos);
				vNormalized(&dir, &dir);
				vAddProd(&position, &dir, along);
				extended = TRUE;
				break;
			}
			fraction = along / length;
		} else {
			fraction = along / length;
		}
		vDiff(&dir, &points[index].pos, &points[index - 1].pos);
		if (walker->backwards != 0) {
			fraction = 1.0f - fraction;
		}
		position = points[index - 1].pos;
		vAddProd(&position, &dir, fraction);
		vNormalized(&dir, &dir);
	} while (along > length);
	walker->position = position;
	walker->segment = index;
	walker->fraction = fraction;
	*direction = dir;
	return extended;
}

// Address: 0x000C1B30
// Status: matching
// Gives the offset of the nearest contact that has a flag of the mask, plus the offsets of the others, each
// weighted by how far it turns from the nearest. Returns whether the nearest is an object's.
BOOL CMissionGeometry::NearestContactOffset(D3DVECTOR * out, SegmentHits * contacts, void * * hit, UINT mask) {
	float nearest = 1000.0f;
	void * found = NULL;
	int kind = 0;
	int objectHit = 0;
	for (UINT i = 0; i < contacts->stageCnt; i++) {
		if ((contacts->stage[i].flags & mask) != 0 && contacts->stage[i].distance < nearest) {
			nearest = contacts->stage[i].distance;
			found = &contacts->stage[i];
			kind = 1;
		}
	}
	for (UINT i = 0; i < contacts->objectCnt; i++) {
		if ((contacts->object[i].flags & mask) != 0 && contacts->object[i].distance < nearest) {
			nearest = contacts->object[i].distance;
			found = &contacts->object[i];
			kind = 2;
			objectHit = 1;
		}
	}
	if (kind == 0) {
		memset(out, 0, sizeof(*out));
		*hit = NULL;
		return objectHit;
	}
	*hit = found;
	D3DVECTOR offset;
	if (kind == 1) {
		offset = ((SegmentStageHit *)found)->offset;
	} else {
		offset = ((SegmentObjectHit *)found)->offset;
	}
	D3DVECTOR average;
	average = offset;
	*out = offset;
	vNormalized(&average, &average);
	for (UINT i = 0; i < contacts->stageCnt; i++) {
		if ((mask & contacts->stage[i].flags) != 0 && found != &contacts->stage[i]) {
			D3DVECTOR other;
			vNormalized(&other, &contacts->stage[i].offset);
			float dot = vDot(&other, &average);
			float weight;
			if (dot > 0.0f) {
				weight = 1.0f - dot;
			} else {
				weight = 1.0f;
			}
			vAddProd(out, &contacts->stage[i].offset, weight);
		}
	}
	for (UINT i = 0; i < contacts->objectCnt; i++) {
		if ((contacts->object[i].flags & mask) != 0 && found != &contacts->object[i]) {
			D3DVECTOR other;
			vNormalized(&other, &contacts->object[i].offset);
			float dot = vDot(&other, &average);
			float weight;
			if (dot > 0.0f) {
				weight = 1.0f - dot;
			} else {
				weight = 1.0f;
			}
			vAddProd(out, &contacts->object[i].offset, weight);
		}
	}
	return objectHit;
}

// Address: 0x000C1D40
// Status: matching
BOOL CMissionGeometry::CheckTagPainted(UINT * tag, float * frontState, float * outFraction) {
	if (*tag != -1) {
		CSysTagManagerChild * child = g_lpTagManager.FindTag(*tag);
		if (child != NULL) {
			float fraction = 1.0f - child->stamina / child->maxStamina;
			*outFraction = fraction;
			if (fraction > 0.0f) {
				*frontState = (float)(child->frontTagState & 7) * 0.25f;
			}
			if (child->stamina > 0.0f) {
				return FALSE;
			}
			g_lpTagManager.RemoveTag(*tag);
			*tag = -1;
		}
	}
	return TRUE;
}

// Address: 0x000C1DF0
// Status: matching
void CMissionGeometry::NudgeDirection(D3DVECTOR * a, D3DVECTOR * b) {
	D3DVECTOR copy;
	copy.x = a->x;
	copy.y = a->y;
	copy.z = a->z;
	if (vDot(&copy, b) < 0.0f) {
		vNegate(&copy, &copy);
	}
	vLerp(b, &copy, b, 0.25f);
	vNormalized(b, b);
}

// Address: 0x000C1E60
// Status: matching
void CMissionGeometry::ShowDefeatedCount() {
	CPlayer * player = (CPlayer *)g_lpActMan->GetAction(eACTID_PLAYER_MIN);
	PlayerCamera * camera = (PlayerCamera *)g_lpActMan->GetAction(player->cameraActID);
	if (camera != NULL) {
		SetWindowMissionFigures(camera->windowID, eWINDOWFIGURES_OBJECTS);
	}
}

// Address: 0x000C1EA0
// Status: matching
void CMissionGeometry::RefreshTagPosition(UINT tag) {
	CSysTagManagerChild * child = g_lpTagManager.FindTag(tag);
	if (child != NULL) {
		g_lpTagManager.RefreshTag(tag);
		D3DVECTOR position;
		TransformVertex(&position, &child->data->position);
		position.y -= 5.0f;
		g_lpTagManager.SetTagPosition(tag, &position);
	}
}

// Address: 0x000C1F00
// Status: matching
// CMissionGeometry::`scalar_deleting_destructor', generated with the vtable.

inline int turnBy(int current, int target, int step);

// Address: 0x000C1F20
// Status: matching
// Turns the angles towards the direction, each by at most step.
void CMissionGeometry::TurnTowards(int * angles, D3DVECTOR * direction, int step) {
	if (FAbs(direction->x) < 0.001f && FAbs(direction->z) < 0.001f) {
		return;
	}
	PushIdentityMatrix();
	int yaw = ATan(direction->x, direction->z);
	RotateY(-yaw);
	D3DVECTOR local;
	TransformNormal(&local, direction);
	int pitch = ATan(local.y, FAbs(local.z));
	pitch = turnBy(angles[0], pitch, step);
	int current = angles[1];
	angles[0] = pitch;
	angles[1] = turnBy(current, yaw, step);
	angles[2] = 0;
	PopMatrix();
}

// An angle moved towards another by at most step.
inline int turnBy(int current, int target, int step) {
	int difference = (short)(target - current);
	if (difference > step) {
		return current + step;
	} else if (difference < -step) {
		return current - step;
	}
	return target;
}

// Address: 0x00215DF0
int g_soundGroupOfKind[24] = {
	eSFXFILE_E_POLICE, // eENEMY_KEIKAN
	eSFXFILE_E_HAYA_G, // eENEMY_HAYASHI
	eSFXFILE_E_CAR,    // eENEMY_PATCAR
	eSFXFILE_E_ARMY,   // eENEMY_ZAKO
	eSFXFILE_E_POLICE, // eENEMY_ARMED
	eSFXFILE_E_ARMY,   // eENEMY_KIGURUMI
	eSFXFILE_E_HELI,   // eENEMY_HELI
	eSFXFILE_E_HARRI,  // eENEMY_HARRIER
	eSFXFILE_E_TANK,   // eENEMY_TANK
	eSFXFILE_E_CAR,    // eENEMY_BENZ
	eSFXFILE_E_FIRE_K, // eENEMY_FIREKAIJIN
	eSFXFILE_E_ARM_K,  // eENEMY_ARMKAIJIN
	eSFXFILE_E_ROBO,   // eENEMY_ROBO
	eSFXFILE_E_TRAIN,  // eENEMY_TRAIN
	eSFXFILE_NON,      // eENEMY_UNUSED14
	eSFXFILE_E_NOISE,  // eENEMY_NOISETANK
	eSFXFILE_E_SEARCH, // eENEMY_SEARCHLIGHT
	eSFXFILE_E_CMN,    // eENEMY_BARRICADE
	eSFXFILE_E_CMN,    // eENEMY_EFFECT
	eSFXFILE_E_BOSS,   // eENEMY_AKUMU
	eSFXFILE_NON,      // eENEMY_LASTSTAGE
	eSFXFILE_NON,      // eENEMY_TOWER
	eSFXFILE_NON,      // eENEMY_SWITCH
	eSFXFILE_NON       // eENEMY_MANIKIN
};
