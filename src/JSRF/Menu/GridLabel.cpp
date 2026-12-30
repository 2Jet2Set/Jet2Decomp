/* JSRF Decompilation: JSRF/Menu/GridLabel.cpp
CGridLabel, the label of one player in the character grid.
*/

#include "GridLabel.hpp"
#include "../Files/Files.hpp"

// Address: 0x00119F70
// Status: matching
CGridLabel::CGridLabel(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, int playerIndex, UINT cursorId) :
	CActBase(lpParent, ActID, ActFlag) {
	this->player = playerIndex;
	this->cursor = (eACTID)cursorId;
	this->unused_0x44 = 0;
	this->cellLabel = (CModel *)FileGet(eFILETYPE_GARAGE, 1, eGARAGEDATA_MODEL, 10);
	this->playerTag = (CModel *)FileGet(eFILETYPE_GARAGE, 1, eGARAGEDATA_MODEL, 12);
	this->playerPositions = (D3DVECTOR *)FileGet(eFILETYPE_GARAGE, 1, eGARAGEDATA_TABLE, 2);
	this->position.x = -32.0f;
	this->position.y = 24.0f;
	this->position.z = 1220.0f;
}

// Address: 0x0011A020
// Status: matching
// Not declared in the original: the implicit destructor.
CGridLabel::~CGridLabel() {
}

// Address: 0x0011A030
// Status: matching
// Leaves when the versus menu shows another page.
void CGridLabel::Exec0Default() {
	CVersusMenu * versus = (CVersusMenu *)g_lpActMan->GetAction(eACTID_VERSUSMENU);
	if (versus->ShownPage() != eVERSUSPAGE_CHARACTERS && this != NULL) {
		this->SetDelete(this);
		this->SetDeleteChild(this->m_lpChild);
	}
}

// Address: 0x0011A070
// Status: matching
// Draws the name of the character under the player's cursor at the place of the player, and the
// tag of the player when the pad is shared.
void CGridLabel::DrawListDefault(unsigned phase) {
	CCharacterGrid * menu = (CCharacterGrid *)this->getParentAction();
	CGridCursor * cursor = (CGridCursor *)g_lpActMan->GetAction(this->cursor);
	switch (phase) {
	case eDRAWPHASE_OPAQUE1:
	case eDRAWPHASE_SORTED1:
	case eDRAWPHASE_OPAQUE2:
	case eDRAWPHASE_SORTED2:
		g_pMGameGLInterface->SetDepthBias(-26.0f);
		PushIdentityMatrix();
		TranslateCoord(&this->position);
		if (cursor->IsActive() != 0 && menu->cells[cursor->GetCell()].unlocked != 0 && this->cellLabel != NULL) {
			SpriteTexMatrix source;
			PushMatrix();
			TranslateCoord(&this->playerPositions[this->player + 4]);
			menu->GetCellVTexMatrix(cursor->GetCell(), source.values);
			this->cellLabel->entryList->SetTextureTransformKind(0, eTEXTURETRANSFORM_TEXCOORDS);
			this->cellLabel->entryList->SetTextureTransform(0, source.values);
			this->cellLabel->Draw(NULL, 0.0f);
			this->cellLabel->entryList->ResetTextureTransform(0);
			PopMatrix();
		}
		if (menu->IsSharingPad(this->player) != 0 && this->playerTag != NULL) {
			PushMatrix();
			TranslateCoord(&g_playerTagPositions[this->player]);
			this->playerTag->Draw(NULL, 0.0f);
			PopMatrix();
		}
		PopMatrix();
		g_pMGameGLInterface->SetDepthBias(0.0f);
		break;
	case eDRAWPHASE_DEPTH2:
		this->m_fZ = 0.9f;
		break;
	}
}

// Address: 0x0011A1F0
// Status: matching
// CGridLabel::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x00224FF8
D3DVECTOR g_playerTagPositions[4] = {
	{ 13.10336f, -17.61742f, 0.95919f },
	{ 50.57252f, -17.61742f, 0.95919f },
	{ 13.10336f, -30.372612f, 0.95919f },
	{ 50.57252f, -30.372612f, 0.95919f }
};
