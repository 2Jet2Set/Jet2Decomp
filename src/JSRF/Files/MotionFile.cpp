/* JSRF Decompilation: JSRF/Files/MotionFile.cpp
The object after Timer: the order the compiler emits Timer in ends there.
*/

#include <string.h>
#include "MotionFile.hpp"
#include "../Hud/Timer.hpp"
#include "../Event/CFadeManager.hpp"
#include "FileManager.hpp"
#include "../Core/KeyframeAnimation.hpp" // CameraAnim
#include "../Input/PadHost.hpp"

extern UINT g_materialRefs[0x1000];

// Address: 0x0006E970
// Status: matching
// Turns the offsets of the nodes of a model (section->count of them) into pointers; the
// offsets -1 and 0xCDCDCDCD (unset) of the spheres of the parts become null.
void __stdcall RelocateModel(FileSection * section, ModelNode * nodes) {
	DWORD base = (DWORD)nodes;
	ModelNode * node = nodes;
	for (UINT i = 0; i < section->count; node++, i++) {
		if (node->model != NULL) {
			MeshDescription * model = (MeshDescription *)((DWORD)node->model + base);
			node->model = model;
			model->vertices += base;
			model->indices = (WORD *)((DWORD)model->indices + base);
		}
		if (node->textures != NULL) {
			node->textures = (PackedMaterial *)((DWORD)node->textures + base);
		}
		if (node->child != NULL) {
			node->child = (ModelNode *)((DWORD)node->child + base);
		}
		if (node->sibling != NULL) {
			node->sibling = (ModelNode *)((DWORD)node->sibling + base);
		}
		if (node->parts != NULL) {
			node->parts = (ModelMeshPart *)((DWORD)node->parts + base);
			for (UINT j = 0; j < node->partCount; j++) {
				D3DVECTOR4 ** sphere = &node->parts[j].partSphere;
				if (*sphere == (D3DVECTOR4 *)0xFFFFFFFF) {
					*sphere = NULL;
				} else if (*sphere == (D3DVECTOR4 *)0xCDCDCDCD) {
					*sphere = NULL;
				} else if (*sphere != NULL) {
					*sphere = (D3DVECTOR4 *)((DWORD)*sphere + base);
				}
			}
		}
	}
}

// Address: 0x0006EA40
// Status: matching
// Turns the offsets of the keys of a motion into pointers.
void __stdcall RelocateMotion(Motion * motion) {
	DWORD base = (DWORD)motion;
	BoneKeys * keys = (BoneKeys *)((DWORD)motion->keys + base);
	motion->keys = keys;
	for (UINT i = 0; i < motion->bones; i++, keys++) {
		keys->arrays.translation = (D3DVECTOR *)((DWORD)keys->arrays.translation + base);
		keys->arrays.rotation = (AngleTriple *)((DWORD)keys->arrays.rotation + base);
		keys->arrays.scale = (D3DVECTOR *)((DWORD)keys->arrays.scale + base);
	}
}

// Address: 0x0006EA90
// Status: matching
// Stores material in the first free index of CMGameGL; returns the index, or -1.
// There is one return of -1, behind the loop: the loop runs out into it and a failed handle breaks to it.
// VC7 lays it out behind the test of the handle, and the loop's own way out, an unconditional jump to a
// block that small, takes a copy.
int __stdcall CreateMaterial(void * material) {
	UINT i = 0;
	do {
		if (g_materialRefs[i] != 0) {
			continue;
		}
		int handle = g_pMGameGLInterface->StoreMaterial(i, (float *)material, 0);
		if (handle < 0) {
			break;
		}
		g_materialRefs[handle]++;
		return handle;
	} while (++i < 0x1000);
	return -1;
}

// Address: 0x0006EAE0
// Status: matching
// Drops a reference to a material of CreateMaterial; the last one frees it.
void __stdcall ReleaseMaterial(UINT handle) {
	if (handle < 0x1000 && g_materialRefs[handle] > 0) {
		if ((int)--g_materialRefs[handle] <= 0) {
			g_pMGameGLInterface->FreeMaterials(handle);
			g_materialRefs[handle] = 0;
		}
	}
}

// Address: 0x0006EB20
// Status: matching
// Turns the offsets of the keys of a camera animation (version 0x1C1) into pointers and negates the z of its
// positions and targets; other versions print a debug message ("only 4-parameter camera
// motions are supported").
// The keys pointer is relocated first in the source: relocated last, the loop
// counter and the key pointer swap esi and edx.
void __stdcall RelocateCameraMotion(CameraAnim * anim) {
	if (anim->version == 0x1C1) {
		DWORD base = (DWORD)anim;
		CameraPath * path = (CameraPath *)((DWORD)anim->path + base);
		anim->path = path;
		path->position = (CameraKeyVector *)((DWORD)path->position + base);
		path->target = (CameraKeyVector *)((DWORD)path->target + base);
		path->roll = (CameraKeyValue *)((DWORD)path->roll + base);
		path->fov = (CameraKeyValue *)((DWORD)path->fov + base);
		UINT i;
		CameraKeyVector * key;
		for (i = 0, key = path->position; i < path->positionCount; i++, key++) {
			key->value.z *= -1.0f;
		}
		for (i = 0, key = path->target; i < path->targetCount; i++, key++) {
			key->value.z *= -1.0f;
		}
		return;
	}
	OutputDebugStringA("\202S\203p\203\211\203\201\201[\203^\203J\203\201\203\211\203\202\201[\203V\203\207\203\223\202\314\202\335\221\316\211\236\202\265\202\304\202\242\202\334\202\267");
}

// Address: 0x0006EBB0
// Status: matching
// Allocates size bytes aligned to 16; the block pointer is kept before them.
// The zero result initialized before operator new and the single return keep
// the zero in esi across the call, as the original does (an early return in
// the block, or a separate result alone, returns xor eax, eax instead).
void * __stdcall AllocAligned16(UINT size) {
	void * result = NULL;
	void * block = operator new(size + 0x14);
	if (block != NULL) {
		void * aligned = (void *)(((DWORD)block + 0x13) & ~0xF);
		((void **)aligned)[-1] = block;
		result = aligned;
	}
	return result;
}

// Address: 0x0006EBE0
// Status: matching
// Frees a block of AllocAligned16.
void __stdcall FreeAligned16(void * block) {
	operator delete(((void **)block)[-1]);
}

// CMessageBox ///////////////////////////////////////////////////////////

// Address: 0x0006F200
// Status: matching
// Copies the message; unless flag 0x80000 is set, takes the box sprites. The
// screen fades to 0xAA000000 without them.
CMessageBox::CMessageBox(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, char * message, int timeout, UINT flags, int controller) :
	CDrawBase(lpParent, ActID, ActFlag) {
	this->m_dwZSort = 0xF;
	this->message = NULL;
	UINT size = strlen(message) + 1;
	this->message = (char *)operator new(size);
	memcpy(this->message, message, size);
	this->sprites[0] = NULL;
	this->sprites[1] = NULL;
	this->sprites[2] = NULL;
	this->anim = NULL;
	this->timeout = timeout;
	this->flags = flags;
	this->controller = controller;
	this->position.x = -32.0f;
	this->position.y = 24.0f;
	this->position.z = 1220.0f;
	this->state = 0;
	this->timer = 0;
	if (!(flags & 0x80000)) {
		this->sprites[0] = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, 1, 0xFA);
		this->sprites[1] = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, 1, 0x69);
		this->sprites[2] = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, 1, 0x6A);
		this->anim = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, 2, 0x11);
		this->frame = 0.0f;
	}
	if (this->sprites[0] == NULL) {
		SetFadeEndColour(0xAA000000, 1.0f / 60.0f);
	}
}

// Address: 0x0006EC00
// Status: matching
CMessageBox::~CMessageBox() {
	if (this->sprites[0] == NULL) {
		SetFadeEndColour(0, 1.0f / 60.0f);
	}
	if (this->message != NULL) {
		delete this->message;
	}
}

// Address: 0x0006EC80
// Status: matching
// Phase 7 sets the sort depth; phase 0x13 draws the box, the button sprites
// (flags 0x1000000, 0x800000) and the message, centred with flag 0x2000000;
// flag 0x400000 then stops the game (CActMan::Fatal).
void CMessageBox::DrawListDefault(unsigned phase) {
	D3DRECT viewport;
	viewport.x1 = 0;
	viewport.y1 = 0;
	viewport.x2 = 640;
	viewport.y2 = 480;
	g_pMGameGLInterface->SetDepthBias(0.0f);
	g_pMGameGLInterface->setViewport(&viewport);
	g_pMGameGLInterface->SetProjection(0x222, 1.0f, 4000.0f);
	g_lpActMan->DrawChildren();
	D3DCOLOR colour = 0xFF000000;
	switch (phase) {
	case 7:
		this->m_fZ = 1.0f;
		break;
	case 0x13: {
		g_pMGameGLInterface->SetDepthBias(-28.5f);
		PushIdentityMatrix();
		TranslateCoord((float *)&this->position);
		if (this->sprites[0] != NULL) {
			this->sprites[0]->Draw(NULL, 0.0f);
		} else {
			colour = 0xFFFFFFFF;
		}
		if (this->flags & 0x1000000) {
			PushMatrix();
			Translate(45.0f, -33.5f, -19.0f);
			if (this->sprites[1] != NULL) {
				this->sprites[1]->Draw(this->anim, this->frame);
			}
			PopMatrix();
		}
		if (this->flags & 0x800000) {
			PushMatrix();
			Translate(48.0f, -33.5f, -19.0f);
			if (this->sprites[2] != NULL) {
				this->sprites[2]->Draw(this->anim, this->frame);
			}
			PopMatrix();
		}
		float position[2];
		position[0] = 128.0f;
		position[1] = 140.0f;
		if (this->flags & 0x2000000) {
			position[0] = 320.0f - TextStringWidth(1.0f, this->message) * 0.5f;
			position[1] = 227.0f;
		}
		drawTextNow(position[0], position[1], 1.0f, colour, 1.0f, 1.0f, this->message);
		PopMatrix();
		g_pMGameGLInterface->SetDepthBias(0.0f);
		if (this->flags & 0x400000) {
			g_lpActMan->Fatal();
		}
		break;
	}
	}
}

// Address: 0x0006EE90
// Status: matching
// Any controller: B (flag 0x8000000) or A (0x20000000) closes the box, as
// does any connected controller with flag 0x200000; with bit 31, X or Y go to
// the dashboard (XLaunchNewImageA, reason 2).
void CMessageBox::CheckAnyPadInput() {
	if (((g_inputs[0].pressedButtonMask & ePAD_A) || (g_inputs[1].pressedButtonMask & ePAD_A) ||
	     (g_inputs[2].pressedButtonMask & ePAD_A) || (g_inputs[3].pressedButtonMask & ePAD_A)) &&
	    (this->flags & 0x8000000)) {
		this->SetDelete(this);
		this->SetDeleteChild(this->m_lpChild);
		return;
	}
	if (((g_inputs[0].pressedButtonMask & ePAD_START) || (g_inputs[1].pressedButtonMask & ePAD_START) ||
	     (g_inputs[2].pressedButtonMask & ePAD_START) || (g_inputs[3].pressedButtonMask & ePAD_START)) &&
	    (this->flags & 0x20000000)) {
		this->SetDelete(this);
		this->SetDeleteChild(this->m_lpChild);
		return;
	}
	if (this->flags & 0x200000) {
		for (int i = 0; i < 4; i++) {
			if (g_inputs[i].connected) {
				this->SetDelete(this);
				this->SetDeleteChild(this->m_lpChild);
				return;
			}
		}
	}
	if (((g_inputs[0].pressedButtonMask & ePAD_B) || (g_inputs[1].pressedButtonMask & ePAD_B) ||
	     (g_inputs[2].pressedButtonMask & ePAD_B) || (g_inputs[3].pressedButtonMask & ePAD_B)) &&
	    (this->flags & 0x80000000)) {
		LD_LAUNCH_DASHBOARD launch;
		memset(&launch, 0, sizeof(launch));
		launch.dwReason = 2;
		XLaunchNewImage(NULL, (LAUNCH_DATA *)&launch);
	} else if (((g_inputs[0].pressedButtonMask & ePAD_BACK) || (g_inputs[1].pressedButtonMask & ePAD_BACK) ||
	            (g_inputs[2].pressedButtonMask & ePAD_BACK) || (g_inputs[3].pressedButtonMask & ePAD_BACK)) &&
	           (this->flags & 0x80000000)) {
		LD_LAUNCH_DASHBOARD launch;
		memset(&launch, 0, sizeof(launch));
		launch.dwReason = 2;
		XLaunchNewImage(NULL, (LAUNCH_DATA *)&launch);
	}
}

// Address: 0x0006EFF0
// Status: matching
// As CheckAnyPadInput for the box's controller; with flag 0x100000 a connecting
// controller becomes the active one.
void CMessageBox::CheckOwnerPadInput() {
	int controller = this->controller;
	UINT pressed = g_inputs[controller].pressedButtonMask;
	if ((pressed & ePAD_A) && (this->flags & 0x8000000)) {
		this->SetDelete(this);
		this->SetDeleteChild(this->m_lpChild);
		return;
	}
	if ((pressed & ePAD_START) && (this->flags & 0x20000000)) {
		this->SetDelete(this);
		this->SetDeleteChild(this->m_lpChild);
		return;
	}
	if ((this->flags & 0x200000) && g_inputs[controller].connected) {
		if (this->flags & 0x100000) {
			g_activeController = controller;
		}
		this->SetDelete(this);
		this->SetDeleteChild(this->m_lpChild);
		return;
	}
	if ((pressed & ePAD_B) && (this->flags & 0x80000000)) {
		LD_LAUNCH_DASHBOARD launch;
		memset(&launch, 0, sizeof(launch));
		launch.dwReason = 2;
		XLaunchNewImage(NULL, (LAUNCH_DATA *)&launch);
	} else if ((pressed & ePAD_BACK) && (this->flags & 0x80000000)) {
		LD_LAUNCH_DASHBOARD launch;
		memset(&launch, 0, sizeof(launch));
		launch.dwReason = 2;
		XLaunchNewImage(NULL, (LAUNCH_DATA *)&launch);
	}
}

// Address: 0x0006F100
// Status: matching
void CMessageBox::setMessage(char * msg, int timeout, UINT flags, int controller) {
	if (this->message != NULL) {
		delete this->message;
	}
	this->message = NULL;
	UINT size = strlen(msg) + 1;
	this->message = (char *)operator new(size);
	memcpy(this->message, msg, size);
	this->timeout = timeout;
	this->flags = flags;
	this->controller = controller;
}

// Address: 0x0006F190
// Status: matching
// TRUE when no message box exists.
BOOL IsMessageBoxAbsent() {
	return g_lpActMan->GetAction(eACTID_MESSAGEBOX) == NULL;
}

// Address: 0x0006F1B0
// Status: matching
// Checks that a save exists or fits, and its signature; on failure sets eGLOBAL_SAVELOADERR
// (1: no space, 2: damaged) and returns FALSE.
BOOL CheckSaveIntegrity() {
	g_lpActMan->SetGlobal(eGLOBAL_SAVELOADERR, 0);
	if (!g_XboxSaveManager.CanSave(NULL)) {
		g_lpActMan->SetGlobal(eGLOBAL_SAVELOADERR, 1);
		return FALSE;
	}
	if (g_XboxSaveManager.CheckSaveSignature() < 0) {
		g_lpActMan->SetGlobal(eGLOBAL_SAVELOADERR, 2);
		return FALSE;
	}
	return TRUE;
}

// Address: 0x0006F380
// Status: matching
// CMessageBox::`scalar_deleting_destructor', generated with the vtable
// by the constructor.

// Slots 4, 7, 10 and 13 are folded into 0x000AECC0, slots 6, 9, 12 and 15
// into 0x000B3DE0 (other objects' identical bodies)
inline void CMessageBox::Exec0Event() {
	this->Exec0Default();
}

inline void CMessageBox::DrawListEvent(unsigned phase) {
	this->DrawListDefault(phase);
}

inline void CMessageBox::Exec0CoveredPause() {
	this->Exec0Default();
}

inline void CMessageBox::DrawListCoveredPause(unsigned phase) {
	this->DrawListDefault(phase);
}

inline void CMessageBox::Exec0FreezeCam() {
	this->Exec0Default();
}

inline void CMessageBox::DrawListFreezeCam(unsigned phase) {
	this->DrawListDefault(phase);
}

inline void CMessageBox::Exec0UncoveredPause() {
	this->Exec0Default();
}

inline void CMessageBox::DrawListUncoveredPause(unsigned phase) {
	this->DrawListDefault(phase);
}

