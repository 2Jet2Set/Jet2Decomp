/* JSRF Decompilation: JSRF/Menu/CEndingScene.cpp
CEndingPicturesParent, which makes the ending pictures.
*/

#include "CEndingScene.hpp"

// Address: 0x000728E0
// Status: matching
CEndingPicturesParent::CEndingPicturesParent(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag) :
	CDrawBase(lpParent, ActID, ActFlag) {
	new CEndingPictures(this, eACTID_ENDINGPICTURES, eACTFLAG_BLENDED2);
}

// Address: 0x000728C0
// Status: matching
CEndingPicturesParent::~CEndingPicturesParent() {
}

// Address: 0x000728D0
// Status: matching
void CEndingPicturesParent::Exec0Default() {
	g_lpActMan->DrawChildren();
}

// Address: 0x00072970
// Status: matching
// CEndingPicturesParent::`scalar_deleting_destructor', generated with the vtable.

inline void CEndingPicturesParent::DrawListDefault(unsigned phase) {
	g_lpActMan->DrawChildren();
}
