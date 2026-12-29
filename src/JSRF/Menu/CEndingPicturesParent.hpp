/* JSRF Decompilation: JSRF/Menu/CEndingPicturesParent.hpp
CEndingPicturesParent, the parent of the ending pictures (CEndingPictures).
*/
#ifndef CENDINGPICTURESPARENT_HPP
#define CENDINGPICTURESPARENT_HPP

#include "../Event/Action.hpp"

// vtable 0x001CCB28
struct CEndingPicturesParent : CDrawBase {
	DWORD unused_0x98[6];

	CEndingPicturesParent(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag);
	virtual ~CEndingPicturesParent();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned);
};

#endif
