/* JSRF Decompilation: JSRF/Event/Action.cpp
CActBase, CDrawBase and CPlayerBase, the base classes of everything the game runs and draws. A file of its own
beside ActMan.cpp: with CActMan's functions in view the constructor of CActBase compiles differently.
*/

#include <string.h>
#include <stddef.h>
#include "Action.hpp"
#include "ActSequence.hpp"
#include "../../MUSASHI/MMatrix.hpp"

// Address: 0x00012100
// Status: matching
CActBase::CActBase(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag) {
	g_lpActMan->RegisterAction(ActID, this);

	this->m_lpParent        = NULL;
	this->m_lpChild         = NULL;
	this->m_lpSiblingBefore = NULL;
	this->m_lpSiblingNext   = NULL;
	this->m_ActID           = ActID;
	this->m_ActFlag         = ActFlag;

	this->insertActionTree(lpParent);

	this->m_dwZSort         = 0;
	this->m_dwDrawChildMask = 1;

	g_lpActMan->m_dwActCount += 1;
}

// Address: 0x00011000
// Status: matching
CActBase::~CActBase() {
	if (m_lpSiblingBefore) {
		if (m_lpSiblingNext) m_lpSiblingNext->m_lpSiblingBefore = m_lpSiblingBefore;
		m_lpSiblingBefore->m_lpSiblingNext = m_lpSiblingNext;
	} else {
		if (m_lpSiblingNext) m_lpSiblingNext->m_lpSiblingBefore = NULL;

		// the parent's first child, or the root of the tree, is the next sibling now
		if (m_lpParent) m_lpParent->m_lpChild       = m_lpSiblingNext;
		else            g_lpActMan->m_lpActExecRoot = m_lpSiblingNext;
	}

	g_lpActMan->m_dwActCount--;
}

// Address: 0x00011070
// Status: matching
void CActBase::recursiveExec0Default() {
	for (CActBase* lpAct = this; lpAct != NULL; lpAct = lpAct->m_lpSiblingNext) {
		if (lpAct->m_ActFlag & eACTFLAG_DELETE) {
			continue;
		}

		IdentityMatrix();
		lpAct->Exec0Default();

		if (lpAct->m_lpChild) {
			lpAct->m_lpChild->recursiveExec0Default();
		}
	}
}

// Address: 0x00011D00
// Status: matching
void CActBase::recursiveExec1Default() {
	CActBase* lpAct = this;
	while (lpAct) {
		CActBase* lpSibling = lpAct->m_lpSiblingNext;
		
		if (lpAct->m_ActFlag & eACTFLAG_DELETE) {
			deleteActionChild(lpAct->m_lpChild);
			delete lpAct;
		}

		else {
			IdentityMatrix();
			lpAct->Exec1Default();

			CActBase* lpChild = lpAct->m_lpChild;
			if (lpAct->m_ActFlag & eACTFLAG_DELETE) {
				deleteActionChild(lpChild);
				delete lpAct;
			}
			
			else if (lpChild) {
				lpChild->recursiveExec1Default();
			}
		}
		
		lpAct = lpSibling;
	}
}

// Address: 0x000110A0
// Status: matching
// Draws the actions from this one on along m_lpDrawNext that have one of the flags flagFilterAny1, all of
// flagFilterAll, none of flagFilterNone, and a bit of the camera's mask. In a sorted pass they set m_fZ first
// (drawArg1) and are drawn from the farthest to the nearest (drawArg2). Those with a flag of flagFilterAny2
// are drawn a second time, moved by their m_vPortalOffset.
void CActBase::drawManyDefault(
	eACTFLAG flagFilterAny1,
	int      drawArg1,
	int      drawArg2,
	eACTFLAG flagFilterAll,
	unsigned otherBitfieldFilterAny,
	eACTFLAG flagFilterNone,
	eACTFLAG flagFilterAny2
) {
	CActBase * lpAct;

	if (flagFilterAny1 & (eACTFLAG_SORTED1 | eACTFLAG_SORTED2 | eACTFLAG_SORTED3)) {
		g_lpActMan->initSortDrawList();
		if (this != NULL) {
			lpAct = this;
			do {
				if ((flagFilterAny1 & lpAct->m_ActFlag) != 0 &&
				    (lpAct->m_dwDrawChildMask & otherBitfieldFilterAny) != 0 &&
				    (lpAct->m_ActFlag & flagFilterAll) == flagFilterAll) {
					PushMatrix();
					if ((lpAct->m_ActFlag & flagFilterNone) == 0) {
						lpAct->DrawListDefault(drawArg1);
						// a key that sorts as the float does
						if (lpAct->m_fZ >= 0.0f) {
							lpAct->m_dwZSort = *(DWORD *)&lpAct->m_fZ | 0x80000000;
						} else {
							lpAct->m_dwZSort = 0 - *(DWORD *)&lpAct->m_fZ;
						}
						g_lpActMan->InsertDrawSortList(lpAct);
					}
					PopMatrix();
				}
				lpAct = lpAct->m_lpDrawNext;
			} while (lpAct != NULL);
		}
		g_lpActMan->sortDrawList();
		lpAct = g_lpActMan->getSortList();
		if (lpAct != NULL) {
			do {
				PushMatrix();
				if ((lpAct->m_ActFlag & flagFilterAny2) != 0) {
					PushMatrix();
					TranslateCoord(lpAct->m_vPortalOffset);
					lpAct->DrawListDefault(drawArg2);
					PopMatrix();
				}
				lpAct->DrawListDefault(drawArg2);
				PopMatrix();
				lpAct = lpAct->m_lpZSort;
			} while (lpAct != NULL);
		}
	} else {
		for (lpAct = this; lpAct != NULL; lpAct = lpAct->m_lpDrawNext) {
			if ((flagFilterAny1 & lpAct->m_ActFlag) != 0 &&
			    (lpAct->m_dwDrawChildMask & otherBitfieldFilterAny) != 0 &&
			    (lpAct->m_ActFlag & flagFilterAll) == flagFilterAll) {
				PushMatrix();
				if ((flagFilterNone & lpAct->m_ActFlag) == 0) {
					if ((flagFilterAny2 & lpAct->m_ActFlag) != 0) {
						PushMatrix();
						TranslateCoord(lpAct->m_vPortalOffset);
						lpAct->DrawListDefault(drawArg1);
						PopMatrix();
					}
					lpAct->DrawListDefault(drawArg1);
				}
				PopMatrix();
			}
		}
	}
}

// Address: 0x00011220
// Status: matching
// Draws the actions below a camera when all else is drawn; those with eACTFLAG_DRAWEARLY are drawn by
// drawEarlyTreeDefault right after the draw list.
void CActBase::drawLateTreeDefault() {
	for (CActBase* lpAct = this; lpAct != NULL; lpAct = lpAct->m_lpSiblingNext) {
		if (!(lpAct->m_ActFlag & eACTFLAG_DRAWEARLY)) {
			PushMatrix();
			lpAct->DrawListDefault(0);
			PopMatrix();
		}

		if (lpAct->m_lpChild) {
			lpAct->m_lpChild->drawLateTreeDefault();
		}
	}
}

// Address: 0x00011260
// Status: matching
void CActBase::drawEarlyTreeDefault() {
	for (CActBase* lpAct = this; lpAct != NULL; lpAct = lpAct->m_lpSiblingNext) {
		if (lpAct->m_ActFlag & eACTFLAG_DRAWEARLY) {
			PushMatrix();
			lpAct->DrawListDefault(0);
			PopMatrix();
		}

		if (lpAct->m_lpChild) {
			lpAct->m_lpChild->drawEarlyTreeDefault();
		}
	}
}

// Address: 0x000112A0
// Status: matching
void CActBase::recursiveExec0Event() {
	for (CActBase* lpAct = this; lpAct != NULL; lpAct = lpAct->m_lpSiblingNext) {
		if (lpAct->m_ActFlag & eACTFLAG_DELETE) {
			continue;
		}

		IdentityMatrix();
		lpAct->Exec0Event();

		if (lpAct->m_lpChild) {
			lpAct->m_lpChild->recursiveExec0Event();
		}
	}
}

// Address: 0x00011DA0
// Status: matching
void CActBase::recursiveExec1Event() {
	CActBase* lpAct = this;
	while (lpAct) {
		CActBase* lpSibling = lpAct->m_lpSiblingNext;
		
		if (lpAct->m_ActFlag & eACTFLAG_DELETE) {
			deleteActionChild(lpAct->m_lpChild);
			delete lpAct;
		}

		else {
			IdentityMatrix();
			lpAct->Exec1Event();

			CActBase* lpChild = lpAct->m_lpChild;
			if (lpAct->m_ActFlag & eACTFLAG_DELETE) {
				deleteActionChild(lpChild);
				delete lpAct;
			}
			
			else if (lpChild) {
				lpChild->recursiveExec1Event();
			}
		}
		
		lpAct = lpSibling;
	}
}

// Address: 0x000112D0
// Status: matching
// As drawManyDefault, with DrawListEvent.
void CActBase::drawManyEvent(
	eACTFLAG flagFilterAny1,
	int      drawArg1,
	int      drawArg2,
	eACTFLAG flagFilterAll,
	unsigned otherBitfieldFilterAny,
	eACTFLAG flagFilterNone,
	eACTFLAG flagFilterAny2
) {
	CActBase * lpAct;

	if (flagFilterAny1 & (eACTFLAG_SORTED1 | eACTFLAG_SORTED2 | eACTFLAG_SORTED3)) {
		g_lpActMan->initSortDrawList();
		if (this != NULL) {
			lpAct = this;
			do {
				if ((flagFilterAny1 & lpAct->m_ActFlag) != 0 &&
				    (lpAct->m_dwDrawChildMask & otherBitfieldFilterAny) != 0 &&
				    (lpAct->m_ActFlag & flagFilterAll) == flagFilterAll) {
					PushMatrix();
					if ((lpAct->m_ActFlag & flagFilterNone) == 0) {
						lpAct->DrawListEvent(drawArg1);
						if (lpAct->m_fZ >= 0.0f) {
							lpAct->m_dwZSort = *(DWORD *)&lpAct->m_fZ | 0x80000000;
						} else {
							lpAct->m_dwZSort = 0 - *(DWORD *)&lpAct->m_fZ;
						}
						g_lpActMan->InsertDrawSortList(lpAct);
					}
					PopMatrix();
				}
				lpAct = lpAct->m_lpDrawNext;
			} while (lpAct != NULL);
		}
		g_lpActMan->sortDrawList();
		lpAct = g_lpActMan->getSortList();
		if (lpAct != NULL) {
			do {
				PushMatrix();
				if ((lpAct->m_ActFlag & flagFilterAny2) != 0) {
					PushMatrix();
					TranslateCoord(lpAct->m_vPortalOffset);
					lpAct->DrawListEvent(drawArg2);
					PopMatrix();
				}
				lpAct->DrawListEvent(drawArg2);
				PopMatrix();
				lpAct = lpAct->m_lpZSort;
			} while (lpAct != NULL);
		}
	} else {
		for (lpAct = this; lpAct != NULL; lpAct = lpAct->m_lpDrawNext) {
			if ((flagFilterAny1 & lpAct->m_ActFlag) != 0 &&
			    (lpAct->m_dwDrawChildMask & otherBitfieldFilterAny) != 0 &&
			    (lpAct->m_ActFlag & flagFilterAll) == flagFilterAll) {
				PushMatrix();
				if ((flagFilterNone & lpAct->m_ActFlag) == 0) {
					if ((flagFilterAny2 & lpAct->m_ActFlag) != 0) {
						PushMatrix();
						TranslateCoord(lpAct->m_vPortalOffset);
						lpAct->DrawListEvent(drawArg1);
						PopMatrix();
					}
					lpAct->DrawListEvent(drawArg1);
				}
				PopMatrix();
			}
		}
	}
}

// Address: 0x00011450
// Status: matching
void CActBase::drawLateTreeEvent() {
	for (CActBase* lpAct = this; lpAct != NULL; lpAct = lpAct->m_lpSiblingNext) {
		if (!(lpAct->m_ActFlag & eACTFLAG_DRAWEARLY)) {
			PushMatrix();
			lpAct->DrawListEvent(0);
			PopMatrix();
		}

		if (lpAct->m_lpChild) {
			lpAct->m_lpChild->drawLateTreeEvent();
		}
	}
}

// Address: 0x00011490
// Status: matching
void CActBase::drawEarlyTreeEvent() {
	for (CActBase* lpAct = this; lpAct != NULL; lpAct = lpAct->m_lpSiblingNext) {
		if (lpAct->m_ActFlag & eACTFLAG_DRAWEARLY) {
			PushMatrix();
			lpAct->DrawListEvent(0);
			PopMatrix();
		}

		if (lpAct->m_lpChild) {
			lpAct->m_lpChild->drawEarlyTreeEvent();
		}
	}
}

// Address: 0x000114D0
// Status: matching
void CActBase::recursiveExec0CoveredPause() {
	for (CActBase* lpAct = this; lpAct != NULL; lpAct = lpAct->m_lpSiblingNext) {
		if (lpAct->m_ActFlag & eACTFLAG_DELETE) {
			continue;
		}

		IdentityMatrix();
		lpAct->Exec0CoveredPause();

		if (lpAct->m_lpChild) {
			lpAct->m_lpChild->recursiveExec0CoveredPause();
		}
	}
}

// Address: 0x00011E40
// Status: matching
void CActBase::recursiveExec1CoveredPause() {
	CActBase* lpAct = this;
	while (lpAct) {
		CActBase* lpSibling = lpAct->m_lpSiblingNext;
		
		if (lpAct->m_ActFlag & eACTFLAG_DELETE) {
			deleteActionChild(lpAct->m_lpChild);
			delete lpAct;
		}

		else {
			IdentityMatrix();
			lpAct->Exec1CoveredPause();

			CActBase* lpChild = lpAct->m_lpChild;
			if (lpAct->m_ActFlag & eACTFLAG_DELETE) {
				deleteActionChild(lpChild);
				delete lpAct;
			}
			
			else if (lpChild) {
				lpChild->recursiveExec1CoveredPause();
			}
		}
		
		lpAct = lpSibling;
	}
}

// Address: 0x00011500
// Status: matching
// As drawManyDefault, with DrawListCoveredPause.
void CActBase::drawManyCoveredPause(
	eACTFLAG flagFilterAny1,
	int      drawArg1,
	int      drawArg2,
	eACTFLAG flagFilterAll,
	unsigned otherBitfieldFilterAny,
	eACTFLAG flagFilterNone,
	eACTFLAG flagFilterAny2
) {
	CActBase * lpAct;

	if (flagFilterAny1 & (eACTFLAG_SORTED1 | eACTFLAG_SORTED2 | eACTFLAG_SORTED3)) {
		g_lpActMan->initSortDrawList();
		if (this != NULL) {
			lpAct = this;
			do {
				if ((flagFilterAny1 & lpAct->m_ActFlag) != 0 &&
				    (lpAct->m_dwDrawChildMask & otherBitfieldFilterAny) != 0 &&
				    (lpAct->m_ActFlag & flagFilterAll) == flagFilterAll) {
					PushMatrix();
					if ((lpAct->m_ActFlag & flagFilterNone) == 0) {
						lpAct->DrawListCoveredPause(drawArg1);
						if (lpAct->m_fZ >= 0.0f) {
							lpAct->m_dwZSort = *(DWORD *)&lpAct->m_fZ | 0x80000000;
						} else {
							lpAct->m_dwZSort = 0 - *(DWORD *)&lpAct->m_fZ;
						}
						g_lpActMan->InsertDrawSortList(lpAct);
					}
					PopMatrix();
				}
				lpAct = lpAct->m_lpDrawNext;
			} while (lpAct != NULL);
		}
		g_lpActMan->sortDrawList();
		lpAct = g_lpActMan->getSortList();
		if (lpAct != NULL) {
			do {
				PushMatrix();
				if ((lpAct->m_ActFlag & flagFilterAny2) != 0) {
					PushMatrix();
					TranslateCoord(lpAct->m_vPortalOffset);
					lpAct->DrawListCoveredPause(drawArg2);
					PopMatrix();
				}
				lpAct->DrawListCoveredPause(drawArg2);
				PopMatrix();
				lpAct = lpAct->m_lpZSort;
			} while (lpAct != NULL);
		}
	} else {
		for (lpAct = this; lpAct != NULL; lpAct = lpAct->m_lpDrawNext) {
			if ((flagFilterAny1 & lpAct->m_ActFlag) != 0 &&
			    (lpAct->m_dwDrawChildMask & otherBitfieldFilterAny) != 0 &&
			    (lpAct->m_ActFlag & flagFilterAll) == flagFilterAll) {
				PushMatrix();
				if ((flagFilterNone & lpAct->m_ActFlag) == 0) {
					if ((flagFilterAny2 & lpAct->m_ActFlag) != 0) {
						PushMatrix();
						TranslateCoord(lpAct->m_vPortalOffset);
						lpAct->DrawListCoveredPause(drawArg1);
						PopMatrix();
					}
					lpAct->DrawListCoveredPause(drawArg1);
				}
				PopMatrix();
			}
		}
	}
}

// Address: 0x00011680
// Status: matching
void CActBase::drawLateTreeCoveredPause() {
	for (CActBase* lpAct = this; lpAct != NULL; lpAct = lpAct->m_lpSiblingNext) {
		if (!(lpAct->m_ActFlag & eACTFLAG_DRAWEARLY)) {
			PushMatrix();
			lpAct->DrawListCoveredPause(0);
			PopMatrix();
		}

		if (lpAct->m_lpChild) {
			lpAct->m_lpChild->drawLateTreeCoveredPause();
		}
	}
}

// Address: 0x000116C0
// Status: matching
void CActBase::drawEarlyTreeCoveredPause() {
	for (CActBase* lpAct = this; lpAct != NULL; lpAct = lpAct->m_lpSiblingNext) {
		if (lpAct->m_ActFlag & eACTFLAG_DRAWEARLY) {
			PushMatrix();
			lpAct->DrawListCoveredPause(0);
			PopMatrix();
		}

		if (lpAct->m_lpChild) {
			lpAct->m_lpChild->drawEarlyTreeCoveredPause();
		}
	}
}

// Address: 0x00011700
// Status: matching
void CActBase::recursiveExec0FreezeCam() {
	for (CActBase* lpAct = this; lpAct != NULL; lpAct = lpAct->m_lpSiblingNext) {
		if (lpAct->m_ActFlag & eACTFLAG_DELETE) {
			continue;
		}

		IdentityMatrix();
		lpAct->Exec0FreezeCam();

		if (lpAct->m_lpChild) {
			lpAct->m_lpChild->recursiveExec0FreezeCam();
		}
	}
}

// Address: 0x00011EE0
// Status: matching
void CActBase::recursiveExec1FreezeCam() {
	CActBase* lpAct = this;
	while (lpAct) {
		CActBase* lpSibling = lpAct->m_lpSiblingNext;
		
		if (lpAct->m_ActFlag & eACTFLAG_DELETE) {
			deleteActionChild(lpAct->m_lpChild);
			delete lpAct;
		}

		else {
			IdentityMatrix();
			lpAct->Exec1FreezeCam();

			CActBase* lpChild = lpAct->m_lpChild;
			if (lpAct->m_ActFlag & eACTFLAG_DELETE) {
				deleteActionChild(lpChild);
				delete lpAct;
			}
			
			else if (lpChild) {
				lpChild->recursiveExec1FreezeCam();
			}
		}
		
		lpAct = lpSibling;
	}
}

// Address: 0x00011730
// Status: matching
// As drawManyDefault, with DrawListFreezeCam.
void CActBase::drawManyFreezeCam(
	eACTFLAG flagFilterAny1,
	int      drawArg1,
	int      drawArg2,
	eACTFLAG flagFilterAll,
	unsigned otherBitfieldFilterAny,
	eACTFLAG flagFilterNone,
	eACTFLAG flagFilterAny2
) {
	CActBase * lpAct;

	if (flagFilterAny1 & (eACTFLAG_SORTED1 | eACTFLAG_SORTED2 | eACTFLAG_SORTED3)) {
		g_lpActMan->initSortDrawList();
		if (this != NULL) {
			lpAct = this;
			do {
				if ((flagFilterAny1 & lpAct->m_ActFlag) != 0 &&
				    (lpAct->m_dwDrawChildMask & otherBitfieldFilterAny) != 0 &&
				    (lpAct->m_ActFlag & flagFilterAll) == flagFilterAll) {
					PushMatrix();
					if ((lpAct->m_ActFlag & flagFilterNone) == 0) {
						lpAct->DrawListFreezeCam(drawArg1);
						if (lpAct->m_fZ >= 0.0f) {
							lpAct->m_dwZSort = *(DWORD *)&lpAct->m_fZ | 0x80000000;
						} else {
							lpAct->m_dwZSort = 0 - *(DWORD *)&lpAct->m_fZ;
						}
						g_lpActMan->InsertDrawSortList(lpAct);
					}
					PopMatrix();
				}
				lpAct = lpAct->m_lpDrawNext;
			} while (lpAct != NULL);
		}
		g_lpActMan->sortDrawList();
		lpAct = g_lpActMan->getSortList();
		if (lpAct != NULL) {
			do {
				PushMatrix();
				if ((lpAct->m_ActFlag & flagFilterAny2) != 0) {
					PushMatrix();
					TranslateCoord(lpAct->m_vPortalOffset);
					lpAct->DrawListFreezeCam(drawArg2);
					PopMatrix();
				}
				lpAct->DrawListFreezeCam(drawArg2);
				PopMatrix();
				lpAct = lpAct->m_lpZSort;
			} while (lpAct != NULL);
		}
	} else {
		for (lpAct = this; lpAct != NULL; lpAct = lpAct->m_lpDrawNext) {
			if ((flagFilterAny1 & lpAct->m_ActFlag) != 0 &&
			    (lpAct->m_dwDrawChildMask & otherBitfieldFilterAny) != 0 &&
			    (lpAct->m_ActFlag & flagFilterAll) == flagFilterAll) {
				PushMatrix();
				if ((flagFilterNone & lpAct->m_ActFlag) == 0) {
					if ((flagFilterAny2 & lpAct->m_ActFlag) != 0) {
						PushMatrix();
						TranslateCoord(lpAct->m_vPortalOffset);
						lpAct->DrawListFreezeCam(drawArg1);
						PopMatrix();
					}
					lpAct->DrawListFreezeCam(drawArg1);
				}
				PopMatrix();
			}
		}
	}
}

// Address: 0x000118B0
// Status: matching
void CActBase::drawLateTreeFreezeCam() {
	for (CActBase* lpAct = this; lpAct != NULL; lpAct = lpAct->m_lpSiblingNext) {
		if (!(lpAct->m_ActFlag & eACTFLAG_DRAWEARLY)) {
			PushMatrix();
			lpAct->DrawListFreezeCam(0);
			PopMatrix();
		}

		if (lpAct->m_lpChild) {
			lpAct->m_lpChild->drawLateTreeFreezeCam();
		}
	}
}

// Address: 0x000118F0
// Status: matching
void CActBase::drawEarlyTreeFreezeCam() {
	for (CActBase* lpAct = this; lpAct != NULL; lpAct = lpAct->m_lpSiblingNext) {
		if (lpAct->m_ActFlag & eACTFLAG_DRAWEARLY) {
			PushMatrix();
			lpAct->DrawListFreezeCam(0);
			PopMatrix();
		}

		if (lpAct->m_lpChild) {
			lpAct->m_lpChild->drawEarlyTreeFreezeCam();
		}
	}
}

// Address: 0x00011930
// Status: matching
void CActBase::recursiveExec0UncoveredPause() {
	for (CActBase* lpAct = this; lpAct != NULL; lpAct = lpAct->m_lpSiblingNext) {
		if (lpAct->m_ActFlag & eACTFLAG_DELETE) {
			continue;
		}

		IdentityMatrix();
		lpAct->Exec0UncoveredPause();

		if (lpAct->m_lpChild) {
			lpAct->m_lpChild->recursiveExec0UncoveredPause();
		}
	}
}

// Address: 0x00011F80
// Status: matching
void CActBase::recursiveExec1UncoveredPause() {
	CActBase* lpAct = this;
	while (lpAct) {
		CActBase* lpSibling = lpAct->m_lpSiblingNext;
		
		if (lpAct->m_ActFlag & eACTFLAG_DELETE) {
			deleteActionChild(lpAct->m_lpChild);
			delete lpAct;
		}

		else {
			IdentityMatrix();
			lpAct->Exec1UncoveredPause();

			CActBase* lpChild = lpAct->m_lpChild;
			if (lpAct->m_ActFlag & eACTFLAG_DELETE) {
				deleteActionChild(lpChild);
				delete lpAct;
			}
			
			else if (lpChild) {
				lpChild->recursiveExec1UncoveredPause();
			}
		}
		
		lpAct = lpSibling;
	}
}

// Address: 0x00011960
// Status: matching
// As drawManyDefault, with DrawListUncoveredPause.
void CActBase::drawManyUncoveredPause(
	eACTFLAG flagFilterAny1,
	int      drawArg1,
	int      drawArg2,
	eACTFLAG flagFilterAll,
	unsigned otherBitfieldFilterAny,
	eACTFLAG flagFilterNone,
	eACTFLAG flagFilterAny2
) {
	CActBase * lpAct;

	if (flagFilterAny1 & (eACTFLAG_SORTED1 | eACTFLAG_SORTED2 | eACTFLAG_SORTED3)) {
		g_lpActMan->initSortDrawList();
		if (this != NULL) {
			lpAct = this;
			do {
				if ((flagFilterAny1 & lpAct->m_ActFlag) != 0 &&
				    (lpAct->m_dwDrawChildMask & otherBitfieldFilterAny) != 0 &&
				    (lpAct->m_ActFlag & flagFilterAll) == flagFilterAll) {
					PushMatrix();
					if ((lpAct->m_ActFlag & flagFilterNone) == 0) {
						lpAct->DrawListUncoveredPause(drawArg1);
						if (lpAct->m_fZ >= 0.0f) {
							lpAct->m_dwZSort = *(DWORD *)&lpAct->m_fZ | 0x80000000;
						} else {
							lpAct->m_dwZSort = 0 - *(DWORD *)&lpAct->m_fZ;
						}
						g_lpActMan->InsertDrawSortList(lpAct);
					}
					PopMatrix();
				}
				lpAct = lpAct->m_lpDrawNext;
			} while (lpAct != NULL);
		}
		g_lpActMan->sortDrawList();
		lpAct = g_lpActMan->getSortList();
		if (lpAct != NULL) {
			do {
				PushMatrix();
				if ((lpAct->m_ActFlag & flagFilterAny2) != 0) {
					PushMatrix();
					TranslateCoord(lpAct->m_vPortalOffset);
					lpAct->DrawListUncoveredPause(drawArg2);
					PopMatrix();
				}
				lpAct->DrawListUncoveredPause(drawArg2);
				PopMatrix();
				lpAct = lpAct->m_lpZSort;
			} while (lpAct != NULL);
		}
	} else {
		for (lpAct = this; lpAct != NULL; lpAct = lpAct->m_lpDrawNext) {
			if ((flagFilterAny1 & lpAct->m_ActFlag) != 0 &&
			    (lpAct->m_dwDrawChildMask & otherBitfieldFilterAny) != 0 &&
			    (lpAct->m_ActFlag & flagFilterAll) == flagFilterAll) {
				PushMatrix();
				if ((flagFilterNone & lpAct->m_ActFlag) == 0) {
					if ((flagFilterAny2 & lpAct->m_ActFlag) != 0) {
						PushMatrix();
						TranslateCoord(lpAct->m_vPortalOffset);
						lpAct->DrawListUncoveredPause(drawArg1);
						PopMatrix();
					}
					lpAct->DrawListUncoveredPause(drawArg1);
				}
				PopMatrix();
			}
		}
	}
}

// Address: 0x00011AE0
// Status: matching
void CActBase::drawLateTreeUncoveredPause() {
	for (CActBase* lpAct = this; lpAct != NULL; lpAct = lpAct->m_lpSiblingNext) {
		if (!(lpAct->m_ActFlag & eACTFLAG_DRAWEARLY)) {
			PushMatrix();
			lpAct->DrawListUncoveredPause(0);
			PopMatrix();
		}

		if (lpAct->m_lpChild) {
			lpAct->m_lpChild->drawLateTreeUncoveredPause();
		}
	}
}

// Address: 0x00011B20
// Status: matching
void CActBase::drawEarlyTreeUncoveredPause() {
	for (CActBase* lpAct = this; lpAct != NULL; lpAct = lpAct->m_lpSiblingNext) {
		if (lpAct->m_ActFlag & eACTFLAG_DRAWEARLY) {
			PushMatrix();
			lpAct->DrawListUncoveredPause(0);
			PopMatrix();
		}

		if (lpAct->m_lpChild) {
			lpAct->m_lpChild->drawEarlyTreeUncoveredPause();
		}
	}
}

// Address: 0x00012020
// Status: matching
void CActBase::insertActionTree(CActBase * lpParent) {
	if (lpParent) {
		if (lpParent->m_ActFlag & (eACTFLAG_CAMERACHILD | eACTFLAG_CAMERA)) {
			m_ActFlag = eACTFLAG(m_ActFlag | eACTFLAG_CAMERACHILD);
		}

		CActBase* lpChild = lpParent->m_lpChild;
		if (lpChild) {
			while (lpChild->m_lpSiblingNext) {
				lpChild = lpChild->m_lpSiblingNext;
			}

			lpChild->m_lpSiblingNext = this;
			m_lpSiblingBefore = lpChild;
			m_lpParent = lpParent;
			g_lpActMan->InsertDrawList(this);
			return;
		}

		lpParent->m_lpChild = this;
		m_lpParent = lpParent;
		g_lpActMan->InsertDrawList(this);
		return;
	}

	// without a parent: a child of the CActSequence, or the root when there is none yet
	if (g_lpActMan->m_lpActExecRoot) {
		CActBase* lpActSequence = g_lpActMan->GetAction(eACTID_ACTSEQUENCE);
		if (lpActSequence->m_lpChild) {
			appendSibling(lpActSequence->m_lpChild, lpActSequence);
			g_lpActMan->InsertDrawList(this);
			return;
		}

		lpActSequence->m_lpChild = this;
		m_lpParent = lpActSequence;
		g_lpActMan->InsertDrawList(this);
		return;
	}

	g_lpActMan->m_lpActExecRoot = this;
	m_lpParent = NULL;
	g_lpActMan->InsertDrawList(this);
}

// Address: 0x00011B60
// Status: matching
void CActBase::appendSibling(CActBase * lpSibling, CActBase * lpParent) {
	while (lpSibling->m_lpSiblingNext) {
		lpSibling = lpSibling->m_lpSiblingNext;
	}

	lpSibling->m_lpSiblingNext = this;
	m_lpSiblingBefore = lpSibling;
	m_lpParent = lpParent;
}

// Address: 0x00011B90
// Status: matching
inline void CActBase::deleteActionChild(CActBase * lpChild) {
	while (lpChild) {
		CActBase* lpSibling = lpChild->m_lpSiblingNext;

		if (lpChild->m_lpChild) {
			deleteActionChild(lpChild->m_lpChild);
		}

		delete lpChild;
		lpChild = lpSibling;
	}
}

// Address: 0x00011BD0
// Status: matching
CActBase * CActBase::getParentAction() {
	return this->m_lpParent;
}

// Address: 0x00011BE0
// Status: matching
// Takes the action out of the draw list and the table at once; it is deleted in the next recursiveExec1Default.
void CActBase::SetDelete(CActBase * lpAct) {
	if (lpAct->m_ActFlag & eACTFLAG_DELETE) {
		return;
	}

	lpAct->m_ActFlag = eACTFLAG(lpAct->m_ActFlag | eACTFLAG_DELETE);
	g_lpActMan->DeleteDrawList(lpAct);
	g_lpActMan->FreeActID(lpAct->m_ActID);
}

// Address: 0x00011C20
// Status: matching
void CActBase::SetDeleteChild(CActBase * lpChild) {
	if (lpChild != NULL) do {
		if (!(lpChild->m_ActFlag & eACTFLAG_DELETE)) {
			lpChild->m_ActFlag = eACTFLAG(lpChild->m_ActFlag | eACTFLAG_DELETE);
			g_lpActMan->DeleteDrawList(lpChild);
			g_lpActMan->FreeActID(lpChild->m_ActID);
		}

		this->SetDeleteChild(lpChild->m_lpChild);
		lpChild = lpChild->m_lpSiblingNext;
	} while (lpChild != NULL);
}

void CActBase::DrawListEvent(unsigned phase) {}

void CActBase::DrawListCoveredPause(unsigned phase) {}

void CActBase::DrawListUncoveredPause(unsigned phase) {}

void CActBase::DrawListFreezeCam(unsigned phase) {}

// Address: 0x00011C80
// Status: matching
// Symbol: ?DrawListDefault@CActBase@@UAEXI@Z
void CActBase::DrawListDefault(unsigned phase) {}

// Address: 0x00011C90
// Status: matching
// Symbol: ?Exec0Default@CActBase@@UAEXXZ
void CActBase::Exec0Default() {}

void CActBase::Exec1Default() {}

void CActBase::Exec0Event() {}

void CActBase::Exec1Event() {}

void CActBase::Exec0CoveredPause() {}

void CActBase::Exec1CoveredPause() {}

void CActBase::Exec0FreezeCam() {}

void CActBase::Exec1FreezeCam() {}

void CActBase::Exec0UncoveredPause() {}

void CActBase::Exec1UncoveredPause() {}

// Address: 0x00011CA0
// Status: matching
void CDrawBase::SaveLastCamera() {
	lastCameraPosition[0] = cameraPosition[0];
	lastCameraPosition[1] = cameraPosition[1];
	lastCameraPosition[2] = cameraPosition[2];

	lastCameraTarget[0] = cameraTarget[0];
	lastCameraTarget[1] = cameraTarget[1];
	lastCameraTarget[2] = cameraTarget[2];

	// a defect: these two are copied the wrong way round. Every camera sets both again before it draws.
	cameraFov = lastCameraFov;
	cameraRoll = lastCameraRoll;
}

// Address: 0x00011CE0
// Status: matching
// CActBase::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x00012170
// Status: matching
CDrawBase::CDrawBase(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag) :
	CActBase(lpParent, ActID, ActFlag) {
	this->m_dwDrawChildMask = 7;
	this->m_ViewIndex       = eACTID(0);
}

// Address: 0x000121B0
// Status: matching
// Symbol: ??_GCDrawBase@@UAEPAXI@Z
// CDrawBase::`scalar deleting destructor', generated with the vtable.

// Address: 0x000121D0
// Status: matching
// Symbol: ??1CDrawBase@@UAE@XZ
// Not declared in the original: the implicit destructor.

// Address: 0x000121E0
// Status: matching
CPlayerBase::CPlayerBase(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag) :
	CActBase(lpParent, ActID, ActFlag) {
	memset(&this->unused_0x44, 0, sizeof(CPlayerBase) - sizeof(CActBase));
}
